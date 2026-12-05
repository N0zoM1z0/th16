# ECL integer argument code generation

Scope: `EclRunContext::get_int_arg_given_value`, target VA `0x00473e40`, expected length 175 bytes. Keep this as the active function until the strict oracle reports `exact`.

## Verified neighbours

- `EclRunContext::get_int_arg`, target `0x00473c90`: 172/172 exact.
- `EnemyData::ecl_enm_create`, target `0x00423050`: 518/518 exact.
- `get_int_arg_given_value` remains incomplete. The restored committed C++ baseline builds to candidate VA `0x0042b000`, symbol span 166 bytes; the independent target boundary is 175 bytes.

The focused audit at `.analysis/ecl-argument-input/restored-baseline.json` reports one exact and one incomplete function. Do not infer exactness from a successful build or from symbol size.

## Candidate symbol provenance and scalar source baseline

The earlier inference that the target takes `EclStackItem` by value was unsupported. The GDB trace that found `?get_int_arg_given_value@EclRunContext@@QAEHHH@Z` attaches to the **candidate link** launched by `trace-c2-target-symbol-scan.py`, not to the original game's linker. That live symbol record therefore describes the candidate object only. The `...HTEclStackItem@@@Z` spelling likewise came from the candidate map during the temporary union-signature experiment. Neither is independent original-target symbol evidence.

The committed source baseline (`98a9707`) declared the function as `i32 get_int_arg_given_value(int, i32)` and its three `EnemyData::ecl_enm_create` callers passed `.i`. That scalar source ABI has been restored, and a focused build emits `?get_int_arg_given_value@EclRunContext@@QAEHHH@Z`. The target machine-code calling sequence alone cannot distinguish a 32-bit integer from a 32-bit union passed by value, so retain the baseline scalar signature without claiming that the candidate C2 record proves the original ABI.

With the scalar signature, a branch-local `i32 argument = value` reproduces the target's late read into EDX after the variable-mask test and its separate fallback read. A `volatile` parameter was rejected: it forced repeated stack reloads and grew the candidate to 184 bytes.

## The nine-byte code-generation delta

The surrounding function body and control flow match. The difference is localized to formation of the negative expression-stack entry address.

Original target, starting at function offset `0x69`:

```asm
mov eax, [esi+0x100c]       ; stack.stack_offset
lea ecx, [edx*8]
add ecx, 4                  ; EclStackEntry::value offset
add eax, ecx
mov ecx, [eax+esi+0x0c]     ; value
mov al,  [eax+esi+0x08]     ; tag
mov [ebp+0x0c], ecx
cmp al, 0x66
```

The current candidate folds the index into the base instead:

```asm
mov eax, [esi+0x100c]
lea eax, [eax+edx*8]
mov ecx, [eax+esi+0x10]
mov al,  [eax+esi+0x0c]
mov [ebp+0x0c], ecx
cmp al, 0x66
```

This is a 9-byte code-size difference: the target keeps `value*8+4` in a separate index register and adds it to `stack_offset`; the candidate folds `value*8` into the base and absorbs the `+4` into the two memory displacements. The subsequent float conversion, integer return, global lookup, and fallback paths correspond after this shift.

`get_int_arg` is a useful control: its target uses the folded base form with value/tag displacements `+0x10/+0x0c`, and its source is exact. `get_int_arg_given_value` instead uses the value-field offset `+4` in the computed offset and displacements `+0x0c/+0x08`.

## Experiments and guardrails

Tested natural C++ forms include direct byte offsets, `EclStackEntry` views, entry/value pointers, split index/base temporaries, 32-bit stack-word indexing, references, unsigned offsets, volatile pointee/pointer forms, a volatile stack-offset load, and a no-inline annotation. None passed the independent strict oracle. The volatile-pointer experiment produced a 174-byte candidate symbol span, but that was **not** 174 matching bytes: its code still used the folded address form and the remainder included padding. Do not count it as partial byte exactness.

The working tree was restored to the committed natural C++ baseline after experiments. The experiments and disassemblies remain under `.analysis/ecl-argument-input/`; they are not production source changes. No assembly, padding, or synthetic byte patch is acceptable.

## C2 target IR correlation (2026-12-04)

