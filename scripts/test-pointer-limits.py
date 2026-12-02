#!/usr/bin/env python3
"""Replay the fog cursor limit and reject unsafe address-provenance mutations."""
import copy
import json
import struct
import subprocess
import sys
import tempfile
import tomllib
import unittest
from pathlib import Path

from strict_oracle import Context, Incomplete, ROOT, leaf_call_preserves_cursor, leaf_preserves_cursor, pointer_limit


class LeafCursorControls(unittest.TestCase):
    def setUp(self):
        from capstone import x86
        self.register = x86.X86_REG_ESI
        self.code = bytes.fromhex("55 8bec 83e4f8 83ec10 56 85c0 7407 8bf1 5e 8be5 5d c3 33f6 5e 8be5 5d c3")

    def test_both_return_paths_preserve_the_saved_cursor(self):
        self.assertTrue(leaf_preserves_cursor(self.code, self.register))

    def test_a_real_local_store_does_not_overwrite_the_saved_cursor(self):
        self.assertTrue(leaf_preserves_cursor(self.code[:10] + bytes.fromhex("89442404") + self.code[10:], self.register))

    def test_only_unchanged_incoming_pointer_outputs_may_be_written(self):
        self.assertTrue(leaf_preserves_cursor(self.code[:10] + bytes.fromhex("8901") + self.code[10:], self.register))
        for instruction in ("8900", "8bc88901", "a300001000"):
            with self.subTest(instruction=instruction):
                self.assertFalse(leaf_preserves_cursor(
                    self.code[:10] + bytes.fromhex(instruction) + self.code[10:], self.register))

    def test_missing_save_or_either_restore_is_rejected(self):
        for offset in (9, 16, 23):
            with self.subTest(offset=offset):
                code = self.code[:offset] + b"\x90" + self.code[offset + 1:]
                self.assertFalse(leaf_preserves_cursor(code, self.register))

    def test_saved_slot_and_frame_register_corruption_are_rejected(self):
        for instruction in ("890424", "6689c4", "6689c5", "8d442404", "8bc4"):
            with self.subTest(instruction=instruction):
                self.assertFalse(leaf_preserves_cursor(
                    self.code[:10] + bytes.fromhex(instruction) + self.code[10:], self.register))

    def test_partial_cursor_write_before_the_save_is_rejected(self):
        self.assertFalse(leaf_preserves_cursor(self.code[:9] + bytes.fromhex("66be0000") + self.code[9:], self.register))

    def test_the_incoming_cursor_cannot_be_an_implicit_input(self):
        for instruction in ("8bc6", "8b06", "8b0424", "66be00008bc6"):
            with self.subTest(instruction=instruction):
                self.assertFalse(leaf_preserves_cursor(
                    self.code[:10] + bytes.fromhex(instruction) + self.code[10:], self.register))

    def test_a_branch_cannot_bypass_the_save(self):
        code = self.code[:9] + bytes.fromhex("85c07401568bf15e8be55dc3")
        self.assertFalse(leaf_preserves_cursor(code, self.register))

    def test_a_nested_call_has_no_leaf_preservation_contract(self):
        self.assertFalse(leaf_preserves_cursor(self.code[:10] + bytes.fromhex("e800000000") + self.code[10:], self.register))

    def test_middle_and_external_branch_targets_are_rejected(self):
        for displacement in (1, 0x7f):
            code = self.code[:13] + bytes([displacement]) + self.code[14:]
            self.assertFalse(leaf_preserves_cursor(code, self.register))

    def test_unreachable_suffix_and_partial_extents_are_rejected(self):
        for code in (self.code + b"\x90", self.code[:-1]):
            self.assertFalse(leaf_preserves_cursor(code, self.register))

    def test_a_sixteen_bit_return_is_rejected(self):
        code = self.code[:10] + bytes.fromhex("5e8be55d66c3")
        self.assertFalse(leaf_preserves_cursor(code, self.register))


