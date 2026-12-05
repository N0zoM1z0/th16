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

## 2026-12-04 correction: CodeGenFinish argument roles and candidate-only snapshot

The downstream-stage notes above contain an incorrect register interpretation that is now superseded. In `FUN_50E466A2`, the call site for `FUN_50E4557C` is:

```asm
mov ecx, [esp+0x10]
mov edx, esi
call 0x50e4557c
```

Here `ECX` is the work-item/context and `EDX` is the current IR node. The earlier probe that treated `EDX` as a work-item and dereferenced its first field was wrong; it caused invalid memory reads. The correct node-specific filter is to compare `EDX` against node addresses previously captured from the candidate function's IR list. A later attempt to add that filter timed out before producing a validated pass-by-pass downstream trace, so it is not evidence of a rewrite at CodeGenFinish.

The focused codegen capture at `0x50E47080` did successfully isolate the candidate's own decorated symbol record and dump its IR list: 71 main nodes and 50 operands. This is a **candidate** snapshot at that C2 entry, not the original game's IR and not proof that `0x50E47080` itself is the final lowering pass. `FUN_50EB07C4` is the CodeGenFinish driver; it calls `FUN_50E466A2`, `FUN_50E47080`, `FUN_50DC82BC`, and `FUN_50E3B070` in sequence.

Two further corrections:

- `FUN_50F72A4E` is the Build Interferences entry identified by the C2 14.10 disassembly/call chain. The earlier attempt to read its context with the CodeGenFinish work-item layout was not validated and must not be used as a target hit.
- `FUN_50F22906` has a caller in the C2 work-item constructor path (`0x50ED90D6`). It has not been established as the final lowering dispatcher for this function; do not use it as evidence of the final address-expression rewrite.

The `th16-ghidra` provider is bound to `th16.exe`, not the separate `c2.dll`. A `function_context`/`disassemble` request for a C2 DLL VA through that provider returns "no function" because it is the wrong analysis image, not because the C2 routine is absent. Use the pinned C2 DLL exports/decompilation under `.analysis/c2-14.10/` and the runtime GDB trace for C2 addresses.

## 2026-12-04 adjacent-function control and final baseline

The focused audit also checked `EclRunContext::get_float_arg_given_value` at `0x473EF0`: 229/229 bytes exact. Its source uses `stack.entry_at(...)`, then `entry->value` and `entry->type`, which produces the entry-base load form. This independently validates the stack-entry layout and provides a control for the distinct integer function's value-member pointer calculation.

After the source experiments, `src/EclRunContext.cpp` was restored to the committed natural C++ baseline. The final incremental build reports `0x473E40` as 166 bytes and incomplete, while `0x473EF0` remains 229/229 exact. The next work must explain the C2 normalization on the candidate IR without treating the candidate snapshot as original-target IR or inventing a downstream pass hit.

## 2026-12-04 follow-up: exact address-generation mismatch

Rebuilt the current source and compared the exact 175-byte target against the 166-byte candidate at the same function boundary. The surrounding control flow is byte-identical through the negative-argument range check. The remaining mismatch is localized to the two stack-field loads:

- Target: load `stack.stack_offset` into EAX; form `value * 8` in ECX; add the value-field displacement `4`; add ECX to EAX; load the value from `[EAX + ESI + 0x0c]`; load the tag from `[EAX + ESI + 0x08]`.
- Candidate: load `stack.stack_offset` into EAX; fold `value * 8` into EAX with one LEA; load value/tag from `[EAX + ESI + 0x10]` and `[EAX + ESI + 0x0c]`.

The address arithmetic is equivalent, but the target's shared base is the value-field address (entry start + 4), while the candidate's shared base is the entry start. This distinction persists when the source is written using `entry_at`, a pointer to `entry->value`, a raw byte offset, or split `value_offset`/`stack_offset` locals. C2 canonicalizes these forms to the entry-start base.

Two useful negative results: (1) a volatile value/type pointer keeps the desired value-then-tag load order but still canonicalizes the base to entry start; (2) making the pointer variable itself volatile retains a distinct value pointer but spills it to the stack, unlike the target. The next experiment is to make only the stack-offset load volatile through a pointer-to-volatile member, then keep `value * 8 + 4` as a separate integer offset. This aims to retain the target's EAX base and ECX index without introducing a pointer spill.

## 2026-12-04 follow-up: target-only CodeGenFinish trace

