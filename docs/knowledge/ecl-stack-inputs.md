# ECL stack-value address inputs

`EclRunContext::get_int_arg_given_value` (`0x473e40`) has a complete
175-byte original owner. An entry-rooted walk reaches all 62 instructions
and four returns; the next entry is `0x473ef0`.

The current natural C++ candidate owns 166 bytes. Its instruction lookup,
variable-mask test, local-address branch, stack-index range check, global
fallback, integer return, and caller are stable. The focused linked-PE audit
at `.analysis/ecl-argument-input/checkpoint.json` reports the 518-byte
`EnemyData::ecl_enm_create` caller exact and the selected helper incomplete
because its complete PDB contribution is 166 rather than 175 bytes.

## Remaining compiler difference

The original stack branch forms one relative value address in this order:

```text
mov eax, [this + 0x100c]       ; stack_offset
lea ecx, [value * 8]
add ecx, 4                     ; value field within the 8-byte entry
add eax, ecx
mov ecx, [eax + this + 0x0c]   ; raw value
mov al, [eax + this + 0x08]   ; tag, four bytes before value
```

The current candidate instead folds the offset into the memory operands:

```text
mov eax, [this + 0x100c]
lea eax, [eax + value * 8]
mov ecx, [eax + this + 0x10]
mov al, [eax + this + 0x0c]
```

Both address the same 8-byte tagged stack entry, but they are not the same
machine code. The remaining work is specifically to recover the original
compiler's separate `index * 8`, `+ 4`, and `stack_offset` operations while
keeping the natural C++ value/tag accesses and the original integer ABI.

## Controls already explored

- A shared integer result recovers the original ECX/AL conversion and return
  shape, but the compiler still folds the address.
- Explicit integer offsets, an inline offset helper, a pointer to the value
  member, a byte-pointer view, and both pointer-addition orders still fold
  the `+4` into memory displacements.
- A by-value `EclStackItem` parameter keeps the caller exact but produces a
  158-byte helper and different register allocation; it is not the current
  candidate ABI.
- A `float` parameter changes the caller to 542 bytes and is rejected.
- A `float` local gives a 165-byte helper but emits SSE loads and a different
  conversion sequence.

All of these are compiler experiments, not exactness claims. The current
source retains the natural integer parameter and a tagged-entry view. The
initial uncommitted union-signature experiment is preserved as
`.analysis/ecl-argument-input/initial-dirty.patch`; it was not silently lost
or committed as a result.

Do not move to the next function until this 175-byte owner is exact. Continue
with focused incremental builds and compare only this owner plus its direct
caller; do not run a full cold replay for these source controls.