The candidate's `FUN_50EA69F4` (`Function Interference 2`) pass is now correlated by symbol record rather than source-path guesses. The C2 arena contains the candidate decorated symbol `?get_int_arg_given_value@EclRunContext@@QAEHHH@Z`; at pass hit 991, the pass argument's first field is exactly the function-symbol record `0x0219A354`. Its IR list head is `0x03D3B1A4`, reached through `p2=0x0CC3002C` and `p2base=0x0CC30064`.

The live IR capture has 98 main nodes and 67 operand nodes. Main nodes expose `next` at `+0x04`, opcode at `+0x08`, flags/type at `+0x0c`, and operand-list head at `+0x34`; operand nodes have the same leading layout. The numeric opcodes are recorded in `.analysis/ecl-argument-input/c2-function-interference-symbol.txt` but are not yet semantically decoded. This is candidate IR, not original-game IR.

The earlier `ctx+0x20` source-file theory was wrong: that field is the linker command-line/object list. Disregard the source attribution and zero-hit source-file probe that depended on it. The next exacting step is to follow the same `p0` record through `FUN_50E55794`, `FUN_50E43071`, and `FUN_50F1240E` to identify the pass that changes the candidate's offset expression into the folded base/index form. Continue to keep this function as the sole source focus until the strict oracle reports `exact`.


## C2 phase-trace correction (2026-12-04)

The earlier `trace-c2-ecl-codegen-node-lowering.py` label was misleading. Its important breakpoint at VA `0x50E47246` is inside `FgAddAllArcs` (entry `0x50E471F0`), while `0x50EF4CB0` is `FgBuildBasicBlocks`. Those traces observe flow-graph construction and arc creation, not the compiler's `Lower` pass. Do not treat their `LOWER_NODE` labels as proof that instruction lowering was observed.

For the configured `c2.dll` image base `0x50D60000`, the actual phase entry points identified from the compiler symbol map are:

| Phase | VA | RVA |
|---|---:|---:|
| `dop2_InitialOptsAndSetup` | `0x50ECA9A6` | `0x14B9A6` |
| `dop2_PreLowerGlobalOpts` | `0x50F0E8CC` | `0x1AE8CC` |
| `Lower` | `0x50F6BE20` | `0x20BE20` |
| `dop2_PostLowerPreRegAllocGlobalOpts` | `0x50F12A6E` | `0x1B2A6E` |
| `NColor` | `0x50DD70A0` | `0x0770A0` |
| `Schedule` | `0x50F79629` | `0x219629` |
| `dop2_CodegenFinish` | `0x50EB07C4` | `0x1507C4` |
| `GrgIdentifyCandidates` | `0x50E55794` | `0x0E5794` |
| `MscConvertVolatileOps` | `0x50E43071` | `0x0E3071` |
| `LateGlobalOptimizePreColor` | `0x50F1240E` | `0x1B240E` |
| `dop2_CodegenUpdate` | `0x50EB1018` | `0x151018` |

The target function's symbol record can be recognized in several pass contexts, but that alone does not identify its live IR graph: some contexts have no valid `p+8` IR pointer, and `GrgIdentifyCandidates` operates on a region/graph object rather than the same function-context layout. Follow the expression's IR node and source operands (`p0`) through those structures instead of assuming every pass receives the same `tagFUNC` pointer.

The natural typed-index experiment `stack.data + stack.stack_offset / sizeof(EclStackItem) + value * 2 + 1` expresses the required byte offset `stack_offset + value * 8 + 4`. Its earlier focused audit measured 169 bytes against the 175-byte target, so it remains a non-exact candidate. The `register volatile` offset experiment measured 179 bytes and is not the preferred source form. The current common-return union-mutation trial has not yet received a fresh focused audit. No exactness claim should be made until the target function's full extent and bytes are accepted by the focused oracle.


## Address-base and evaluation-order probes (2026-12-04)

The target's negative-stack block is now compared against the adjacent `get_float_arg_given_value` control. The float getter's entry-pointer form (`stack.entry_at(stack.stack_offset - (i32)(-value * sizeof(EclStackEntry))`) produces the expected entry-base addressing in both target and candidate. The integer getter is different: its target forms a value-field byte offset before the loads, so the shared base register denotes the value field rather than the start of the tagged entry.