A minimal link containing only `EclRunContext.obj` now gives a repeatable C2 trace in about 30 seconds. The GDB breakpoint condition was corrected: at `FUN_50EB07C4`, `FUN_50E466A2`, and `FUN_50E4557C`, ECX itself is the per-function work-item pointer and `[ECX]` is the symbol record. The earlier `ECX+0x60` condition selected the wrong object and silently missed the target.

For `?get_int_arg_given_value@EclRunContext@@QAEHHH@Z`, the trace observes:

- work-item record `0x0219A354`;
- pre-CodeGenFinish IR entry `0x04CCB12C` with 65/66 linked nodes depending on the pass snapshot;
- CodeGenFinish entry `FUN_50EB07C4`, work-item `0x03D3A054`, IR entry `0x03D3B174`, 74 nodes;
- `FUN_50E466A2` iterates the IR list and calls `FUN_50E4557C` with ECX=work-item and EDX=current IR node;
- the target work-item reaches the per-node helper for the slot-`0x18`/slot-`0x1a` lowering nodes, including node addresses `0x03D3FBEC`, `0x03D3CCE4`, `0x03D3E524`, and `0x03D3FA54`.

The target-only trace confirms that `FUN_50E4557C` walks the successor chain (`[EDX+4]`) and branches on the successor's node flags/type. `FUN_50E466A2` calls it at `0x50E46739`. This is a real function-correlated trace, not a scan that assumes the current node belongs to the target.

The source-expression nodes around slot `0x18` in the pre-CodeGenFinish snapshot are `0x0704`, `0x0723`, `0x0707`, `0x0723`, `0x0707`, `0x0723`, `0x0704`, `0x074B`, `0x071F`, and `0x074D`. They are the next comparison target for source variants: compare these node/operand records and their slot-`0x1a` descendants rather than judging a variant by byte count alone.

## 2026-12-04 follow-up: preserving the value-field base

Rebuilt and audited several natural typed-view variants against the 175-byte target. The 171-byte volatile-entry-value-scalar variant is the closest in total code size, but its conversion branch still returns directly: it uses cvttss2si eax followed by an early epilogue, whereas the target converts into ECX and reaches the shared mov eax, ecx return. The 166-byte parameter-reuse variants preserve that shared return shape and the target's value-then-tag load order, but C2 consistently folds the +4 field offset into the two memory displacements.

The key negative result is that changing the spelling of the pointer does not change C2's chosen common base. This remained true for:
- EclStackEntry::value member pointers;
- a value_ptr - 4 tag pointer;
- a separate EclStackEntry::type pointer;
- EclStackValueView and EclStackTagWord overlays;
- byte, i32, and EclStackItem pointer arithmetic;
- array indexing as value * 2 + 1;
- calculating the type pointer before the value load.

All of these forms still lower to stack_offset + value*8 with +0x10/+0x0c displacements, rather than the target's stack_offset + value*8 + 4 shared offset and +0x0c/+0x08 displacements.

A C2 work-item comparison is also now available. The earlier 71-node trace came from the committed 9578291 body; the later 65-node trace came from the this-base-index-times-two-plus-one experiment. The negative-stack subgraph has the same broad opcode sequence in both traces, but the surrounding nodes and parent slots differ. This is evidence that surrounding source-level IR may be affecting register allocation/codegen, not just the local pointer spelling. The next useful experiment should therefore preserve the parameter-reuse/shared-return form while restoring the extra source-level IR structure, rather than trying another equivalent pointer cast.

## 2026-12-04 follow-up: source evaluation order now matches the target

The best current natural C++ body is the load-item / load-tag / assign-parameter form:
1. read the 32-bit stack value into a temporary integer;
2. read the one-byte tag into a temporary;
3. assign the temporary integer to the second function parameter;
4. conditionally convert that parameter when the saved tag is 'f';
5. return the parameter through one shared return.

Its 166-byte candidate has the target's load ordering, parameter store, tag comparison, conversion from the parameter stack slot, and shared ECX-to-EAX return. It is materially closer than the 171-byte direct-return variant and the 165-byte volatile-reference variant, which reorder the tag comparison or split the return epilogues.

The only remaining codegen mismatch in this body is the address decomposition. Candidate loads are [EAX+ESI+0x10] for the value and [EAX+ESI+0x0c] for the tag, with EAX = stack_offset + index*8. Target loads are [EAX+ESI+0x0c] and [EAX+ESI+0x08], with EAX = stack_offset + index*8 + 4. Do not mistake the semantic equivalence for exactness; continue focusing on how to keep the value-field displacement inside the shared offset expression.

