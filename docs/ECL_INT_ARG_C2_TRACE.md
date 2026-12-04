# TH16 ECL integer-argument C2 trace notes

Target: `EclRunContext::get_int_arg_given_value`, TH16 address `0x473e40`.

## Current code-generation gap

The independent target boundary is 175 bytes. The best natural scalar candidate observed in this investigation is 166 bytes, so it is not exact and must not be treated as complete.

The important stack-reference address calculation differs:

- Target: load `stack.stack_offset`; form `value * 8` in a separate register; add `4`; add that offset to `stack.stack_offset`; load the value at `[base + this + 0x0c]` and the tag at `[base + this + 0x08]`.
- Candidate: fold the index into `stack.stack_offset` with one `lea`, then load at `[base + this + 0x10]` and `[base + this + 0x0c]`.

These are equivalent effective addresses, but not equivalent code generation. The target's separate `lea`/`add`/`add` sequence accounts for the nine-byte body-size difference. Do not use padding, inline assembly, or hand-written opcode bytes to close it.

## C2 entry points identified in MSVC 14.10.25017

Ghidra analysis of the pinned `c2.dll` identifies these relevant functions and pass labels:

- `FUN_50f0e8cc`: Global Optimizer.
- `FUN_50ea69f4`: Function Interference 2; it walks a linked IR-node list. The decompile reads a node's next pointer at `+0x04`, opcode at `+0x08`, and flag/type bytes at `+0x0c/+0x0d`.
- `FUN_50e55794`: a subsequent operand/register-constraint pass.
- `FUN_50e43071`: a later interference-node rewrite pass.
- `FUN_50f1240e`: Late Global Optimizer (Pre-Globregs).

These names are grounded in the C2 DLL's strings, cross-references, and decompilation. The exact allocator/LEA-rewrite responsibility of each helper still needs to be confirmed by tracing the target workitem through them.

## Debugging method

TH075's Meiling allocator and TH09's movement-focus work provide the useful method: break inside C2, inspect linked IR nodes and their operands, and trace node creation/rewrite/emission rather than infer from final assembly alone. The TH16-specific Ghidra export and GDB scripts are under `.analysis/c2-14.10/` and `.analysis/ecl-argument-input/` (local investigation artifacts, not source padding or generated assembly).

The target function must remain the only source focus until its 175-byte boundary and instructions are exact under the targeted Oracle. Do not proceed to the next function on the strength of a matching size alone.

## 2026-12-04 follow-up: natural source and isolated codegen delta

The tracked `get_int_arg_given_value` implementation no longer uses the earlier volatile-pointee read experiment. It now uses a non-volatile `EclStackItem` value view and reads the adjacent tag byte through the byte pointer immediately preceding that value. This preserves the scalar `int` ABI and expresses the stack-entry layout without volatile accesses.

After the incremental build, the single-function audit for target `0x00473E40` remains incomplete: original extent 175 bytes, candidate extent 166 bytes at `0x0042B000`. Capstone disassembly confirms that the mismatch is localized to address formation:

- Original: `mov eax,[esi+0x100c]`; `lea ecx,[edx*8]`; `add ecx,4`; `add eax,ecx`; then loads at `[eax+esi+0x0c]` and `[eax+esi+0x08]`.
- Candidate: `mov eax,[esi+0x100c]`; `lea eax,[eax+edx*8]`; then loads at `[eax+esi+0x10]` and `[eax+esi+0x0c]`.

The effective addresses and subsequent control flow are equivalent, but the instruction sequence differs by exactly nine bytes. The remaining problem is C2's decision to keep the scaled index plus value-member offset separate from the stack offset, rather than fold the whole expression into one base/index LEA. No exactness is claimed.

A correction to the earlier C2 trace is important: `ctx+0x20` is the linker command-line/object-list string, not an active source-file pointer. The earlier attempt to infer `AnmManagerVm.cpp` from this field was invalid, as was the subsequent source-file-filtered probe that reported zero interference hits. Those traces must not be used as source ownership evidence.

## 2026-12-04 C2 target-symbol-correlated IR capture

The candidate link was traced at the actual `FUN_50EA69F4` entry (`Function Interference 2`) with a GDB breakpoint. Rather than infer ownership from nested source strings, the trace searched the C2 symbol arena for the decorated candidate symbol and correlated the pass argument with its symbol record.

Verified hit:

- `FUN_50EA69F4` invocation: hit 991 of 1,791 in this link.
- Candidate symbol: `?get_int_arg_given_value@EclRunContext@@QAEHHH@Z`.
- Candidate C2 function-symbol record: `0x0219A354` (its name-table pointer is `0x021C632C`; the record's owner pointer is `0x0219067C`).
- At the matching pass invocation, `ECX` parameter was `0x03D3A084` and its first field (`p0`) was exactly `0x0219A354`.
- The function's C2 list head was `0x03D3B1A4`, reached through `p2=0x0CC3002C` and `p2base=0x0CC30064`.

The captured candidate IR list contains 98 main nodes and 67 linked operand nodes. The observed main-node layout is `next +0x04`, opcode `+0x08`, flags/type `+0x0c`, operand-list head `+0x34`; operand nodes use the same `next/opcode/flags` prefix. These offsets agree with the `FUN_50EA69F4` decompilation and were checked against live memory. Raw main opcodes include `0x723`, `0x707`, `0x742`, `0x74c`, `0x7bb`, `0x7bc`, `0x7ba`, and `0x7bd`; operand opcodes include `0x6f3` and `0x6f4`. Their semantic names have not yet been established, so no meaning is assigned from numeric values alone.

This is the **candidate's** C2 IR, not an original-game compiler trace. It proves that the target candidate function can be isolated at the pass and gives us a concrete IR snapshot to follow. The next step is to correlate the same `p0` symbol record through `FUN_50E55794` (operand/register constraints), `FUN_50E43071` (interference-node rewrite), and `FUN_50F1240E` (Late Global Optimizer), then determine exactly which pass folds the index/member-offset expression. The GDB trace and raw dump are under `.analysis/ecl-argument-input/`.

No exactness is claimed: the current strict audit remains 166 candidate bytes versus the independent 175-byte target boundary. The target function remains the only source focus until the natural C++ implementation is exact.

## 2026-12-04 follow-up: pass-by-pass IR snapshots and rejected 174-byte lead

The symbol-correlated trace was extended to snapshot the same function record at each pass entry. This is the same candidate function (`p0=0x0219A354`) throughout; it is not a cross-function comparison. The linked-list node/operand counts were:

| C2 entry | Invocation | Main nodes | Operand nodes |
| --- | ---: | ---: | ---: |
| `FUN_50F0E8CC` | 991 | 110 | 77 |
| `FUN_50EA69F4` | 991 | 98 | 67 |
| `FUN_50E55794` | 991 | 98 | 67 |
| `FUN_50E43071` | 2119 | 102 | 71 |
| `FUN_50E43071` | 2120 | 83 | 54 |
| `FUN_50F1240E` | 991 | 90 | 69 |

The snapshots prove that substantial graph rewrites occur between the first and second `FUN_50E43071` calls (102 to 83 nodes), while `FUN_50E55794` leaves this candidate's graph unchanged. They do not yet prove which numeric opcode represents the target address expression; that requires decoding the relevant constructors/rewriters and tracking the target node/operand identities rather than assigning meanings by opcode number.

A previously recorded 174-byte candidate was rebuilt from its exact source snapshot (`EclStackItem * volatile value_ptr`). Its byte count is misleading and the variant is rejected. The emitted stack-reference path spills the computed pointer into `[ebp+0x0c]`, reloads the value through `[eax]`, reloads the pointer, then reads the tag through `[eax-4]`. The original target does none of those stack spills: it retains the scaled offset in `ecx`, adds it to the loaded stack offset in `eax`, and performs the two field loads using the shared effective base. Thus the 174-byte experiment is not a near-match and is not an acceptable checkpoint.

The next source experiment is a natural typed-pointer element-index expression (`stack.data + stack.stack_offset / sizeof(EclStackItem) + value * 2 + 1`). Its emitted code will be inspected instruction-by-instruction; its previous 169-byte size alone is not evidence of improvement.

## 2026-12-04 follow-up: extend tracing beyond pre-Globregs

The earlier pass-chain trace ended too early to explain the final register/instruction choice. The C2 14.10 pipeline cross-references identify the missing later stages:

- `FUN_50F12A6E` reports `Late Global Optimizer (Pre-Globregs)` and invokes `FUN_50F1240E`.
- `FUN_50EB07C4` reports `Final Lower`, then `Late Global Optimizer (during CodeGenFinish)`, and invokes `FUN_50E466A2`, `FUN_50E47080`, `FUN_50DC82BC`, and `FUN_50E3B070` before finishing the function.
- The WVM codegen path reports `Wvm codegen` and calls `FUN_50F9CBB0` and `FUN_50F59948`.
- The allocator pipeline reports `Build Interferences`; its helper `FUN_50F72A4E` is called from the allocator path, followed by `FUN_50EACC78`.

`FUN_50E466A2` walks the work-item list and calls `FUN_50E4557C` with the current item in `EDX`. That gives a function-specific observation point: at `FUN_50E4557C`, compare `*(u32*)EDX` with the already identified target symbol records, then dump that item's IR state. This avoids treating a module-global `CodeGenFinish` context as if it were a function record.

The next trace should therefore capture the target work item at `FUN_50F72A4E` (Build Interferences), at `FUN_50E4557C` during CodeGenFinish, and at the WVM codegen calls. Only then can we say whether the 9-byte LEA/add difference originates in late IR rewriting, interference/register allocation, or final lowering. No source-level conclusion is drawn from the pre-Globregs snapshots alone.

Additional source experiments performed after the first note—typed `EclStackItem` indexing, split byte-offset locals, two-step pointer increment, volatile stack-offset reads, and the local entry-view type—still emitted the same 166-byte address-folded sequence. The local entry-view changed the pre-Globregs graph from 110/77 to 115/84 nodes and the post-`FUN_50F1240E` graph from 90/69 to 92/74, but the final target function bytes remained the same. These variants are rejected; the original natural source is restored before the next downstream trace.