The exact target integer sequence is:

```asm
mov eax, [esi+0x100c]       ; stack_offset
lea ecx, [edx*8]            ; value * sizeof(EclStackEntry)
add ecx, 4                  ; offsetof(EclStackEntry, value)
add eax, ecx
mov ecx, [eax+esi+0x0c]     ; value word
mov al,  [eax+esi+0x08]     ; tag byte
mov [ebp+0x0c], ecx
cmp al, 0x66
```

New compiler probes establish these distinctions:

- A `volatile` scalar holding `value*8+4` does stop C2 from absorbing `+4` into the memory displacement. However, C2 spills that scalar to `[ebp+0xc]`, then loads `stack_offset` into the other register; the result is longer than target and reverses the target's register roles.
- Declaring `stack_offset` first and then computing a `register volatile` index still spills the index. `register` is not a reliable way to force this local into ECX under this compiler.
- Computing the value and tag addresses independently prevents common-subexpression sharing. It produces separate item-index and tag-index calculations (178-byte owner), not the target's shared offset.
- A `u8*` base with two pointer increments and a pointer-to-volatile-entry view both fold back to the same `+0x10/+0x0c` memory displacements.
- Item-pointer preincrement changes the scale domain to `stack_offset >> 2` and `value*2`; it grows the function to 169 bytes and is not target code.

The adjacent float getter is a useful control: its candidate and target both use a single entry-base offset followed by `+0x10/+0x0c` field displacements. That confirms the integer getter's `+4` in the shared offset is a source-expression/codegen distinction, not a different stack layout.

The last committed production source remains the natural C++ parameter-offset form at `372aa99`; all temporary variants remain under `.analysis/ecl-argument-input/`. The focused linked-owner audit is still incomplete (166-byte candidate owner versus the 175-byte target extent). Continue only on `get_int_arg_given_value`; do not move to another function until this one is exact.

## Original decompiler expression and exact 175-byte window (2026-12-04)

A fresh native Ghidra `function_context` for target `0x00473e40` confirms the complete owner is `[0x00473e40, 0x00473eee]` (175 bytes), with the sole caller at `0x00423050`. Its decompiler reconstructs the negative-stack expression as:

```cpp
iVar1 = *(int *)(this + 0x100c) + (int)value * 8 + 4;
fVar2 = *(float *)(iVar1 + 0x0c + this);
if (*(char *)(iVar1 + 0x08 + this) == 'f')
    fVar2 = (float)(int)fVar2;
return fVar2;
```

The decompiler's inferred `float` parameter/return type is not independent ABI evidence; the target's actual code uses the third argument as an integer index/offset and returns the integer conversion in EAX. The useful evidence is the recovered address-expression tree: `stack_offset + value*8 + 4` is a shared value-field offset, then the value and tag are read at `this + offset + 0x0c` and `this + offset + 0x08` respectively.

A full 175-byte target/candidate disassembly comparison confirms the first 0x68 bytes and the tail control flow are identical in the current 166-byte scalar candidate. The only semantic instruction-body delta is the 9-byte negative-stack address formation: target emits `lea ecx,[edx*8]; add ecx,4; add eax,ecx`, then loads at `[eax+esi+0x0c]` and `[eax+esi+0x08]`; candidate emits `lea eax,[eax+edx*8]` and loads at `[eax+esi+0x10]` and `[eax+esi+0x0c]`. The 9-byte difference accounts for the owner-span difference; the remaining candidate window is alignment `int3`, not matching function code.

Further C++ probes in this session tried the decompiler-shaped scalar offset, direct `this`-relative loads, union/enum item and tag views, a volatile union local, a value-field `i32*`, a restricted pair of pointers, and byte-base then typed-item indexing. They either returned to the same folded entry-base addressing or introduced SSE operations/extra volatile traffic. None is an exact candidate. Keep the production source on the last committed natural scalar baseline until a better variant is proven; temporary probes remain in `.analysis/ecl-argument-input/`.

## Live C2 lowering correlation (2026-12-04, continued)