## 2026-12-04 follow-up: typed-entry and integer-address variants

The independent target image (resources/th16.exe) was decoded directly at 0x00473E40; its original extent is 175 bytes. The negative stack-reference path is exactly:

    mov eax, [esi+0x100c]       ; stack.stack_offset
    lea ecx, [edx*8]            ; value * sizeof(EclStackEntry)
    add ecx, 4                  ; offsetof(EclStackEntry, value)
    add eax, ecx
    mov ecx, [eax+esi+0x0c]     ; value.i
    mov al, [eax+esi+0x08]      ; entry.type
    mov [ebp+0x0c], ecx
    cmp al, 0x66
    jne ...
    cvttss2si ecx, [ebp+0x0c]
    mov eax, ecx

This confirms the shared base is the address of the value field (entry start + 4), with the type byte reached eight bytes before that base in the this-relative addressing form.

Additional source experiments were rebuilt and audited against this exact instruction sequence:

- EclStackEntry entries = stack.entry_at(stack.stack_offset); EclStackEntry entry = entries + value; EclStackItem value_ptr = &entry.value; value = value_ptr->i; type = entry.type emits 165 bytes, but C2 moves the type load ahead of the value load.
- Making both member reads volatile restores value-then-type order and emits 166 bytes, but C2 still selects the entry-start base and +0x10 / +0x0c displacements.
- A byte-offset local plus a pointer to the computed value address emits 165 bytes and again schedules the type read first.
- Making that pointer's pointee volatile restores value-then-type order, but the emitted address remains the same entry-start form.
- Typing the tag pointer as EclStackValueKind* instead of char* does not change the 166-byte result.

These are negative results, not progress toward exactness. They establish that the spelling of the pointer, the struct-member view, and the tag-pointer element type do not by themselves keep the value-field base alive through C2's address canonicalization. The current targeted audit remains incomplete: candidate extent 166 versus target extent 175.

Next, stop varying equivalent C++ spellings without evidence. Trace the same target symbol record through FUN_50E47080 and its FUN_50E471F0 helper in the minimal EclRunContext.obj link, and capture the relevant node/operand identities at the final lowering boundary. The goal is to identify the exact C2 rewrite that changes the shared base from stack_offset + value*8 + 4 to stack_offset + value*8 before selecting the next source representation.

## 2026-12-05 follow-up: target-correlated tuple legalization trace

The current natural C++ checkpoint is the integer-address form in `src/EclRunContext.cpp`: it materializes `stack_offset`, computes `value * sizeof(EclStackEntry)`, adds `offsetof(EclStackEntry, value)`, and performs volatile value/tag reads through the resulting value-field pointer. The incremental build succeeds. The focused audit still reports 166 candidate bytes against the independent 175-byte target; this checkpoint is explicitly not exact.

A fresh one-object C2 14.10.25017 link was traced with the decorated target symbol record `0x0219A354` correlated through the pass entry points. For this source candidate, the observed main-node counts were 114 before Pre-Lower Global Opts, 100 before Function Interference 2, 82 after Function Interference 2, 81 before Lower, 91 after Lower, 90 before Late Global Opt (Pre-Globregs), 92 before NColor, 86 after NColor, and 74 before CodeGenFinish. These are candidate IR snapshots, not original-game IR.

The focused tuple trace finds a target-correlated instruction node at `0x03D3D724` during `LoLegalTupleDstSrcs` (runtime addresses are link-local). Its node record contains a nested `0x0723` node at `0x03D3DE54`; another nested operand record carries the `0x100C` displacement corresponding to the stack-offset member access. This gives a concrete graph fragment to follow through tuple legalization, rather than inferring ownership from an opcode count or a global compiler pass.

`FUN_50ED77BA` (`LoMOVorLEAHelper`) was decompiled separately. It selects a register/opcode class from the operand type/size/flags; it is not itself the address-folding rewrite. The separate `AddrModes` entry `FUN_50ED3F40` did not yield a target-correlated hit in this minimal link, so it is not currently attributed as the source of the mismatch.

Next: take a recursive snapshot of the current target graph and capture the nested `0x0723` child plus its `0x100C`-bearing operand immediately before and after `LoLegalizeTuple` / `LoLegalTupleDstSrcs`. Determine whether the base/index expression is rewritten there or in a subsequent lowering step before making another C++ source change. No exactness is claimed.


## 2026-12-05 final CodeGenFinish trace

