# TH16 `get_int_arg_given_value` address-generation investigation

Target: `EclRunContext::get_int_arg_given_value(int, i32)`, VA `0x00473E40`.

## Ground truth from the linked target

The original function is 175 bytes. The earlier natural C++ baseline emitted 166 bytes; the maintained 172-byte source is described in Current state below. The mismatch is localized to the negative stack-entry address calculation.

Original target sequence:

```asm
mov eax, [esi+0x100c]       ; EclStack::stack_offset
lea ecx, [edx*8]            ; value * sizeof(EclStackEntry)
add ecx, 4                  ; offsetof(EclStackEntry, value)
add eax, ecx
mov ecx, [eax+esi+0x0c]      ; value payload
mov al,  [eax+esi+0x08]     ; entry tag
```

Natural candidate sequence:

```asm
mov eax, [esi+0x100c]
lea eax, [eax+edx*8]
mov ecx, [eax+esi+0x10]
mov al,  [eax+esi+0x0c]
```

Both calculate equivalent addresses. The target keeps `value * 8 + 4` in a separate register and adds it to the loaded stack offset; the candidate folds `value * 8` into the base and leaves the `+4` in the memory displacements. The remaining nine bytes are a code-generation difference, not missing semantics.

## A verified adjacent control

`EclRunContext::get_float_arg_given_value`, VA `0x00473EF0`, is 229/229 exact in the same incremental build. Its natural source uses `EclStackEntry *entry`, then reads `entry->value` and `entry->type`. Its target assembly uses a single entry-base pointer and the expected `+0x10` / `+0x0c` member displacements.

That is useful evidence: the reconstructed `EclStackEntry` layout and the compiler's handling of ordinary entry/member access are correct. The integer target deliberately has a different effective base: a pointer to the value member, with the tag addressed at `value_ptr - sizeof(EclStackItem)`.

## Focused source experiments

Each experiment changed only `get_int_arg_given_value`, used the pinned MSVC 14.10 toolchain, linked incrementally, and ran `audit-reference.py --address 0x473e40`. None became exact:

| Source form | Candidate span | Result / observation |
| --- | ---: | --- |
| Natural `EclStackItem *value_ptr` plus preceding tag byte | 166 | Folded entry-base LEA; historical baseline |
| `EclStackEntry *entry`, direct member loads | 162 | Loads use entry-base displacements; not target |
| Separate value-entry and tag-entry expressions | 170 | Duplicates base/index LEA; not target |
| `EclStackItem` index `stack_offset / 4 + value * 2 + 1` | 169 | Adds `shr stack_offset, 2`; not target |
| Two-step typed-pointer increment | 166 | C2 canonicalizes back to the same folded LEA |
| Grouped typed-pointer index `value * 2 + 1` | 166 | Same folded LEA |
| Split index/base locals, either declaration order | 166 | Same folded LEA |
| Byte-pointer and `i32 *` pointer views | 166 | Same folded LEA |
| `char *` value pointer plus enum tag / raw `i32` payload | 166 | Same folded LEA |
| `EclStackItem &item = entry->value` reference view | 166 | Reference alias is lowered back to the same entry-base form |
| `this`-relative `i32 offset` temporary | 166 | Same folded LEA |
| Volatile stack-offset read | 166 | Same folded LEA |
| `HARNESS_CALLED` / `__declspec(noinline)` probe | 166 | No code-generation change |
| Volatile pointer spill experiment | 174 | Rejected: pointer is spilled/reloaded; byte count is misleading |

The exact historical pre-`9578291` volatile-pointee source was also rebuilt and produced the same 166-byte folded address sequence. No experiment used assembly, padding, or synthetic bytes.

## C2 evidence and limits

The symbol-correlated C2 trace isolates the *candidate* function record for the decorated symbol `?get_int_arg_given_value@EclRunContext@@QAEHHH@Z` at `0x0219A354`. A focused codegen trace captured a 71-main-node / 50-operand-node candidate IR list at a later C2 entry. These are candidate compiler inputs, not an IR dump from the original game's build; the original source and original C2 session are unavailable.

The 71-node capture is useful as a reproducible candidate baseline, but it does not yet identify the exact C2 rewrite that creates the folded address. Do not label candidate IR as original-target IR or assign opcode semantics from numeric values alone.

Two trace mistakes have been identified and must not be reused:

- `ctx+0x20` in the work-item was the linker command-line/object-list string, not a source-file pointer.
- At the `FUN_50E4557C` call site in `FUN_50E466A2`, `ECX` is the work-item/context and `EDX` is the current IR node. Treating `EDX` as a function record caused invalid memory reads.

The Build Interferences entry is `FUN_50F72A4E`, as shown by the C2 14.10 disassembly and its call from the allocator driver. `FUN_50F22906` is referenced from a C2 constructor path (`0x50ED90D6`), not established as the target's final lowering hook. The `th16-ghidra` provider analyzes `th16.exe`, not the separate `c2.dll`; a query for a C2 DLL address through that provider returning "no function" is not evidence that the C2 function does not exist.

## Current state

The maintained source at `dd03bad` is a natural 172-byte candidate,
using a representation copy for the payload and a typed entry accessor for
the tag. The
two-use payload-relative address form keeps the 0x0c/0x08 displacements;
computing the relative offset before the range check restores the retail
register assignments and payload/tag read order. Unsigned arithmetic
avoids signed overflow for negative global IDs.

The incremental four-owner report is
`.analysis/ecl-argument-input/representation-live/audit.json`:

- `0x423050 EnemyData::ecl_enm_create`: 518/518, `exact`.
- `0x473C90 get_int_arg`: 172/172, `exact`.
- `0x473E40 get_int_arg_given_value`: 172 of 175 bytes, `incomplete`.
- `0x473EF0 get_float_arg_given_value`: 229/229, `exact`.

The remaining native difference is the candidate's `lea ecx,[edx*8+4]`
before the range-test CMP and the retail's separate `lea ecx,[edx*8]` /
`add ecx,4` after the conditional branch and stack-offset load.
All other instruction signatures agree when branch destinations are
ignored for diagnosis. This is not complete byte equivalence.

The successful observer in
`.analysis/ecl-argument-input/relative-final-trace/events.jsonl`
shows the differing location of the shift/add sequence at AddrModes
entry, and the displacement-4 effective-address tuple after BuildAddr.
See [the detailed trace](ECL_INT_ARG_C2_TRACE.md#relative-offset-lifetime-before-the-range-check).
Keep 0x473E40 as the sole source target until the strict Oracle passes.

The next focused compiler lead is the [separate typed branch read](ECL_INT_ARG_C2_TRACE.md#separate-scaling-retained-through-a-genuine-typed-branch-read): BuildAddr does not follow the scaled index when its source symbol has no definition pointer at +0x18. The 174-byte control proves the split is possible in natural C++, but the retained 172-byte source has the correct shared load base and register allocation.