The target caller has now been checked at both the semantic and machine-code levels. Ghidra reports one caller, `0x00423050` (`EnemyData::ecl_enm_create`), and its three calls to `0x00473e40` push the raw 32-bit instruction argument followed by indices 3, 4, and 5. The original call sequence is `push [edi+ebx*4+0x18]`, `push 3`, `call 0x473e40` (then the corresponding `+0x1c`/`+0x20` argument slots). The result is consumed from EAX. The decompiler's inferred float parameter/return types are not supported by this call sequence or by the callee's integer return instructions; keep the integer source ABI as the control.

A fresh runtime trace now stops at the actual `Lower` entry (`c2-function-codegen-function-pipeline-lower-detail.txt`). It recognizes the function context by the candidate decorated symbol record `0x0219A354`, rather than by object order or source-path guesses. The pre-Lower snapshot is `pipeline-current-010-before-lower-4.json`: 82 main tuples, rooted at `0x03D3B174`. The trace also captures the live tuple pointers passed to `LoMOVorLEAHelper`, `LoFixIndirections`, `LoLegalizeTuple`, and `LoLegalTupleDstSrcs`. This corrects the earlier pass probe, which filtered only ECX/EDX and therefore missed nodes passed in EAX/ESI/EDI or through operand chains.

One concrete correlation in the current graph is main tuple `0x03D3C314` (opcode `0x0707`, node 22) and its operand `0x03D4296C` (operand opcode `0x06F3`). The latter is passed to `LoMOVorLEAHelper`. The graph also contains child tuple references with opcode `0x0723`. These are compiler-internal tuple operations above the ordinary `Opcode_name` table's `0x06ED` limit; `LoLowerTuple` dispatches the `0x0707`-through-`0x0731` range through its separate special-opcode table. Do not label these values as x86 instruction opcodes. The exact semantic names of these tuple forms are still being decoded.

The current source experiment uses an `EclStackItem` by-value parameter and callers pass the full union. MSVC still decorates the helper as `?get_int_arg_given_value@EclRunContext@@QAEHHH@Z`, but its focused PDB contribution remains 166 bytes. This is not exact and does not supersede the scalar ABI evidence from the original source baseline. The candidate continues to fold the value-field `+4` into the final memory displacements, while the target keeps `value*8`, `+4`, and `stack_offset` as separate address operations. Keep the helper as the sole active function until its 175-byte owner passes the strict oracle.

## Address-expression ordering experiments (2026-12-04, follow-up)

The original negative-stack path at `0x00473EA9..0x00473ED3` is now transcribed exactly:

- load `stack.stack_offset` from `[this+0x100c]`;
- materialize `value*8` in a second register;
- add the four-byte `EclStackEntry::value` displacement to that register;
- add the resulting entry offset to the stack offset;
- load the value from `[entry+this+0x0c]`, then the tag from `[entry+this+0x08]`;
- copy the value to the incoming stack argument slot, compare the tag, and convert only the float case.

The candidate's recurring form is `mov eax,[esi+0x100c]; lea eax,[eax+edx*8]; mov ecx,[eax+esi+0x10]; mov al,[eax+esi+0x0c]`. It is semantically equivalent but differs from the target's separately materialized `value*8 + 4` offset and corresponding `+0x0c/+0x08` loads. The owner extent remains 166 bytes instead of the required 175-byte contribution, so the strict oracle correctly rejects it.

Additional focused builds tested: the historical `EclStackEntry*`/volatile-value-pointer expression; a `register volatile` entry-offset local; a volatile stack-offset read with a nonvolatile register entry offset; an intermediate entry pointer followed by a field pointer; a volatile entry pointer; two successive `EclStackItem*` increments; a grouped `value*8 + offsetof(value)` expression; and a byte-pointer field-offset expression. The direct pointer variants keep the compact folded address form. Making the intermediate offset itself volatile does preserve the separate multiply-by-eight and `+4`, but spills it through `[ebp+0xc]`, unlike the target's register-only sequence. A volatile stack-offset read alone does not prevent the folded address form and can cause the compiler to schedule the tag load before the value load. These experiments narrow the remaining issue to C2's tuple shape/aliasing and register allocation, not the ECL stack layout or pointer stride.

## C2 tuple-level address evidence (2026-12-04, continued)