The earlier `FUN_50E47080` hits were not all the final code-generation invocation: the same decorated symbol record is visited from several C2 callers and more than one work-item context. Filter the pass by its return address from `FUN_50EB07C4`: callsite `0x50EB0951`, return `0x50EB0956`. This isolates the final target work item at `0x03D3A054`, whose IR-list head is `0x03D3B174`. The other repeatedly observed context `0x04CCA00C` belongs to a different pass invocation and must not be used as the final CodeGenFinish snapshot.

The pinned C2 image base is `0x50D60000`. Therefore `FUN_50EF4CB0` has RVA `0x00194CB0` (not `0x019E4CB0`). Use callsite return-address breakpoints for post-call snapshots: a `FinishBreakpoint` armed at a function-entry breakpoint can bind to the caller frame before the callee prologue and report the outer function's return instead.

For the final `0x03D3A054` work item, the call-return snapshots show:

- `FUN_50E47680`: 72 nodes before and after; no IR-list change.
- `FUN_50EF4CB0`: 72 nodes before, 87 after; inserts 15 nodes with opcode `0x7BB` and rewrites existing node fields/edges.
- `FUN_50E471F0`: 87 nodes before and after; no node or operand change.

This supersedes the earlier inference from the `0x04CCA00C` context. The `0x7BB` nodes created by `FUN_50EF4CB0` are the next IR objects to follow through the later lowering/code-generation path. `FUN_50DC82BC`, called by `FUN_50EB07C4` after `FUN_50E47080`, is the large downstream lowering routine and is the next compiler target.

The native/candidate instruction difference is now explicit. The reference keeps the scaled index in `ECX` (`lea ecx,[edx*8]`, `add ecx,4`, `add eax,ecx`) and then loads from `[eax+esi+0xC]` / `[eax+esi+0x8]`. The current candidate folds the index into `EAX` (`lea eax,[eax+edx*8]`) and uses `[eax+esi+0x10]` / `[eax+esi+0xC]`. These are equivalent effective addresses but not the same code generation. Both the committed source form and the current dirty source form still produce a 166-byte candidate; neither is exact against the 175-byte reference. Do not count either as progress toward exactness.

## 2026-12-05: symbol-resolved SSA trace and typed stack access

The existing pinned C2 PDB symbol index in
`.analysis/step-back-compiler/symbols.json` resolves the functions directly.
Use the image base `0x50D60000` when converting its RVAs to the Ghidra VAs.
This corrects the provisional names assigned from the stripped image:

| C2 VA | PDB symbol name |
| --- | --- |
| `0x50E47080` | `FgBuildFlowGraph` |
| `0x50EF4CB0` | `FgBuildBasicBlocks` |
| `0x50E471F0` | `FgAddAllArcs` |
| `0x50DC82BC` | `LateGlobalOptimizePostColor` |
| `0x50E7C3A0` | `SsaOptimize` |
| `0x50E7CF98` | `SsaGoptRename` |
| `0x50DF4B10` | `SsaGoptOptimize` |
| `0x50DF6480` | `SsaGoptPageInPhis` |
| `0x50DF6E90` | `Tuple::Alloc` |
| `0x50DF6AF0` | `Tuple::Copy` |

The watchpoint on the candidate tuple storage at `0x03D3D794` sees
`Tuple::Alloc` recycle a 44-byte record and `Tuple::Copy` populate it
while `SsaGoptPageInPhis` is active. The fresh debugger log is
`.analysis/ecl-argument-input/c2-function-codegen-gopt-watch2-target.txt`.
This is a tuple lifetime transition, not evidence that the watched field
is a persistent child of the same expression or that phi paging performs
the address fold. In particular, comparing arbitrary fixed-size words
across adjacent allocation boundaries is not a valid expression-tree
comparison. The pre-Lower `mr`/`mv` address displacement remains the more
reliable control. The exact source of the displacement reassociation is
still unresolved. The PDB also identifies `OptExpr2` at `0x50DF2AE0` and
`FactCanonSort` at `0x50E3D0D0`; correlate the address arithmetic with their
actual operands before attributing any further transformation to them.

### New source controls

Same-class probes use the pinned `/GL` and `/LTCG` profiles and scratch
copies of `Ecl.h`; none modifies the production header. The generated
sources, response files and maps are retained under
`.analysis/ecl-argument-input/{typed-peek,cursor-peek,byte-storage,inout-peek,typed-final}/`.
The map Rva+Base column is used for diagnostic disassembly.

