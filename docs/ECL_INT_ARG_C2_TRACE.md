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
