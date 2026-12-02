"""Factory/TH10-style linked-owner comparison for imported TH16 candidates."""
from __future__ import annotations

import csv
import hashlib
import json
from pathlib import Path
import re
import struct
import tomllib

from linked_image import PEImage, linked_code_fields, linked_functions, map_publics, verify_capstone, pdb_section_contributions
from oracle_fields import expected_data_spans, require_decode_coverage, pack_linked_value
from switch_ownership import load_switch_owners, validate_switch_owner
from eh_identity import review_handlers, validate_field, EHEvidenceError
from pdb_types import globals_with_sizes

ROOT = Path(__file__).resolve().parents[1]
WIDTHS = {"DIR32": 4, "REL8": 1, "REL16": 2, "REL32": 4}


class Incomplete(ValueError):
    """Required ownership or linkage evidence is missing."""


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def source_identity():
    from build import input_identity
    return input_identity()


def review_stage_table(context, row, candidate):
    """Review the complete eight-row stage table, including every pointee."""
    import struct
    import capstone

    address, size = int(row["target_address"], 0), int(row["size"])
    if (row["symbol"] != "?g_stage_table@@3PAUStageData@@A" or size != 8 * 212
            or row["candidate_library"] or row.get("candidate_size")
            or row["witness_mnemonic"] != "imul-add"):
        raise Incomplete("stage table lacks its explicit complete profile")

    def storage(image, base, length, writable):
        sections = [s for s in image.sections
                    if image.image_base + s.rva <= base
                    and base + length <= image.image_base + s.rva + s.raw_size]
        if (len(sections) != 1 or sections[0].characteristics & 0x20000000
                or not sections[0].characteristics & 0x40000000
                or bool(sections[0].characteristics & 0x80000000) != writable):
            raise Incomplete("stage table leaves its complete data storage")
        return sections[0]

    storage(context.target, address, size, True)
    storage(context.image, candidate, size, True)
    typed = [g for g in context.typed_globals if g["name"] == "g_stage_table"]
    if (len(typed) != 1 or typed[0]["address"] != candidate or typed[0]["size"] != size
            or context.data_contributions.get(candidate) != [size]):
        raise Incomplete("stage table lacks one complete typed PDB owner")
    contributions = pdb_section_contributions(context.directory / "th16.pdb")["contributions"]
    owners = [c for c in contributions
              if context.image.image_base + context.image.section(c["section_number"]).rva
              + c["section_offset"] == candidate and c["size"] == size]
    expected = "Z:" + str(context.directory / "obj/probes/reference-support/Opaque.obj")
    normalize = lambda value: re.sub(r"/+", "/", str(value).replace("\\", "/")).lower()
    if len(owners) != 1 or normalize(owners[0]["object"]) != normalize(expected):
        raise Incomplete("stage table differs from its declared PDB source owner")

    pointer_offsets = {n * 212 + offset for n in range(8) for offset in range(4, 40, 4)}
    relocations = {a for a in context.image.base_relocations()
                   if a < candidate + size and a + 4 > candidate}
    if relocations != {candidate + offset for offset in pointer_offsets}:
        raise Incomplete("stage table lacks exhaustive pointer relocations")
    original = context.target.read_address(address, size)
    linked = context.image.read_address(candidate, size)
    for offset in range(0, size, 4):
        left, right = original[offset:offset + 4], linked[offset:offset + 4]
        if offset not in pointer_offsets:
            if left != right:
                raise Incomplete("stage table differs in an original scalar field")
            continue
        target_pointer, candidate_pointer = struct.unpack("<I", left)[0], struct.unpack("<I", right)[0]
        section = storage(context.target, target_pointer, 1, False)
        available = min(64, context.target.image_base + section.rva + section.raw_size - target_pointer)
        data = context.target.read_address(target_pointer, available)
        if b"\0" not in data:
            raise Incomplete("stage table string lacks its complete terminator")
        payload = data[:data.index(0) + 1]
        storage(context.image, candidate_pointer, len(payload), False)
        if (context.data_contributions.get(candidate_pointer) != [len(payload)]
                or context.image.read_address(candidate_pointer, len(payload)) != payload):
            raise Incomplete("stage table string lacks its complete original PDB payload")

    # Prove an independently reviewed original indexed use from instruction starts.
    witness = int(row["witness_instruction"], 0)
    parents = [(a, r) for a, r in context.boundaries.items()
               if a <= witness < a + int(r["size"])]
    if len(parents) != 1:
        raise Incomplete("stage table witness lacks one original owner")
    base, parent = parents[0]
    extent = context.switch_owners.get(base, {}).get("code_size", int(parent["size"]))
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    sequence = list(decoder.disasm(context.target.read_address(base, extent), base))
    position = next((n for n, i in enumerate(sequence) if i.address == witness), None)
    if position is None or position + 1 >= len(sequence):
        raise Incomplete("stage table witness is not an owned instruction start")
    multiply, add = sequence[position:position + 2]
    x86 = capstone.x86
    if (multiply.mnemonic != "imul" or len(multiply.operands) != 3
            or any(op.type != x86.X86_OP_REG or op.size != 4 for op in multiply.operands[:2])
            or multiply.operands[2].type != x86.X86_OP_IMM or multiply.operands[2].imm != 212
            or add.address != multiply.address + multiply.size or add.mnemonic != "add"
            or len(add.operands) != 2 or add.operands[0].type != x86.X86_OP_REG
            or add.operands[0].reg != multiply.operands[0].reg
            or add.operands[1].type != x86.X86_OP_IMM or add.operands[1].imm != address):
        raise Incomplete("stage table lacks its indexed original stride witness")


def literal_memory_witness(context, instruction, address, size):
    """Check typed storage; guard the legacy absolute COMISD m64 encoding."""
    import capstone
    if instruction is None:
        return False
    if instruction.mnemonic != "comisd":
        return any(op.type == capstone.x86.X86_OP_MEM and not op.mem.base and not op.mem.index
                   and op.mem.disp == address and op.size == size for op in instruction.operands)

    # Capstone 5.0.7 reports an m128 operand for COMISD. Intel specifies m64.
    # Support only 66 0F 2F /r with ModRM mod=00,r/m=101 and a disp32;
    # other encodings remain unreviewed. This does not alter replay bytes.
    encoded = bytes(instruction.bytes)
    operands = instruction.operands
    if (size != 8 or len(encoded) != 8 or encoded[:3] != b"\x66\x0f\x2f"
            or encoded[3] & 0xc7 != 0x05 or len(operands) != 2
            or operands[0].type != capstone.x86.X86_OP_REG
            or operands[0].reg != getattr(capstone.x86, f"X86_REG_XMM{(encoded[3] >> 3) & 7}")
            or operands[1].type != capstone.x86.X86_OP_MEM or operands[1].size not in (8, 16)
            or operands[1].mem.base or operands[1].mem.index
            or operands[1].mem.disp != address or struct.unpack_from("<I", encoded, 4)[0] != address):
        return False
    parents = [(base, int(row["size"])) for base, row in context.boundaries.items()
               if base <= instruction.address and instruction.address + len(encoded) <= base + int(row["size"])]
    if len(parents) != 1:
        return False
    base, extent = parents[0]
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    sequence = list(decoder.disasm(context.target.read_address(base, extent), base))
    return (sum(i.size for i in sequence) == extent
            and any(i.address == instruction.address and bytes(i.bytes) == encoded for i in sequence))