- The stack-tail/cursor forms and `ptrdiff_t` forms produce the same 166-byte
  address fold. A narrow signed index introduces an additional sign extension.
- Copying the payload via `memcpy`, including a separate tag copy, does not
  prevent folding. Copying the whole record can instead move the tag test
  before the payload load.
- TH128's byte-array stack representation motivates a scratch `u8 data[0x1000]`
  control. It retains the same displacements as the `EclStackItem` array, so
  there is no basis to change the production stack storage type for this mismatch.
- Inlined input/output argument helpers do not recover the independent offset;
  the tested forms emit a 165-byte tag-first candidate. A wide-offset control
  also returns to the 166-byte folded form.
- The final typed-entry source uses the existing `entry_at` helper, a signed
  eight-byte entry stride, the `EclStackItem` union and `EclStackValueKind`.
  It preserves the payload-before-tag ordering without volatile reads, raw
  object-address casts, or a spilled offset. This is the retained source at
  `991aff1` (`gpt-web: restore typed ECL stack argument access`). The source
  checkpoint still emits the 166-byte folded candidate, not a new exact owner.

The incremental project build and complete-owner focused audit are preserved
in `typed-final/build-checkpoint.log` and `typed-final/checkpoint-audit.json`
within the experiment directory. The audit confirms three existing exact
owners and one incomplete owner:

| Original VA | Owner size | Local strict result |
| --- | ---: | --- |
| `0x423050` | 518 | exact |
| `0x473C90` | 172 | exact |
| `0x473E40` | 166 of 175 | incomplete |
| `0x473EF0` | 229 | exact |

No Factory acceptance was submitted. The historical 175-byte owner from
`73a5596` contains inline assembly and is not a natural-source solution.
Do not count the current checkpoint or that historical experiment as a
new exact function. Earlier dirty source variants were saved in the ignored
`dirty-snapshots/` directory before replacing only the target function body.

### Natural-link and cross-translation-unit controls

Removing the target's forced `/INCLUDE` retention (the `NATURAL_LINK`
annotation) leaves it reachable through the three real calls in
`EnemyData::ecl_enm_create`. The incremental audit under
`.analysis/ecl-argument-input/natural-link/audit.json` gives the same 166-byte
incomplete owner and preserves the three exact neighboring/caller owners.
Their complete unit hashes are unchanged. Thus the forced retention is not
the explanation for the address difference; retain the natural linkage.

The separate-translation-unit controls in `cross-tu-peek/` and
`cursor-pop-cross-tu/` expose a different LTCG address shape: an out-of-line
entry-pointer helper, once inlined, produces a 168-byte candidate with an
absolute entry pointer, whereas the relative payload-offset and copied
cursor controls mostly produce the 166-byte folded form. The separate
relative payload/tag helper control produces 175 bytes but reloads the
stack offset and uses ESI for the payload; it is not the target sequence.
Reusing `pop_int` by temporarily adjusting the actual stack cursor emits
extra stores (or retains a helper call), also absent from the target.
These controls do not justify adopting a new stack API in production.

### Isolate the first additive reassociation

The aligned-offset control batch under
`.analysis/ecl-argument-input/aligned-offset/` distinguishes arithmetic
reassociation from register allocation. The ordinary byte-offset addition
produces 166 bytes. Encoding the payload word in an aligned eight-byte slot
with OR or XOR produces 173 bytes: the two loads now have the retail
`this + offset + 0x0c` and `this + offset + 0x08` displacements. However,
the scale-only LEA writes EAX, the bitwise instruction is not ADD, and the
stack offset is added directly from memory. These are counterexamples, not
production source candidates.

A read-only C2 trace of the two same-class probes, differing only in the
addition/OR operator, is retained in `aligned-phase-diff/events.jsonl` and
`prelower-subpasses/events.jsonl` below the experiment directory. Both debug
links completed. At the entry to `dop2_PreLowerGlobalOpts`, the arithmetic
control contains `mul(value,8)`, `add(scaled,4)`, an offset local, the
stack-offset load, and the separate addition of the stack's 0x0c object
offset. The OR control contains the corresponding distinct OR tuple.
The `RefOptimizeLifetimes` return leaves those expressions intact.

The first observed reassociation is at the return of `GlobalOptimize`
(callsite 0x50F0E96C, return 0x50F0E971). In the additive control, the
value-address chain now contains `add(value,2)`, `mul(index,8)`,
the stack-offset load at `this+0x100c`, and addition of `this`.
This is the original 4-byte payload displacement plus the 12-byte
embedded-stack displacement combined into the scaled index. The OR control
still has `mul(value,8)`, `or(scaled,4)`, and the separate 0x0c stack
displacement. `SymGarbageCollection`, `OptFuncExpr`, and `ItfFuncInterf2`
do not introduce this first reassociation.