class PointerLimitControls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with tempfile.TemporaryDirectory(dir=ROOT / ".analysis") as directory:
            report = Path(directory) / "collision.json"
            subprocess.run([sys.executable, str(ROOT / "scripts/audit-reference.py"),
                            "--address", "0x404600", "--json", str(report)],
                           cwd=ROOT, capture_output=True, text=True, timeout=60, check=True)
            cls.collision = json.loads(report.read_text())["functions"][0]
        cls.context = Context()
        units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]
        cls.template = units["reference-00467200"]
        cls.function = next(r for r in cls.context.linked["functions"] if r["symbol"] == cls.template["symbol"])
        cls.template["candidate_address"] = int(cls.function["address"], 0)

    def setUp(self):
        self.unit = copy.deepcopy(self.template)
        self.limit = next(f for f in self.unit["linkages"] if f["offset"] == 438)
        proof = pointer_limit(self.context, self.function, self.limit, self.unit["linkages"])
        self.assertIsNotNone(proof)
        self.limit.update(proof)

    def reject_code_change(self, offset, replacement):
        context = copy.copy(self.context)
        original = context.image
        address = int(self.function["address"], 0) + offset

        class Overlay:
            def read_address(self, start, size):
                data = bytearray(original.read_address(start, size))
                for index, byte in enumerate(replacement):
                    if start <= address + index < start + size:
                        data[address + index - start] = byte
                return bytes(data)

        context.image = Overlay()
        self.assertIsNone(pointer_limit(context, self.function, self.limit, self.unit["linkages"]))

    def test_complete_fog_owner_replays(self):
        result = self.context.compare(self.unit)
        self.assertEqual((result["result"], result["compared_size"], result["matched_bytes"]), ("exact", 522, 522))
        self.assertEqual((self.limit["storage_size"], self.limit["addend"]), (112, 131))

    def test_nearest_neighbor_binding_stays_a_mismatch(self):
        self.limit.pop("pointer_limit")
        self.limit.update(symbol="?g_arcfiles@@3PAUArcfile@@A", target=0x4D7BA0,
                          addend=3, storage_name="g_arcfiles", storage_size=320)
        self.assertEqual(self.context.compare(self.unit)["result"], "mismatch")

    def test_ordinary_data_binding_cannot_escape_storage(self):
        self.limit.pop("pointer_limit")
        with self.assertRaisesRegex(Incomplete, "leaves its typed global storage"):
            self.context.compare(self.unit)

    def test_limit_addend_is_derived_from_the_cursor(self):
        self.limit["addend"] -= 1
        with self.assertRaisesRegex(Incomplete, "typed-cursor proof"):
            self.context.compare(self.unit)

    def test_limit_flag_cannot_authorize_a_memory_access(self):
        store = next(f for f in self.unit["linkages"] if f["offset"] == 473)
        store["pointer_limit"] = True
        with self.assertRaisesRegex(Incomplete, "typed-cursor proof"):
            self.context.compare(self.unit)

    def test_wrong_stride_is_rejected(self):
        self.reject_code_change(0x19D, b"\x20")

    def test_wrong_backedge_condition_is_rejected(self):
        self.reject_code_change(0x1BB, b"\x8f")

    def test_secondary_backedge_cannot_bypass_the_limit(self):
        self.reject_code_change(0x1B0, b"\xe2\xde")

    def test_preheader_cannot_skip_initialization_and_comparison(self):
        import capstone
        start = int(self.function["address"], 0)
        decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        decoder.detail = True
        instructions = decoder.disasm(self.context.image.read_address(start, self.function["size"]), start)
        call = next(i for i in instructions if i.mnemonic == "call" and i.imm_size == 4)
        self.reject_code_change(call.address - start, b"\xe9" + struct.pack("<i", start + 0x1BA - call.address - 5))

    def test_limit_cursor_cannot_escape_after_the_loop(self):
        self.reject_code_change(0x1C4, b"\x8b\xc7")

    def test_cursor_escape_is_rejected(self):
        self.reject_code_change(0x190, b"\x8b\xc7")

    def test_out_of_bounds_store_is_rejected(self):
        self.reject_code_change(0x18F, b"\x1c")

    def test_unknown_callee_cannot_supply_preservation_evidence(self):
        context = copy.copy(self.context)
        context.reviewed_linkages = dict(context.reviewed_linkages)
        context.reviewed_linkages.pop("__libm_sse2_sqrt_precise")
        self.assertIsNone(pointer_limit(context, self.function, self.limit, self.unit["linkages"]))

    def test_collision_limit_is_derived_from_the_complete_edge_array(self):
        owner = self.collision
        self.assertIn(owner["result"], {"exact", "mismatch"})
        self.assertEqual(owner["compared_size"], 947)
        limit = next(f for f in owner["linkages"] if f.get("pointer_limit"))
        self.assertEqual((limit["symbol"], limit["target"], limit["storage_size"], limit["addend"]),
                         ("?g_rect_edges@@3QAY01$$CBHA", 0x490e90, 32, 32))
        function = next(f for f in self.context.linked["functions"] if f["symbol"] == owner["symbol"])
        self.assertIsNotNone(pointer_limit(self.context, function, limit, owner["linkages"]))
        context = copy.copy(self.context)
        context.typed_globals = [g for g in context.typed_globals if g["name"] != "g_rect_edges"]
        self.assertIsNone(pointer_limit(context, function, limit, owner["linkages"]))
        context.typed_globals = self.context.typed_globals + [
            next(g for g in self.context.typed_globals if g["name"] == "g_rect_edges")]
        self.assertIsNone(pointer_limit(context, function, limit, owner["linkages"]))

    def test_collision_early_exit_must_discard_the_old_cursor(self):
        import capstone
        context = copy.copy(self.context)
        owner = self.collision
        function = next(f for f in context.linked["functions"] if f["symbol"] == owner["symbol"])
        limit = next(f for f in owner["linkages"] if f.get("pointer_limit"))
        original = context.image
        start = int(function["address"], 0)
        decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        decoder.detail = True
        instructions = list(decoder.disasm(original.read_address(start, function["size"]), start))
        compare = next(n for n, i in enumerate(instructions)
                       if i.imm_size == 4 and i.address - start + i.imm_offset == limit["offset"])
        exit_address = instructions[compare + 1].address + instructions[compare + 1].size
        branch = next(i for i in instructions[:compare] if i.mnemonic == "jge" and i.operands[0].imm == exit_address)
        first_restore = next(i for i in instructions[compare + 2:] if i.mnemonic == "pop" and i.op_str == "esi")
        alternate_path = next(i for i in instructions if i.address > first_restore.address and i.mnemonic == "movss")
        displacement = int.from_bytes(branch.bytes[branch.imm_offset:branch.imm_offset + branch.imm_size],
                                      "little", signed=True)
        for address, replacement in ((exit_address, bytes.fromhex("85f6")),
                                     (branch.address + branch.imm_offset,
                                      (displacement + 2).to_bytes(branch.imm_size, "little", signed=True)),
                                     (alternate_path.address, bytes.fromhex("85f6") + b"\x90" * (alternate_path.size - 2))):
            class Overlay:
                def read_address(self, base, length):
                    data = bytearray(original.read_address(base, length))
                    for n, byte in enumerate(replacement):
                        if base <= address + n < base + length:
                            data[address + n - base] = byte
                    return bytes(data)

            context.image = Overlay()
            with self.subTest(address=hex(address)):
                self.assertIsNone(pointer_limit(context, function, limit, owner["linkages"]))

    def test_both_complete_callee_bodies_must_preserve_the_cursor(self):
        import capstone
        from capstone import x86
        call = next(f for f in self.collision["linkages"] if f["symbol"].startswith("?collision_segment_intersection@@"))
        destination = call["candidate_target"]
        self.assertTrue(leaf_call_preserves_cursor(self.context, call, destination, x86.X86_REG_ESI))
        for which in ("image", "target"):
            context = copy.copy(self.context)
            original = getattr(context, which)
            if which == "image":
                function = next(f for f in context.linked["functions"] if f["symbol"] == call["symbol"])
                start, size = int(function["address"], 0), function["size"]
            else:
                start, size = call["target"], int(context.boundaries[call["target"]]["size"])
            decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
            decoder.detail = True
            restore = next(i for i in decoder.disasm(original.read_address(start, size), start)
                           if i.mnemonic == "pop" and i.operands[0].reg == x86.X86_REG_ESI)

            class Overlay:
                def read_address(self, address, length):
                    data = bytearray(original.read_address(address, length))
                    if address <= restore.address < address + length:
                        data[restore.address - address] = 0x5f  # POP EDI instead of ESI.
                    return bytes(data)

            setattr(context, which, Overlay())
            with self.subTest(which=which):
                self.assertFalse(leaf_call_preserves_cursor(context, call, destination, x86.X86_REG_ESI))
        changed = dict(call, target=call["target"] + 1)
        self.assertFalse(leaf_call_preserves_cursor(self.context, changed, destination, x86.X86_REG_ESI))

    def test_callee_needs_unique_complete_candidate_and_original_owners(self):
        from capstone import x86
        call = next(f for f in self.collision["linkages"] if f["symbol"].startswith("?collision_segment_intersection@@"))
        destination = call["candidate_target"]
        function = next(f for f in self.context.linked["functions"] if f["symbol"] == call["symbol"])
        for functions in ([], [function, function]):
            context = copy.copy(self.context)
            context.linked = dict(context.linked, functions=functions)
            self.assertFalse(leaf_call_preserves_cursor(context, call, destination, x86.X86_REG_ESI))
        context = copy.copy(self.context)
        context.boundaries = dict(context.boundaries)
        boundary = dict(context.boundaries[call["target"]])
        boundary["size"] = str(int(boundary["size"]) - 1)
        boundary["span_end"] = hex(int(boundary["span_end"], 0) - 1)
        context.boundaries[call["target"]] = boundary
        self.assertFalse(leaf_call_preserves_cursor(context, call, destination, x86.X86_REG_ESI))

    @classmethod
    def tearDownClass(cls):
        cls.context.finish()


if __name__ == "__main__":
    unittest.main()