def virtual_tail_call(instructions, jump):
    """A thiscall tail call through a vftable slot: JMP [vptr + slot], where
    vptr was loaded from [ECX] earlier in the same block and neither register
    is written again before the jump. Such a JMP leaves the function; it never
    selects code inside it."""
    import capstone
    x86 = capstone.x86
    operand = jump.operands[0]
    if (jump.mnemonic != "jmp" or operand.type != x86.X86_OP_MEM or operand.size != 4 or operand.mem.segment
            or operand.mem.index or operand.mem.base in (0, x86.X86_REG_ESP, x86.X86_REG_EBP)
            or not 0 <= operand.mem.disp < 0x1000 or operand.mem.disp % 4):
        return False
    vptr = operand.mem.base
    position = instructions.index(jump)
    for instruction in reversed(instructions[max(0, position - 8):position]):
        if instruction.group(capstone.CS_GRP_JUMP) or instruction.group(capstone.CS_GRP_CALL) \
                or instruction.group(capstone.CS_GRP_RET):
            return False
        _, writes = instruction.regs_access()
        if vptr in writes:
            source = instruction.operands[1] if len(instruction.operands) == 2 else None
            return (instruction.mnemonic == "mov" and source is not None and source.type == x86.X86_OP_MEM
                    and source.size == 4 and not source.mem.segment and source.mem.base == x86.X86_REG_ECX
                    and not source.mem.index and source.mem.disp == 0)
        if x86.X86_REG_ECX in writes:
            return False
    return False