The finer return-site trace in `global-subpasses/events.jsonl` shows that
`GoptCanonStructOffsets`, `GoptRebuildFlowGraph`,
`GoptSimpleConstantFoldFunc`, and `GoptCanonicalize` have not yet combined
these additions. The later SSA/optimization path inside `GlobalOptimize`
requires further investigation. Some SSA return sites were not visited in
this invocation; their absence is not evidence that SSA was skipped.
This supersedes the earlier attribution to the interference pass. No
original compiler IR is available, and no match status changes.

### Single-use propagation and independent cursor controls

The broader return-site observer in `global-path/events.jsonl` reached the
`GoptSingleUseCopyProp` call at 0x50E7E423 (return 0x50E7E428). Immediately
before that call, the additive probe still has `_offset = value*8+4` and a
second assignment incorporating the stack cursor. After the call, the
local assignments have been eliminated, and the address chain is
`stack_offset + value*8`, `+this`, `+0x0c`, `+4`. The later trace at
`Vectorize_Finish` (0x50E7FA6E) already contains `(value+2)*8` and the
separate stack-offset load. Thus single-use copy propagation exposes the
additive chain to reassociation; the precise subsequent rewriting routine
between these observations is still unresolved. The broader observer timed
out after recording the relevant snapshots; it is not a completed link
or a match receipt.

The subsequent `narrow-offset/` probes preserve the value displacement by
narrowing the relative byte offset to a signed 16-bit quantity. They emit
`lea eax,[edx*8+4]; cwde; add eax,[esi+0x100c]` and 171-byte diagnostic
bodies. The extra sign extension and changed instruction ordering reject
this representation as a retail match. Wide intermediate arithmetic folds
back to the 166-byte form. The `cursor-aggregate/` controls try two-field
nonmutating cursor views, by-reference/by-value cross-TU accessors, and two
independent uses of the relative offset in the value/tag accesses. These
also fold the displacement or change the address base; none reproduces the
retail body. The maintained typed-entry source is preferable to these
unmatched alternatives.

The scratch profile comparison in `profile-controls/` confirms that the
same additive/bitwise controls preserve their respective body forms in
ordinary optimized COFF, default LTCG, and LTCG with `/Ob1`. The `/O1` and
size-oriented controls also did not reproduce the retail bytes; the bounded
linear disassembly windows for those profiles are not function extents.
There is no evidence here for a production compiler-profile change.

### Two real address uses preserve the payload displacement

The new scratch controls under `two-use-offset/` and `shared-base/`
show that changing the stack storage declaration is unnecessary. Capture the
stack-top pointer for the payload read, then form the tag address from the
stack's byte cursor and the same payload-relative offset. The two reads
share the offset, but not a single source-level pointer expression.

In the actual incrementally linked game candidate this natural source gives
a 171-byte body at 0x473E40. It has the correct shared payload-relative
address and the retail 0x0c/0x08 load displacements, but the register roles
and tag-test ordering differ. The scaled index and four-byte adjustment
are combined in a single LEA, rather than the retail's separate ADD.
The focused report `two-use-live/audit.json` preserves the 518-, 172- and
229-byte exact caller/neighbor owners and reports the target incomplete.
The length is not a measure of exactness: the original 166-byte control
has more identical register-specific instructions. Retain the new
candidate as an address-formation investigation checkpoint, not an exact
solution.

The successful read-only link trace in `two-use-trace/events.jsonl`
explains why this is a different compiler path. At the return of
GlobalOptimize, the two-use control retains the multiply, the separate
addition of 4, and the named relative-offset local. The common base is
then used for the value and tag displacements 0x0c and 0x08. These remain
through OptFuncExpr and Mul2Shift. AddrModes combines the scale and
constant into its effective-address tuple (opcode 0x12, scale/index
operand, displacement 4). The later lower-entry snapshot retains that
effective address. The 166-byte typed-entry control instead uses the
entry-relative base.

An AddrModes-scoped trace in `addrmodes-two-use/events.jsonl` hit
BuildAddr 50 times, MakeEa 5 times and LoadIndirs 8 times. The earlier
LoptGenAddressModeExpression and LoptRewriteAddAsLEA probes had no hits
in this scope. In particular, BuildAddr receives the actual add-of-4
tuple, rather than a guessed adjacent tuple-pool record.