The C2 image's internal opcode-name data identifies tuple operand opcodes `0x06f3` as `mr` (memory reference) and `0x06ef` as `mv` (memory value). These are C2 IR tuple kinds, not x86 instruction opcodes. A fresh target-only linker/GDB trace of the byte-address-staged source captured 82 nodes immediately before `Lower`, including the `0x0707` load nodes and their `0x06f3` memory-reference operands.

The decisive candidate memory-value tuple has `0x06ef` / flags `0x00010007`, and its memory-reference chain carries the stack member offset `0x100c` and a value displacement `0x10`. That agrees with the candidate's `mov eax,[esi+0x100c]; lea eax,[eax+edx*8]; mov ecx,[eax+esi+0x10]`: C2 has already represented the `EclStackEntry::value` `+4` as part of the memory operand displacement, before the Lower pass. The tag access uses the adjacent displacement `0x0c`.

The target requires a different pre-Lower shape: retain the `0x100c` stack offset as the base, carry `value*8 + 4` in the index/offset expression, and leave the memory operand displacement at `0x0c` (tag at `0x08`). This localizes the mismatch to C2's address-expression canonicalization / memory-operand formation before Lower, rather than the later register allocator alone. Further source experiments should compare the `mr`/`mv` tuple chain and its displacement fields, not merely the final x86 bytes.

The GDB trace still shows no call to the public `LoLowerTuple` symbol for this function; `LoMOVorLEAHelper` is the observed helper operating on its `0x06f3` operands. Do not assume `LoLowerTuple` is the pass responsible solely from its name. The full function-pipeline trace is saved under `.analysis/ecl-argument-input/c2-function-codegen-function-pipeline-byte-address-staged.txt`, with the pre-Lower graph in `pipeline-current-010-before-lower-5.json`.

## `get_int_arg_given_value` caller and return-value evidence (2026-12-04)

The Ghidra decompiler's inferred `float` prototype for target `0x00473E40` is not a reliable ABI description. The original callee uses integer argument-slot operations (`mov edx,[ebp+0xc]`, `test edx,edx`) and returns through EAX. In the negative-stack path it reads the stack item's raw dword, tests the `'f'` tag, and uses `cvttss2si` only for that case; otherwise it returns the raw integer dword. The positive-local and non-variable paths also return raw dwords. Do not change this helper to an `f32` return based only on Ghidra's propagated type.

The sole direct caller is `EnemyData::ecl_enm_create` at `0x00423050`. It passes the raw dword from the ECL instruction argument array with indices 3, 4, and 5, and consumes EAX into the corresponding parameter slots. A trial changing the formal argument from `i32` to `EclStackItem` and passing the whole union changed the decorated symbol, changed caller code generation, and made the focused owner audit unable to find the expected owner. That trial was reverted. Keep the scalar `i32` parameter and existing caller until a source form reproduces the target owner and caller together.

As a cross-check on the stack layout, target `get_float_arg_given_value` at `0x00473EF0` has been disassembled independently. Its negative-index path and the current candidate agree on the `stack_offset` member, eight-byte entry stride, and the tag/value offsets. This rules out a general `EclStackEntry` layout error in the remaining integer-helper mismatch.

## Follow-up register-allocation and pointer-provenance probes (2026-12-04)

The remaining mismatch is still isolated to the negative-stack address calculation. The target sequence is `mov eax,[esi+0x100c]; lea ecx,[edx*8]; add ecx,4; add eax,ecx`, followed by value/tag loads at `[eax+esi+0x0c]` and `[eax+esi+0x08]`. The ordinary candidate form combines the `+4` into the memory displacements and uses `lea eax,[eax+edx*8]`, then loads at `+0x10` and `+0x0c`.

More focused builds tested source ordering (`entry_offset` before `stack_offset`), a single `register` combined offset, a shared byte-pointer base, an `EclStackEntryPair` view with `entry[1]` access, and volatile pointer/reference variants. Most forms still fold the `+4` into the memory operands. A volatile pointer *object* is the only variant in this batch that made C2 retain an explicit `add ...,4`, but it materialized the absolute `this`-relative pointer, spilled it through `[ebp+0xc]`, and expanded the owner to 177 bytes. It is not the target sequence and was not kept as production source. Pointer-to-volatile and volatile-reference variants returned to the folded 171-byte form. The restored scalar-ABI source currently builds to a 170-byte owner; target contribution is 175 bytes. None of these candidates passes the exactness oracle.