def reviewed_linkages(context, path=None):
    """Validate fixed, independently reviewed runtime/literal storage bindings."""
    import capstone
    result = {}
    runtime_witnesses = []
    vftables = []
    with (path or ROOT / "config/linkage-bindings.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            symbol, address, size = row["symbol"], int(row["target_address"], 0), int(row["size"])
            if symbol in result or size <= 0:
                raise ValueError("duplicate or invalid reviewed linkage")
            payload = context.target.read_address(address, size)
            if hashlib.sha256(payload).hexdigest() != row["target_sha256"]:
                raise Incomplete("reviewed linkage target extent hash mismatch")
            publics = [p for p in context.publics if p["symbol"] == symbol]
            if len(publics) != 1:
                raise Incomplete("reviewed linkage lacks a unique candidate public")
            if row["kind"] == "runtime-function":
                owners = [f for f in context.linked["functions"] if f["symbol"] == symbol]
                target = context.boundaries.get(address)
                candidate_size = int(row.get("candidate_size") or size)
                if (len(owners) != 1 or owners[0]["size"] != candidate_size or not target
                        or int(target["size"]) != size or candidate_size <= 0):
                    raise Incomplete("reviewed runtime linkage lacks both complete function extents")
                library = row["candidate_library"]
                library_root = (ROOT / ".tools/toolchain/sdk/Program Files/Windows Kits/10/Lib/10.0.10240.0/ucrt/x86"
                                if library == "libucrt.lib" else ROOT / ".tools/toolchain/vs/VC/Tools/MSVC/14.10.25017/lib/x86")
                expected_owner = "Z:" + str(library_root / library)
                normalize = lambda value: re.sub(r"/+", "/", str(value).replace("\\", "/")).lower()
                if library not in {"LIBCMT.lib", "libvcruntime.lib", "libucrt.lib"} or normalize(owners[0]["pdb_object"]) != normalize(expected_owner):
                    raise Incomplete("reviewed runtime linkage leaves its pinned Microsoft library")
                if row["witness_instruction"] or row["witness_mnemonic"]:
                    runtime_witnesses.append((address, int(row["witness_instruction"], 0), row["witness_mnemonic"]))
            elif row["kind"] == "vftable":
                vftables.append((row, publics[0]["address"]))
            elif row["kind"] == "stage-table-v1":
                review_stage_table(context, row, publics[0]["address"])
            elif row["kind"] == "sound-data-aggregate-v1":
                from sound_data_identity import review_sound_data
                from runtime_identity import RuntimeEvidenceError
                try:
                    review_sound_data(context, row, publics[0]["address"])
                except RuntimeEvidenceError as error:
                    raise Incomplete(str(error)) from error
            elif row["kind"] in {"literal", "indexed-literal", "string-literal"}:
                if row["kind"] != "string-literal":
                    match = re.fullmatch(r"__(?:real|xmm)@([0-9a-fA-F]+)", symbol)
                    if not match or len(match[1]) != size * 2 or int(match[1], 16).to_bytes(size, "little") != payload:
                        raise Incomplete("reviewed literal does not contain its complete typed value")
                elif (not symbol.startswith("??_C@_0") or payload[-1:] != b"\0" or b"\0" in payload[:-1]
                      or context.data_contributions.get(publics[0]["address"]) != [size]):
                    raise Incomplete("reviewed string lacks one complete NUL-terminated PDB storage extent")
                if context.image.read_address(publics[0]["address"], size) != payload:
                    raise Incomplete("candidate literal differs from the reviewed payload")
                witness = int(row["witness_instruction"], 0)
                decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
                decoder.detail = True
                instruction = next(decoder.disasm(context.target.read_address(witness, 16), witness), None)
                memory_witness = literal_memory_witness(context, instruction, address, size)
                # A string's original address enters code as a PUSH or MOV
                # immediate, or as an absolute load of its first bytes.
                operands = instruction.operands if instruction is not None else []
                string_witness = instruction is not None and (
                    (instruction.mnemonic == "push" and len(operands) == 1
                     and operands[0].type == capstone.x86.X86_OP_IMM and operands[0].imm == address)
                    or (instruction.mnemonic == "mov" and len(operands) == 2
                        and operands[0].type == capstone.x86.X86_OP_REG and operands[0].size == 4
                        and operands[1].type == capstone.x86.X86_OP_IMM and operands[1].imm == address)
                    or (instruction.mnemonic in {"mov", "movq", "movsd", "movups"} and len(operands) == 2
                        and operands[1].type == capstone.x86.X86_OP_MEM and not operands[1].mem.base
                        and not operands[1].mem.index and not operands[1].mem.segment
                        and operands[1].mem.disp == address and 0 < operands[1].size <= size))
                if row["kind"] == "indexed-literal":
                    # The supported table is two doubles selected by a logical
                    # right shift of a 32-bit register by 31, immediately before
                    # the indexed read. Decode from its independent owner to
                    # establish both instruction starts and adjacency.
                    parents = [(base, int(r["size"])) for base, r in context.boundaries.items()
                               if base <= witness < base + int(r["size"])]
                    sequence = []
                    if len(parents) == 1:
                        base, extent = parents[0]
                        sequence = list(decoder.disasm(context.target.read_address(base, extent), base))
                    position = next((n for n, i in enumerate(sequence) if i.address == witness), 0)
                    shift = sequence[position - 1] if position else None
                    operand = instruction.operands[-1] if instruction is not None else None
                    memory_witness = bool(
                        size == 16 and symbol.startswith("__xmm@")
                        and context.data_contributions.get(publics[0]["address"]) == [size]
                        and instruction is not None and operand is not None
                        and instruction.mnemonic == "addsd" and operand.type == capstone.x86.X86_OP_MEM
                        and operand.size == 8 and not operand.mem.base and operand.mem.index
                        and operand.mem.disp == address and operand.mem.scale == 8
                        and shift is not None and shift.address + shift.size == witness
                        and shift.mnemonic == "shr" and len(shift.operands) == 2
                        and shift.operands[0].type == capstone.x86.X86_OP_REG
                        and shift.operands[0].size == 4 and shift.operands[0].reg == operand.mem.index
                        and shift.operands[1].type == capstone.x86.X86_OP_IMM and shift.operands[1].imm == 31)
                if (instruction is None or instruction.mnemonic != row["witness_mnemonic"]
                        or not (string_witness if row["kind"] == "string-literal" else memory_witness)):
                    raise Incomplete("reviewed literal lacks its fixed target instruction witness")
            else:
                raise ValueError("unsupported reviewed linkage kind")
            result[symbol] = dict(target=address, size=size, kind=row["kind"], evidence=row["evidence"])
    for address, witness, mnemonic in runtime_witnesses:
        parents = [r for r in result.values() if r["kind"] == "runtime-function"
                   and r["target"] <= witness < r["target"] + r["size"]]
        if len(parents) != 1:
            raise Incomplete("runtime instruction witness lacks a unique reviewed parent")
        parent = parents[0]
        decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        decoder.detail = True
        instruction = next((i for i in decoder.disasm(
            context.target.read_address(parent["target"], parent["size"]), parent["target"])
                            if i.address == witness), None)
        if (instruction is None or mnemonic not in {"call", "jmp"} or instruction.mnemonic != mnemonic
                or len(instruction.operands) != 1 or instruction.operands[0].type != capstone.x86.X86_OP_IMM
                or instruction.operands[0].imm != address):
            raise Incomplete("reviewed runtime lacks its fixed direct instruction witness")
    from vtable_identity import review_vftable, VftableEvidenceError
    for row, candidate in vftables:
        try:
            review_vftable(context, row, candidate, result)
        except VftableEvidenceError as error:
            raise Incomplete(str(error)) from error
    return result


def expected_fields(unit):
    if not isinstance(unit.get("linkages"), list):
        raise Incomplete("unit lacks an exhaustive linkage manifest")
    fields = []
    occupied = set()
    for row in unit["linkages"]:
        row = dict(row)
        kind = row["type"]
        width = int(row.get("width", WIDTHS.get(kind, 0)))
        if kind not in WIDTHS or width != WIDTHS[kind]:
            raise ValueError("unsupported linkage field type or width")
        row.update(offset=int(row["offset"]), width=width, addend=int(row.get("addend", 0)))
        extent = set(range(row["offset"], row["offset"] + width))
        if min(extent) < 0 or max(extent) >= unit["compare_size"] or occupied & extent:
            raise ValueError("linkage fields overlap or leave the complete owner")
        occupied.update(extent)
        fields.append(row)
    return sorted(fields, key=lambda r: (r["offset"], r["type"]))


def leaf_preserves_cursor(code, register):
    """Prove a saved nonvolatile cursor in a complete framed scalar/SSE leaf."""
    import capstone
    from capstone import x86

    aliases = {x86.X86_REG_EBX: {x86.X86_REG_EBX, x86.X86_REG_BX, x86.X86_REG_BL, x86.X86_REG_BH},
               x86.X86_REG_ESI: {x86.X86_REG_ESI, x86.X86_REG_SI},
               x86.X86_REG_EDI: {x86.X86_REG_EDI, x86.X86_REG_DI}}
    frame_registers = {x86.X86_REG_ESP, x86.X86_REG_SP, x86.X86_REG_EBP, x86.X86_REG_BP}
    if register not in aliases:
        return False
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    instructions = list(decoder.disasm(code, 0))
    if not instructions or sum(i.size for i in instructions) != len(code):
        return False

    def reg_operand(instruction, n, value):
        return (len(instruction.operands) > n and instruction.operands[n].type == x86.X86_OP_REG
                and instruction.operands[n].reg == value and instruction.operands[n].size == 4)

    if (len(instructions) < 4 or instructions[0].mnemonic != "push"
            or not reg_operand(instructions[0], 0, x86.X86_REG_EBP)
            or instructions[1].mnemonic != "mov"
            or not reg_operand(instructions[1], 0, x86.X86_REG_EBP)
            or not reg_operand(instructions[1], 1, x86.X86_REG_ESP)):
        return False
    position, padding = 2, range(1)
    instruction = instructions[position]
    if instruction.mnemonic == "and" and reg_operand(instruction, 0, x86.X86_REG_ESP):
        if (instruction.operands[1].type != x86.X86_OP_IMM
                or instruction.operands[1].imm & 0xffffffff != 0xfffffff8):
            return False
        padding = range(8)
        position += 1
    instruction = instructions[position]
    if (instruction.mnemonic != "sub" or not reg_operand(instruction, 0, x86.X86_REG_ESP)
            or instruction.operands[1].type != x86.X86_OP_IMM
            or not 0 < instruction.operands[1].imm < 0x10000):
        return False
    local_size = instruction.operands[1].imm
    position += 1
    by_address = {i.address: n for n, i in enumerate(instructions)}
    # Pointer outputs may use unchanged incoming ECX/EDX. No computed address
    # may write through an alias of the private save slot.
    outputs = {x86.X86_REG_ECX: {x86.X86_REG_ECX, x86.X86_REG_CX, x86.X86_REG_CL, x86.X86_REG_CH},
               x86.X86_REG_EDX: {x86.X86_REG_EDX, x86.X86_REG_DX, x86.X86_REG_DL, x86.X86_REG_DH}}
    outputs = {r for r, names in outputs.items()
               if not any(names.intersection(i.regs_access()[1]) for i in instructions)}
    # Only explicit scalar/SSE operations are supported. Calls, string operations,
    # implicit stack transfers and system instructions need separate contracts.
    arithmetic = {"mov", "movss", "movsd", "movaps", "movups", "movq", "movd",
                  "add", "sub", "and", "or", "xor", "cmp", "test", "lea", "lahf", "nop",
                  "addss", "subss", "mulss", "divss", "comiss", "ucomiss", "xorps", "andps",
                  "cvtps2pd", "cvtpd2ps", "cvtsd2ss", "cvtss2sd"}
    pending, seen, covered = [(position, False, True)], set(), set(range(position))
    returns = 0
    while pending:
        n, saved, input_live = pending.pop()
        if (n, saved, input_live) in seen:
            continue
        if not 0 <= n < len(instructions):
            return False
        seen.add((n, saved, input_live))
        covered.add(n)
        instruction = instructions[n]
        if (instruction.mnemonic == "mov" and reg_operand(instruction, 0, x86.X86_REG_ESP)
                and reg_operand(instruction, 1, x86.X86_REG_EBP)):
            if (saved or n + 2 >= len(instructions) or instructions[n + 1].mnemonic != "pop"
                    or not reg_operand(instructions[n + 1], 0, x86.X86_REG_EBP)
                    or instructions[n + 2].mnemonic != "ret"
                    or instructions[n + 2].bytes[0] not in {0xc2, 0xc3}):
                return False
            covered.update((n + 1, n + 2))
            returns += 1
            continue
        if instruction.mnemonic in {"push", "pop"}:
            if not reg_operand(instruction, 0, register) or saved != (instruction.mnemonic == "pop"):
                return False
            pending.append((n + 1, not saved, True))
            continue
        reads, writes = instruction.regs_access()
        if (frame_registers.intersection(writes)
                or not saved and aliases[register].intersection(writes)):
            return False
        # Saving/restoring the incoming value is allowed; consuming it as an
        # undeclared register argument is not a cursor-preservation contract.
        zero = (instruction.mnemonic == "xor" and reg_operand(instruction, 0, register)
                and reg_operand(instruction, 1, register))
        if input_live and aliases[register].intersection(reads) and not zero:
            return False
        if register in writes and reg_operand(instruction, 0, register):
            input_live = False
        if instruction.mnemonic == "movsd" and all(op.type == x86.X86_OP_MEM for op in instruction.operands):
            return False
        for operand in instruction.operands:
            if operand.type == x86.X86_OP_REG and operand.reg in frame_registers:
                return False
            if operand.type != x86.X86_OP_MEM:
                continue
            memory = operand.mem
            if (memory.segment or memory.index in frame_registers or memory.base in {x86.X86_REG_BP, x86.X86_REG_SP}
                    or not operand.access and instruction.mnemonic != "nop"):
                return False
            if memory.base in {x86.X86_REG_ESP, x86.X86_REG_EBP}:
                if instruction.mnemonic == "lea" or memory.index:
                    return False
                begin, end = memory.disp, memory.disp + operand.size
                if memory.base == x86.X86_REG_ESP:
                    if not (4 * saved <= begin < end <= local_size + 4 * saved):
                        return False
                elif not (begin >= 8 or all(
                        -local_size - pad <= begin < end <= -pad for pad in padding)):
                    return False
            elif operand.access & capstone.CS_AC_WRITE:
                if memory.base not in outputs or memory.index or memory.disp or operand.size != 4:
                    return False
        if instruction.group(capstone.CS_GRP_JUMP):
            if len(instruction.operands) != 1 or instruction.operands[0].type != x86.X86_OP_IMM:
                return False
            destination = by_address.get(instruction.operands[0].imm)
            if destination is None or destination < position:
                return False
            pending.append((destination, saved, input_live))
            if instruction.mnemonic != "jmp":
                pending.append((n + 1, saved, input_live))
        elif instruction.mnemonic in arithmetic:
            pending.append((n + 1, saved, input_live))
        else:
            return False
    return returns > 0 and covered == set(range(len(instructions)))


def leaf_call_preserves_cursor(context, call, destination, register):
    """Pair complete annotated owners before checking their cursor preservation."""
    from reference_bindings import function_map

    symbol, target = call.get("symbol"), call.get("target")
    if (call.get("type") != "REL32" or call.get("width", 4) != 4 or call.get("addend", 0)
            or any(call.get(key) for key in ("local", "pointer_limit", "reviewed_static"))):
        return False
    bindings = [(a, b) for a, b, name in function_map(context) if name == symbol]
    owners = [f for f in context.linked["functions"] if f["symbol"] == symbol]
    boundary = context.boundaries.get(target)
    if (bindings != [(target, destination)] or len(owners) != 1
            or int(owners[0]["address"], 0) != destination or not boundary
            or target in context.switch_owners):
        return False
    size = int(boundary["size"])
    if size <= 0 or int(boundary["span_end"], 0) != target + size - 1:
        return False
    try:
        context.check_owner_evidence(target)
        context.check_boundary(dict(target_address=target, compare_size=size))
        return (leaf_preserves_cursor(context.target.read_address(target, size), register)
                and leaf_preserves_cursor(context.image.read_address(destination, owners[0]["size"]), register))
    except (Incomplete, ValueError):
        return False


def pointer_limit(context, function, field, linkages):
    """Prove a non-dereferenced limit for a bounded field cursor over typed storage."""
    import capstone
    from capstone import x86
    if field["type"] != "DIR32" or field.get("width", 4) != 4 or field.get("local"):
        return None
    start, size = int(function["address"], 0), int(function["size"])
    code = context.image.read_address(start, size)
    cache = context.__dict__.setdefault("_pointer_limit_instructions", {})
    key = (start, code)
    if key not in cache:
        decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        decoder.detail = True
        cache[key] = list(decoder.disasm(code, start))
    instructions = cache[key]
    positions = {i.address: n for n, i in enumerate(instructions)}
    n = next((n for n, i in enumerate(instructions)
              if i.imm_size == 4 and i.address - start + i.imm_offset == field["offset"]), -1)
    if n < 0 or n + 1 >= len(instructions):
        return None
    compare, branch = instructions[n:n + 2]
    if (compare.mnemonic != "cmp" or len(compare.operands) != 2
            or compare.operands[0].type != x86.X86_OP_REG or compare.operands[1].type != x86.X86_OP_IMM
            or branch.mnemonic != "jl" or branch.operands[0].type != x86.X86_OP_IMM):
        return None
    register = compare.operands[0].reg
    aliases = {x86.X86_REG_EBX: {x86.X86_REG_EBX, x86.X86_REG_BX, x86.X86_REG_BL, x86.X86_REG_BH},
               x86.X86_REG_ESI: {x86.X86_REG_ESI, x86.X86_REG_SI},
               x86.X86_REG_EDI: {x86.X86_REG_EDI, x86.X86_REG_DI}}
    if register not in aliases:
        return None
    cursor = aliases[register]
    loop_start = branch.operands[0].imm
    if loop_start not in positions or not start < loop_start < compare.address:
        return None
    body = instructions[positions[loop_start]:n]
    writes = [i for i in body if cursor.intersection(i.regs_access()[1])]
    if len(writes) != 1:
        return None
    step = writes[0]
    if (step.mnemonic != "add" or len(step.operands) != 2
            or step.operands[0].type != x86.X86_OP_REG or step.operands[0].reg != register
            or step.operands[1].type != x86.X86_OP_IMM or step.operands[1].imm <= 0):
        return None
    stride = step.operands[1].imm
    prior = [i for i in instructions[:positions[loop_start]] if cursor.intersection(i.regs_access()[1])]
    if not prior:
        return None
    initial = prior[-1]
    if (initial.mnemonic != "mov" or len(initial.operands) != 2
            or initial.operands[0].type != x86.X86_OP_REG or initial.operands[0].reg != register
            or initial.operands[1].type != x86.X86_OP_IMM or initial.imm_size != 4):
        return None
    initial_offset = initial.address - start + initial.imm_offset
    anchors = [f for f in linkages if f["offset"] == initial_offset and f["type"] == "DIR32"
               and not f.get("pointer_limit")]
    if len(anchors) != 1:
        return None
    anchor = dict(anchors[0])
    publics = [p for p in context.publics if p["symbol"] == anchor["symbol"]]
    if len(publics) != 1:
        return None
    base = publics[0]["address"]
    if "storage_name" not in anchor or "storage_size" not in anchor:
        typed = [g for g in context.typed_globals if g["address"] == base and (
            anchor["symbol"] == "_" + g["name"] or anchor["symbol"].startswith("?" + g["name"] + "@@3"))]
        if len(typed) != 1:
            return None
        anchor.update(storage_name=typed[0]["name"], storage_size=typed[0]["size"])
    offset, extent = anchor.get("addend", 0), anchor["storage_size"]
    if not 0 <= offset < stride or extent <= 0 or extent % stride:
        return None
    if (initial.operands[1].imm != base + offset or compare.operands[1].imm != base + extent + offset
            or not 0 <= base < base + extent + offset < 0x80000000
            or not 0 <= anchor["target"] < anchor["target"] + extent + offset < 0x80000000):
        return None
    # No preheader edge may enter the loop after skipping its initializer.
    for instruction in instructions[:positions[loop_start]]:
        if instruction.mnemonic.startswith("loop") or instruction.mnemonic in {"jcxz", "jecxz"}:
            return None
        if instruction.group(capstone.CS_GRP_JUMP):
            if instruction.operands[0].type != x86.X86_OP_IMM:
                return None
            destination = instruction.operands[0].imm
            if instruction.address < initial.address and initial.address < destination <= branch.address:
                return None
    # Once the limit is reached, the old cursor may only be discarded/reset.
    pending, seen = [n + 2], set()
    while pending:
        tail = pending.pop()
        if tail in seen:
            continue
        if not n + 2 <= tail < len(instructions):
            return None
        seen.add(tail)
        instruction = instructions[tail]
        reads, writes = instruction.regs_access()
        if cursor.intersection(reads):
            return None
        if register in writes:
            if instruction.mnemonic not in {"mov", "movzx", "movsx", "lea", "pop"}:
                return None
            continue
        if cursor.intersection(writes) or instruction.group(capstone.CS_GRP_RET):
            return None
        if instruction.group(capstone.CS_GRP_JUMP):
            if not instruction.operands or instruction.operands[0].type != x86.X86_OP_IMM:
                return None
            destination = positions.get(instruction.operands[0].imm, -1)
            if destination <= tail:
                return None
            pending.append(destination)
            if instruction.mnemonic != "jmp":
                pending.append(tail + 1)
        else:
            pending.append(tail + 1)
    by_offset = {f["offset"]: f for f in linkages}
    count = extent // stride
    for instruction in body:
        if (instruction.mnemonic.startswith("loop") or instruction.mnemonic in {"jcxz", "jecxz"}
                or instruction.group(capstone.CS_GRP_INT) or instruction.group(capstone.CS_GRP_IRET)
                or instruction.group(capstone.CS_GRP_PRIVILEGE)):
            return None
        if instruction.group(capstone.CS_GRP_RET):
            return None
        if instruction.group(capstone.CS_GRP_JUMP):
            if (instruction.operands[0].type != x86.X86_OP_IMM
                    or not (instruction.address < instruction.operands[0].imm <= step.address
                            or instruction.operands[0].imm == branch.address + branch.size)):
                return None
        if instruction.group(capstone.CS_GRP_CALL):
            operand = instruction.operands[0]
            if operand.type == x86.X86_OP_IMM:
                operand_offset, destination = instruction.imm_offset, operand.imm
            elif operand.type == x86.X86_OP_MEM and not operand.mem.base and not operand.mem.index:
                operand_offset, destination = instruction.disp_offset, operand.mem.disp
            else:
                return None
            call = by_offset.get(instruction.address - start + operand_offset, {})
            symbol = call.get("symbol", "")
            addresses = [p["address"] for p in context.publics if p["symbol"] == symbol]
            stdcall_import = symbol.startswith("__imp__") and re.search(r"@\d+$", symbol)
            # This compiler math helper's reviewed x86 contract preserves the
            # nonvolatile cursor. Other private runtime conventions need review.
            runtime = (symbol == "__libm_sse2_sqrt_precise"
                       and context.reviewed_linkages.get(symbol, {}).get("kind") == "runtime-function")
            leaf = leaf_call_preserves_cursor(context, call, destination, register)
            if addresses != [destination] or call.get("addend", 0) or not (stdcall_import or runtime or leaf):
                return None
        if (cursor.intersection(instruction.regs_access()[0]) and not any(
                op.type == x86.X86_OP_REG and op.reg in cursor or
                op.type == x86.X86_OP_MEM and cursor.intersection({op.mem.base, op.mem.index})
                for op in instruction.operands)):
            return None
        for operand in instruction.operands:
            if operand.type == x86.X86_OP_REG and operand.reg in cursor and instruction is not step:
                return None
            if operand.type == x86.X86_OP_MEM and cursor.intersection({operand.mem.base, operand.mem.index}):
                if (instruction.mnemonic == "lea" or operand.mem.base != register or operand.mem.index
                        or operand.mem.segment or operand.size <= 0 or offset + operand.mem.disp < 0
                        or offset + (count - 1) * stride + operand.mem.disp + operand.size > extent):
                    return None
    return dict(symbol=anchor["symbol"], target=anchor["target"], addend=extent + offset,
                storage_name=anchor["storage_name"], storage_size=extent, pointer_limit=True)


def replay_owner(image, target, publics, function, unit, *, eh_handlers=None, static_functions=None,
                 ownership_context=None):
    """Compare every owned byte, permitting only enumerated, bound fields."""
    candidate_address = int(function["address"], 0)
    target_address = unit["target_address"]
    size = unit["compare_size"]
    if int(unit.get("size", size)) != size:
        raise Incomplete("primary and owned extents need an explicit compound ownership graph")
    if int(function["size"]) != size:
        raise Incomplete("candidate PDB contribution differs from the complete declared extent")
    actual = linked_code_fields(image, publics, candidate_address, size)
    expected = expected_fields(unit)
    key = lambda row: (int(row["offset"]), row["type"], int(row["width"]))
    if sorted(map(key, actual["fields"])) != sorted(map(key, expected)):
        raise Incomplete("observed fields differ from the exhaustive linkage manifest")
    occupied = {b for row in expected for b in range(row["offset"], row["offset"] + row["width"])}
    spans = expected_data_spans(unit, size, occupied)
    try:
        record = (ownership_context.switch_owners.get(target_address)
                  if ownership_context is not None else None)
        if record and "dispatches" in record:
            if ownership_context.image is not image or ownership_context.target is not target:
                raise ValueError("compound coverage belongs to different images")
            validate_switch_owner(ownership_context, unit, record)
            if spans or actual["decoded_bytes"] < record["code_size"]:
                raise ValueError("compound coverage requires all executable bytes and no declared spans")
            # The complete code, padding, maps, target slots and relocations
            # were proved above. Data need not decode as executable x86.
            # Every byte still participates in the complete replay below.
        else:
            require_decode_coverage(actual, spans, size)
    except ValueError as error:
        raise Incomplete(str(error)) from error
    public_addresses = {}
    for row in publics:
        public_addresses.setdefault(row["symbol"], set()).add(int(row["address"]))
    observed = {key(row): row for row in actual["fields"]}
    original = target.read_address(target_address, size)
    raw = image.read_address(candidate_address, size)
    candidate = bytearray(raw)
    replayed = []
    for field in expected:
        item = observed[key(field)]
        base = int(item["candidate_target"]) - field["addend"]
        if "eh_handler" in field:
            if candidate_address != unit["candidate_address"] or function["symbol"] != unit["symbol"]:
                raise Incomplete("EH field does not belong to the actual candidate parent")
            try:
                validate_field(eh_handlers or {}, unit, field, base)
            except EHEvidenceError as error:
                raise Incomplete(str(error)) from error
        elif "reviewed_static" in field:
            from static_identity import validate_field as validate_static_field, StaticEvidenceError
            if item["instruction"] != "call":
                raise Incomplete("reviewed private callee requires a direct CALL")
            try:
                validate_static_field(static_functions or {}, field, base)
            except StaticEvidenceError as error:
                raise Incomplete(str(error)) from error
        elif field.get("local", False):
            if not candidate_address <= base < candidate_address + size:
                raise Incomplete("local field leaves its candidate owner")
            if not target_address <= field["target"] < target_address + size:
                raise Incomplete("local field leaves its target owner")
            if base - candidate_address != field["target"] - target_address:
                raise Incomplete("local field changes its offset within the owner")
        elif public_addresses.get(field["symbol"], set()) != {base}:
            raise Incomplete(f"field lacks one unique linked symbol: {field['symbol']}")
        encoded = pack_linked_value(candidate, field, item["instruction_end"], target_address)
        replayed.append({**field, "candidate_target": int(item["candidate_target"]), "encoded": encoded})
    differences = [dict(offset=i, candidate=a, target=b)
                   for i, (a, b) in enumerate(zip(candidate, original)) if a != b]
    return {"result": "exact" if not differences else "mismatch", "size": size,
            "compared_size": size, "matched_bytes": size - len(differences),
            "candidate_address": candidate_address, "raw_equal": raw == original,
            "decoded_bytes": actual["decoded_bytes"], "data_spans": spans,
            "linkages": replayed, "first_differences": differences[:32]}


class Context:
    """Hold one immutable, source-current build artifact set for a bounded batch."""
    def __init__(self, *, require_cold=False):
        self.manifest = tomllib.loads((ROOT / "config/target.toml").read_text())
        self.directory = ROOT / "build/reference-candidate"
        self.receipt_path = self.directory / "build-receipt.json"
        self.receipt = json.loads(self.receipt_path.read_text())
        self.before = self.identity()
        if self.receipt["coldness"] not in {"clean-output-graph", "incremental"}:
            raise Incomplete("unsupported candidate build kind")
        if require_cold and self.receipt["coldness"] != "clean-output-graph":
            raise Incomplete("strict replay requires a clean-output-graph build")
        if self.receipt["input_sha256"] != source_identity():
            raise Incomplete("source inputs differ from the recorded build")
        for name, value in self.receipt["artifacts"].items():
            if digest(self.directory / name) != value:
                raise ValueError("candidate artifact hash differs from the build receipt")
        target_path = ROOT / "resources/th16.exe"
        if digest(target_path) != self.manifest["target"]["sha256"]:
            raise ValueError("target SHA-256 differs from the manifest")
        if target_path.stat().st_size != self.manifest["target"]["size"]:
            raise ValueError("target size differs from the manifest")
        self.decoder = verify_capstone(tomllib.loads((ROOT / "config/tools.lock.toml").read_text())["capstone"])
        self.image = PEImage(self.directory / "th16.exe")
        self.target = PEImage(target_path)
        if not self.image.base_relocations():
            raise Incomplete("candidate lacks PE relocation evidence; link with /FIXED:NO")
        self.linked = linked_functions(self.directory / "th16.exe", self.directory / "th16.map", self.directory / "th16.pdb")
        self.publics = map_publics(self.directory / "th16.map")
        # Uniquely named compiler-generated initializer/finalizer statics that
        # own complete contributions (linked_functions) are addressable too.
        public_names = {p["symbol"] for p in self.publics}
        for function in self.linked["functions"]:
            if function["symbol"].startswith("??__") and function["symbol"] not in public_names:
                self.publics.append({"section_number": function["section_number"],
                                     "section_offset": function["section_offset"],
                                     "symbol": function["symbol"], "address": int(function["address"], 0),
                                     "flags": ["f"], "object": function["map_object"]})
        self.typed_globals = globals_with_sizes(self.directory / "th16.pdb", self.image)
        self.data_contributions = {}
        for row in pdb_section_contributions(self.directory / "th16.pdb")["contributions"]:
            if row["characteristics"] & 0x20 or not row["size"]:
                continue
            section = self.image.section(row["section_number"])
            base = self.image.image_base + section.rva + row["section_offset"]
            self.data_contributions.setdefault(base, []).append(row["size"])
        with (ROOT / "config/functions.csv").open(newline="") as stream:
            self.boundaries = {int(row["address"], 0): row for row in csv.DictReader(stream)}
        self.switch_owners = load_switch_owners(ROOT / "config/switch-owners.toml")
        self.reviewed_linkages = reviewed_linkages(self)
        from runtime_isa import review_isa, RuntimeEvidenceError
        try:
            isa_entries, self.runtime_globals = review_isa(self, ROOT / "config/runtime-globals.toml")
            if set(isa_entries) & self.reviewed_linkages.keys():
                raise Incomplete("ISA identity duplicates an ordinary linkage")
            self.reviewed_linkages.update(isa_entries)
        except RuntimeEvidenceError as error:
            raise Incomplete(str(error)) from error
        from runtime_identity import review_runtime_interiors, RuntimeEvidenceError
        try:
            runtime_entries, self.runtime_interiors = review_runtime_interiors(self, ROOT / "config/runtime-interiors.toml")
            if set(runtime_entries) & self.reviewed_linkages.keys():
                raise Incomplete("runtime interior identity duplicates an ordinary linkage")
            self.reviewed_linkages.update(runtime_entries)
        except RuntimeEvidenceError as error:
            raise Incomplete(str(error)) from error
        try:
            self.eh_handlers, self.unavailable_eh = review_handlers(self, ROOT / "config/eh-handlers.toml")
        except EHEvidenceError as error:
            raise Incomplete(str(error)) from error

        from static_identity import review_functions, StaticEvidenceError
        self.unavailable_statics = {}
        try:
            self.static_functions = review_functions(self, ROOT / "config/static-functions.toml",
                                                     unavailable=self.unavailable_statics)
        except StaticEvidenceError as error:
            raise Incomplete(str(error)) from error

    def identity(self):
        files = [self.receipt_path, self.directory / "th16.exe", self.directory / "th16.map",
                 self.directory / "th16.pdb", ROOT / "resources/th16.exe",
                 self.directory / "functions.txt",
                 ROOT / "config/target.toml", ROOT / "config/tools.lock.toml",
                 ROOT / "config/linkage-bindings.csv",
                 ROOT / "config/reference-sources.csv", ROOT / "scripts/strict_oracle.py",
                 ROOT / "scripts/oracle_fields.py", ROOT / "scripts/linked_image.py",
                 ROOT / "scripts/pdb_types.py", ROOT / "scripts/vtable_identity.py",
                 ROOT / "scripts/switch_ownership.py", ROOT / "config/switch-owners.toml",
                 ROOT / "scripts/eh_identity.py", ROOT / "config/eh-handlers.toml",
                 ROOT / "scripts/eh_member_constructor.py",
                 ROOT / "scripts/eh_allocation.py", ROOT / "scripts/eh_gs_allocation.py",
                 ROOT / "scripts/eh_aligned_audio.py",
                 ROOT / "scripts/eh_array_constructor.py",
                 ROOT / "scripts/eh_terminate.py", ROOT / "scripts/eh_ecl_boss.py",
                 ROOT / "scripts/static_identity.py", ROOT / "config/static-functions.toml",
                 ROOT / "scripts/runtime_identity.py", ROOT / "scripts/runtime_fmod.py",
                 ROOT / "scripts/runtime_atan2.py",
                 ROOT / "config/runtime-interiors.toml",
                 ROOT / "scripts/runtime_isa.py", ROOT / "config/runtime-globals.toml",
                 ROOT / "scripts/sound_data_identity.py",
                 ROOT / "scripts/audit-reference.py", ROOT / "scripts/compare-linked-function.py",
                 ROOT / "scripts/reference_bindings.py"]
        result = {str(p.relative_to(ROOT)): digest(p) for p in files}
        with (ROOT / "config/functions.csv").open(newline="") as stream:
            boundaries = [{key: row[key] for key in ("address", "size", "span_end", "current_name", "source_file")}
                          for row in csv.DictReader(stream)]
        result["config/functions.csv#boundaries"] = hashlib.sha256(
            json.dumps(boundaries, sort_keys=True).encode()).hexdigest()
        return result

    def finish(self):
        if self.identity() != self.before or source_identity() != self.receipt["input_sha256"]:
            raise ValueError("Oracle inputs changed during evaluation")

    def check_owner_evidence(self, target_address):
        if target_address in self.unavailable_eh:
            raise Incomplete(f"reviewed EH parent: {self.unavailable_eh[target_address]}")
        if target_address in self.unavailable_statics:
            raise Incomplete(f"reviewed private function: {self.unavailable_statics[target_address]}")

    def compare(self, unit):
        self.check_owner_evidence(unit["target_address"])
        source = (ROOT / unit["source"]).resolve()
        if not source.is_file() or not source.is_relative_to((ROOT / "src").resolve()):
            raise Incomplete("primary source must be maintained game code under src/")
        if unit.get("artifact_kind") != "linked-pe" or "/GL" not in unit.get("profile", []):
            raise Incomplete("unit lacks an explicit linked-PE /GL profile")
        if not any(flag.lower() == "/ltcg" for flag in unit.get("link_profile", [])):
            raise Incomplete("unit lacks an explicit LTCG link profile")
        if unit["profile"] != self.receipt["compiler_profile"] or unit["link_profile"] != self.receipt["linker_profile"]:
            raise Incomplete("unit profile differs from the attested cold build")
        matches = [r for r in self.linked["functions"] if r["symbol"] == unit["symbol"]
                   and int(r["address"], 0) == unit["candidate_address"]]
        if "reviewed_static" in unit:
            proof = self.static_functions.get(unit["reviewed_static"])
            if (proof is None or proof["source"] != unit["source"] or proof["symbol"] != unit["symbol"]
                    or proof["candidate"] != unit["candidate_address"]
                    or proof["target"] != unit["target_address"] or proof["size"] != unit["size"]):
                raise Incomplete("primary private owner differs from its reviewed identity")
            if matches:
                raise Incomplete("reviewed private primary collides with a public owner")
            matches = [proof["function"]]
        if len(matches) != 1:
            raise Incomplete("symbol lacks one complete same-start PDB owner")
        function = matches[0]
        observed_object = str(function["pdb_object"]).replace("\\", "/").rsplit("/", 1)[-1]
        if observed_object.lower() != unit["object"].lower():
            raise Incomplete("PDB object differs from the declared source owner")
        def normalized(value):
            return re.sub(r"/+", "/", str(value).replace("\\", "/")).lower()
        expected_object = "Z:" + str(self.directory / "obj" / Path(unit["source"]).with_suffix(".obj"))
        if normalized(function["pdb_object"]) != normalized(expected_object):
            raise Incomplete("PDB source object path differs from the selected producer")
        boundary = self.boundaries.get(unit["target_address"])
        if boundary is None:
            raise Incomplete("original target lacks an independently reviewed function boundary")
        if int(boundary["size"]) != unit["compare_size"]:
            raise Incomplete("complete candidate owner differs from the independent target boundary")
        if int(boundary["span_end"], 0) != unit["target_address"] + unit["compare_size"] - 1:
            raise Incomplete("target boundary has a different span end")
        self.check_boundary(unit)
        for field in unit["linkages"]:
            if field["target"] in self.unavailable_statics:
                raise Incomplete(f"reviewed private callee: {self.unavailable_statics[field['target']]}")
            if field.get("pointer_limit"):
                proof = pointer_limit(self, function, field, unit["linkages"])
                if proof is None or any(field.get(key) != value for key, value in proof.items()):
                    raise Incomplete("pointer limit lacks its bounded typed-cursor proof")
            reviewed = self.reviewed_linkages.get(field.get("symbol"))
            if reviewed and field["target"] != reviewed["target"]:
                raise Incomplete("linkage differs from the independently reviewed fixed destination")
            if reviewed and reviewed["kind"] == "runtime-interior-v1":
                from runtime_identity import validate_runtime_field, RuntimeEvidenceError
                try:
                    validate_runtime_field(self, function, field, reviewed)
                except RuntimeEvidenceError as error:
                    raise Incomplete(str(error)) from error
            addend = field.get("addend", 0)
            if reviewed and reviewed["kind"] == "sound-data-aggregate-v1":
                from sound_data_identity import validate_sound_field
                from runtime_identity import RuntimeEvidenceError
                try:
                    validate_sound_field(field, reviewed)
                except RuntimeEvidenceError as error:
                    raise Incomplete(str(error)) from error
            if reviewed and reviewed["kind"] == "runtime-global-isa-v1":
                from runtime_isa import validate_isa_field, RuntimeEvidenceError
                try:
                    validate_isa_field(field, reviewed)
                except RuntimeEvidenceError as error:
                    raise Incomplete(str(error)) from error
            if reviewed and reviewed["kind"] == "vftable" and (addend or field["type"] != "DIR32"):
                raise Incomplete("reviewed vftable permits only its exact DIR32 address point")
            if addend and not field.get("local") and "storage_size" not in field:
                addresses = {p["address"] for p in self.publics if p["symbol"] == field["symbol"]}
                sizes = self.data_contributions.get(next(iter(addresses)), []) if len(addresses) == 1 else []
                if len(sizes) != 1 or not 0 <= addend < sizes[0]:
                    raise Incomplete("interior field lacks an explicit bounded PDB storage proof")
            if "storage_size" not in field:
                continue
            addresses = {p["address"] for p in self.publics if p["symbol"] == field["symbol"]}
            typed = [r for r in self.typed_globals if r["name"] == field["storage_name"] and r["address"] in addresses]
            if len(typed) != 1 or typed[0]["size"] != field["storage_size"]:
                raise Incomplete("data addend lacks its declared unique PDB type extent")
            if not field.get("pointer_limit") and not 0 <= field.get("addend", 0) < field["storage_size"]:
                raise Incomplete("data addend leaves its typed global storage")
            target_base = field["target"]
            if not any(not s.characteristics & 0x20 and self.target.image_base + s.rva <= target_base
                       and target_base + field["storage_size"] <= self.target.image_base + s.rva + max(s.raw_size, s.virtual_size)
                       for s in self.target.sections):
                raise Incomplete("typed target storage leaves mapped non-code data")
        result = replay_owner(self.image, self.target, self.publics, function, unit,
                              eh_handlers=self.eh_handlers, static_functions=self.static_functions,
                              ownership_context=self)
        if any("eh_handler" in field for field in unit["linkages"]):
            result["auxiliary_eh_owners"] = [self.eh_handlers[(unit["source"], unit["symbol"])]]
        return {**result, "symbol": unit["symbol"], "target_address": unit["target_address"],
                "unit_sha256": hashlib.sha256(json.dumps(unit, sort_keys=True).encode()).hexdigest(),
                "extent_source": function["extent_source"], "pdb_object": function["pdb_object"],
                "pdb_module_index": function["pdb_module_index"],
                "image_sha256": self.image.sha256, "pdb_guid": self.linked["pdb_guid"],
                "pdb_age": self.linked["pdb_age"], "target_sha256": self.manifest["target"]["sha256"],
                "factory_acceptance": "not-submitted"}

    def check_boundary(self, unit):
        import capstone
        decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        decoder.detail = True
        start, size = unit["target_address"], unit["compare_size"]
        end = start + size
        reviewed_dispatch = None
        record = self.switch_owners.get(start)
        if record:
            try:
                instructions, reviewed_dispatch = validate_switch_owner(self, unit, record)
            except ValueError as error:
                raise Incomplete(f"reviewed switch ownership: {error}") from error
        else:
            instructions = list(decoder.disasm(self.target.read_address(start, size), start))
        code_size = record["code_size"] if record else size
        reviewed_dispatches = reviewed_dispatch if isinstance(reviewed_dispatch,set) else {reviewed_dispatch}
        if not instructions or sum(i.size for i in instructions) != code_size:
            raise Incomplete("target owner needs explicit trailing-data coverage")
        starts = {i.address for i in instructions}
        if any(address != start and address < end and int(row["span_end"], 0) >= start
               for address, row in self.boundaries.items()):
            raise Incomplete("target extent overlaps another independent function candidate")
        for instruction in instructions:
            if instruction.group(capstone.CS_GRP_JUMP) and instruction.operands:
                operand = instruction.operands[0]
                if operand.type == capstone.x86.X86_OP_IMM:
                    destination = operand.imm & 0xFFFFFFFF
                    if start <= destination < end and destination not in starts:
                        raise Incomplete("target branch enters the middle of an instruction")
                elif (instruction.address not in reviewed_dispatches and instruction.address + instruction.size != end
                      and not virtual_tail_call(instructions, instruction)):
                    raise Incomplete("indirect jump requires reviewed switch/owned-data extents")
        if instructions[-1].mnemonic not in {"ret", "retf", "jmp", "int3", "ud2"}:
            raise Incomplete("target extent ends in unreviewed fallthrough or non-returning code")