### Relative-offset lifetime before the range check

The `range-cursor/` and `relative-lifetime/` controls change where the
payload-relative offset is calculated. Computing it before the negative
stack-reference range test, with unsigned arithmetic to avoid signed
overflow for global IDs, keeps the offset live while the range-test
temporary occupies EAX. The allocator then chooses ECX for the scaled
relative offset and EAX for the stack cursor, as in the retail body.

The ordinary project build of this source is 172 bytes, and its focused
audit is `relative-live/audit.json`. The caller and both neighboring
argument readers retain their exact verdicts. A complete linear instruction
comparison, disregarding only branch destinations for this diagnostic,
now has one replacement: the candidate emits
`lea ecx,[edx*8+4]` between the range-check LEA and CMP, while the retail
emits `lea ecx,[edx*8]` and `add ecx,4` after the conditional branch
and stack-cursor load. All the remaining mnemonic/operand signatures
match, including the payload-before-tag reads, conversion, and exits.
The resulting branch displacements and extent still fail strict replay.

Keep this 172-byte source as the current natural checkpoint. Computing
only the scaled part before the condition, then adding 4 within the
branch, returns to the 171-byte register/order mismatch. The remaining
question is therefore the relative expression's lifetime and effective
address lowering, not another spelling of its arithmetic.

A final paired observer in `relative-final-trace/events.jsonl` confirms that
the range-check-relative scheduling difference is already present before
AddrModes. The 172-byte control has the shift and add of 4 before the
range-check addition/comparison at entry; the 171-byte control has both
after that check. At return, both use the effective-address tuple with
displacement 4. Each invocation hit BuildAddr 50 times, MakeEa five times,
and LoadIndirs eight times. This excludes final instruction scheduling as
the initial cause of the different basic-block placement. The
`normalized-range/` counterexamples instead use the range-check result
(value+100) as the scaled index and produce a different displacement;
they do not fix either remaining discrepancy.

### BuildAddr follows the scaled-offset definition

The focused debugger link in `buildaddr-path/` scopes breakpoints to the
add-of-4 tuple in the 171- and 172-byte controls. At entry, the add's source
symbol has a definition pointer at +0x18. The actual path through
BuildAddr is 0x50ED4371 (add constant), 0x50ED470F (follow definition),
0x50ED4B6E (shift candidate), 0x50ED4BA0 (check existing scale),
0x50ED4BC2 (set scale), and 0x50ED50CE (emit scaled effective address).
At the last site the displacement accumulator is 4 and the scale
accumulator is 8. MakeEa returns an opcode-0x12 tuple with an opcode-0x6f9
effective-address operand. Both controls followed this path; the debugger
link exited normally. This is evidence from compiler instructions and
register/local values, not an inference from final machine-code length.

A natural nonmutating stack cursor with inline advance/retreat methods
(`relative-cursor-inlines/`) either folded the address again or retained
duplicate cursor loads. Reusing the cursor's scalar/union storage as the
decoded result (`cursor-result-reuse/`) did not eliminate the LEA folding:
the 175-byte forms add an EDI save and change the load order.
The `relative-union-input/` experiment passes a real EclStackItem by value;
even with the improved relative addressing it changes parameter register
allocation and produces shorter, different bodies. These controls do not
justify changing the original integer ABI or stack layout.

The `entry-tag/` controls show that the tag can use the existing
`EclStack::entry_at` accessor instead of a hand-cast tag pointer without
losing the relative-address shape. The retained source uses that typed
accessor, subtracting the payload member's offset to reach its containing
entry. The incremental report `entry-tag-live/audit.json` has the same
172-byte extent and the same remaining instruction difference, with all
three caller/neighbor owners exact. This is a source cleanup, not an
additional exact function.

### Separate scaling retained through a genuine typed branch read

The `typed-branch-loads/` probe reads the raw payload and tag as before,
then reads the integer member through the typed entry in the integer
case. In the `probe_inside_top_int` control the redundant payload load
survives GlobalOptimize, but the complete emitted body ultimately has
only one payload load. Its AddrModes-return and Lower-entry snapshots in
`branch-load-trace/events.jsonl` contain a scale-eight effective address
with displacement zero (0x6f9), then a separate effective address with
displacement four (0x6f6). The earlier single-use control instead has
one scale-eight address with displacement four. This demonstrates that
a second real use of the scaled index can prevent the shift/add folding
without volatile qualifiers or forced spills. Later optimization still
uses two different bases in the 174-byte control: EDI for the payload
address, and EAX for the tag address after the separate ADD. The extra
EDI save and altered loads reject it as a source match. The additional
`branch-shared-address/` controls preserve or remove these differences
in other combinations, but none matches all target instructions.