The separate C2 tracing harness continues to identify the target function by its decorated context record, capture its pre-Lower graph, and correlate live tuple addresses with `LoMOVorLEAHelper`. In the byte-address-staged variant the pre-Lower graph had 82 main nodes; `0x06f3` operands are C2 `mr` memory references and `0x06ef` is the `mv` memory-value tuple. The candidate `mv` already carries the combined `+0x10` displacement before Lower. This is evidence that the folding occurs before the later x86 register-allocation/scheduling stages. The helper trace is more useful than relying on the `LoLowerTuple` name alone: the public `LoLowerTuple` breakpoint was not observed for this function, while `LoMOVorLEAHelper` was.

Next experiment should preserve a register-resident *relative offset* without forcing an absolute pointer spill. Avoid changing the scalar ABI, the direct caller, or unrelated functions while pursuing that one address tuple.

## Restored working source after the pointer experiments (2026-12-04)

The active source has been returned to the natural scalar-ABI entry-field form: obtain the `EclStackEntry` array from the embedded stack and read `entries[value].value` plus its preceding tag through a volatile item reference. This builds to a 166-byte owner at `0x0042B000`; it remains five bytes short of the target's 175-byte contribution and the strict oracle reports an incomplete PDB contribution. The 170-byte relative-pointer experiments remain saved under `.analysis/ecl-argument-input/` but are not the active source. The absolute-pointer/volatile-object experiment was also rejected because it spilled the pointer and did not match the target's register-relative memory operands.

The whole-union parameter experiment was reverted along with its temporary caller edits. The active declaration and callsites are again scalar `i32`; no changes remain in `src/Ecl.h` or `src/Enemy.cpp`. This preserves the direct caller while the callee address expression is still under investigation. The next pass should continue from this natural source and the saved C2 traces, not from the temporary integer-to-pointer or volatile-pointer experiments.

The scalar-ABI caller check was repeated against the rebuilt natural-source candidate. Its `EnemyData::ecl_enm_create` owner at `0x00432250` contains the three direct calls to `get_int_arg_given_value` at `0x004323C8`, `0x004323DF`, and `0x004323F6`. Their push sequences match the original caller at `0x004231C8`, `0x004231DF`, and `0x004231F6`: push the raw instruction dword from `[edi+ebx*4+0x18/0x1c/0x20]`, pass indices 3/4/5, and call the helper. This confirms the scalar callsite is preserved by the active source; the unresolved byte mismatch is in the callee alone.

## Correction: codegen-probe address/type controls (2026-12-04)

The first V15-V25 probe disassembly pass had two confounders and its claimed V45/V47 address-order results must not be used as evidence for the target helper:

1. The probe class was `EclArgProbe : EclRunContext`, so the method's static `this` type was the derived class, not `EclRunContext`. Even with the same base layout, that is not a valid type-identical C2 experiment for this member function.
2. The map parser used `ImageBase + segment_offset`, but `.text` begins at RVA `0x1000`. It therefore disassembled code 0x1000 bytes before the function. The authoritative map address is the `Rva+Base` column; use that field directly.

A replacement probe copies `src/Ecl.h`, adds temporary methods directly to `EclRunContext`, and defines those methods as `EclRunContext::vNN`. It uses the same class static type, member offsets, calling convention, compiler profile and LTCG link. Its map addresses are read from `Rva+Base`.

The direct-member probe currently covers `v73` through `v94`. Its address forms, including the variants that compute `index_offset = value*8 + 4`, use `volatile` item/tag reads, keep a `value_ptr` local, or form an `offset` local before dereferencing, still fold the `+4` into the memory displacement. Representative output is consistently `mov eax,[esi+0x100c]; lea eax,[eax+edx*8]; mov ecx,[eax+esi+0x10]; mov al,[eax+esi+0x0c]`. Thus the earlier derived-probe `V47` spill/register allocation was not a real target-shaped breakthrough.

