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

## Next exacting step

Continue from the C2 compiler context rather than trying more algebraic rewrites blindly. Identify the target function's C2 work-item/source-file association, then compare its lowering/register-allocation context with the current candidate. The key question is why the original keeps `value*8+4` in a separate register while the candidate's LTCG pass folds it into the base.

## TH16 follow-up (2026-12-04)

The current tracked `EclRunContext::get_int_arg_given_value` source has been restored to non-volatile C++ value access; volatile-pointee loads were an unsuccessful codegen experiment and are not part of the current implementation. The remaining 9-byte difference against the original TH16 function is isolated to address formation: the original keeps `index * sizeof(EclStackEntry) + offsetof(EclStackEntry, value)` separate before adding the stack offset, while the candidate folds the base and scaled index into one LEA. The next step is to inspect the TH16 C2 workitem/IR and allocator pass directly, following the concrete breakpoint-and-state-dump approach used in TH075 and TH09. Do not treat a nested `EclRunContext.cpp` debug string as proof that the active C2 workitem belongs to that translation unit; use the workitem's current source-file field.