The byte-storage representation experiment in `representation-reads/`
also shows that a four-byte memcpy into EclStackItem is equivalent to
the direct union-pointer load in the retained compiler context. The
maintained source now copies the representation from a const byte view,
rather than dereferencing a reinterpreted union pointer. Its incremental
report `representation-live/audit.json` confirms the 172-byte owner and
the three exact controls, with the same outstanding LEA/ADD difference.

The paired `branch-def-path/events.jsonl` observer now captures the actual
decision at BuildAddr's 0x50ED4403 test. The 172-byte control has a nonzero
source-symbol definition at +0x18, follows it into the shift, and reaches
the scaled-EA emitter at 0x50ED50CE. The 174-byte typed-branch control has
zero at +0x18 and reaches the plain-EA emitter at 0x50ED4B22, with
displacement four and scale one. Its separate scale-eight calculation
already exists. This is the concrete definition-chain distinction to
preserve while correcting the shared memory base.

As in the TH075/TH09/TH10 compiler observers, check the debugger link
against the ordinary link before using these results. The PDB contribution
comparisons in `branch-load-trace/debugger-control.json` verify identical
complete body bytes and relocation records for the 171-, 172-, 172- and
174-byte paired controls. No debugger-modified input is used as production
evidence.

A small native semantic fixture in `representation-semantics/` compiles
the actual extracted getter source with a separate COFF driver and minimal
test VM. Its 9,952 cases cover all 100 negative stack-reference depths and
16 mask positions with integer, fractional-float and other tags, local
offsets, literal arguments, and negative global IDs including INT_MIN.
All passed, including the 96 expected virtual global calls and preservation
of the stack and frame cursors. This verifies the source behavior in the
fixture, not equivalence to the original machine code or Factory acceptance.

### Late register allocation refolds the independent scale

The split-index control has a zero-displacement scale-eight tuple and a
separate displacement-four tuple through Lower, Globregs, and the entry
to NColor. The paired observers in `late-branch-trace/` and
`late-regalloc-returns/` bracket the subsequent address rewrite at
NColor, rather than the earlier global optimizer.

The narrower `ncolor-relative/events.jsonl` observer follows the actual
function frame at the subpass return sites. NColCanon renames the
operands; NColSubsumption combines copies and still leaves both
effective-address operations. The decisive change occurs at the return
from NColFoldTooCheap (call 0x50DD7465, return 0x50DD746A). It marks the
scale and displacement definitions as placeholders and substitutes the
original argument into the payload and tag address operands. The payload
still has the independent stack-top pointer, and the tag now has the
stack cursor plus the scaled argument. NColRemovePlaceholders removes
the abandoned definitions. The final lowerer produces an ADD of four
but does not restore the retail shared integer base.

All four normal/debugger links of the 172- and 174-byte controls agree
in complete PDB contribution bytes and relocation lists; see
`ncolor-relative/debugger-control.json`. The same 174-byte source
was compiled in the actual game (`split-index-live/trial.cpp` and
`audit.json`), not merely in the isolated harness. Its separate ADD
still uses EAX and it saves EDI for the payload address. The caller and
two neighboring getters pass. The 172-byte representation-copy source
was restored and incrementally rebuilt; the report is
`ncolor-retained/audit.json`.

This distinguishes two separate barriers to the retail code: BuildAddr
must leave the shift and addition separate, and NColFoldTooCheap must
not substitute them into two different memory bases. The 174-byte
counterexample solves only the former. Do not retain it based on extent.

The `tuning-controls/` probes rule out the tested tuning changes as a
solution for these inputs: explicit blend/SSE2 and fast/strict FP modes
retain the fused LEA; Atom changes the exact neighboring integer getter
and still fuses the displacement. AVX changes the floating conversion
encoding. Disabling intrinsics leaves an actual memcpy call and a
193-byte body (the isolated link required the static CRT libraries).
The `layout-controls/` probes preserve all offsets while replacing the
stack storage with byte, unsigned-word, or entry arrays and testing an
unsigned cursor. Every layout produces the same respective 172- and
174-byte functions. None warrants a production layout or compiler
configuration change.