The target's actual sequence remains distinct: `stack_offset` in EAX, `value*8` in ECX, a separate `add ecx,4`, then `add eax,ecx`, followed by loads at `[eax+esi+0x0c]` and `[eax+esi+0x08]`. The source expression or alias/provenance pattern that makes C2 retain that pre-Lower shape is still unresolved. Continue experiments only with direct `EclRunContext` member probes, and parse map addresses from the `Rva+Base` column.

## Additional pointer/register counterexamples (2026-12-05)

The next controlled probe batch isolates the two remaining constraints rather than comparing only function length:

- `volatile i32 index_offset = value * 8; index_offset += 4;` keeps the `+4` as a distinct operation, but C2 spills the offset through `[ebp+0x0c]`. Its instruction sequence then adds the spilled offset to `stack_offset`; it is not the target's register-only sequence.
- Making `stack_offset` itself a volatile local has the opposite failure: C2 spills the base through `[ebp+0x0c]`, combines the scaled index and `+4` into `lea [edx*8+4]`, then adds that to the reloaded base. A volatile read of the field into a nonvolatile local does not preserve the split.
- A volatile pointer object (`EclStackItem * volatile`) does materialize the value-field pointer and emits `lea [base+index*8]` followed by `add 4`, but C2 spills the pointer through an EBP slot. Adding the `register` storage hint does not prevent that spill.
- A nonvolatile or pointer-to-volatile item pointer, item-pointer preincrement, entry-array indexing, references, and independently formed value/tag pointers continue to fold to the candidate's entry-base form with `+0x10/+0x0c` displacements.

The promising counterexample is therefore still incomplete: volatile offset or pointer state can prevent address folding, but it introduces a stack home absent from the target. The target requires `stack_offset` in EAX, `value*8` in ECX, a separate `add ecx,4`, and `add eax,ecx`, with no extra local spill. Do not accept the 178/187-byte candidates or any size-only near match. Production source remains a natural scalar C++ implementation; no inline assembly or padding is acceptable.

A fresh same-body union-parameter control (`EclStackItem` passed by value, with callers passing the complete argument union) is also rejected. It compiles to a 157-byte owner, moves the third-argument load before the variable-mask branch, and still uses the folded `lea ecx,[ecx+eax*8]` / `+0x10/+0x0c` access form. The original scalar signature remains the working ABI control; this union experiment was restored immediately after the focused build.

## Signed-offset, decompiler-shaped, and union-local controls (2026-12-05)

The live C2 snapshots now pinpoint the first decisive simplification for the active scalar candidate. Before `function-interference-2`, the graph still has distinct `_stack_offset` and `_index_offset` stores. Immediately after that pass, those locals disappear and the negative-path loads are expressed through one `_value_ptr` base with relative displacements `0` and `-4`. Later lowering turns those into the familiar `this + stack_offset + value*8 + 0x10` and `+0x0c` memory operands. Thus the target's separate `value*8 + 4` must survive the function-interference rewrite; merely changing how the final pointer is spelled is too late.

A broad same-class C2 control batch tested integer-base arithmetic, signed literal `value*8` in place of `sizeof(EclStackEntry)`, pointer differences from `stack.data` and `this`, explicit decompiler-shaped loads at `offset+0x0c` and `offset+0x08`, and reuse of the incoming `value` parameter. All normalize to the same effective candidate addresses and the same folded `+0x10/+0x0c` pair. In particular, replacing `sizeof(EclStackEntry)` with signed literal `8` does not change the C2 result.

The stack-window overlay control (`v179`) emitted displacement operands `+0x0c/+0x08`, but its index register omitted `+4`; the resulting effective addresses are four bytes too low. It is not semantically equivalent and must not be promoted. Adding the `+4` back to that overlay restores the ordinary folded `+0x10/+0x0c` form.

A local `EclStackItem` union changes register allocation (the combined offset moves to ECX and the loaded item to EAX), but it still folds the address constant and changes the tag/item register roles from the target. Reusing the incoming scalar `value` parameter instead of separate `item`/`result` locals returns to the compact folded form. Neither is exact.

The current production source and ABI remain unchanged. The remaining compiler question is now narrower: how to prevent `function-interference-2` from replacing the two integer offset locals with one pointer base, while keeping the index offset register-resident. Volatile offset objects achieve separation only by introducing an unwanted stack home; nonvolatile integer/pointer forms are canonicalized. No candidate from this batch is accepted.
