# TH16 ECL resource loader

## `SptResourceInf::load_ecl_data` — 0x00474530

The retail owner is 523 bytes. The natural baseline (`old` is known non-null in
the `else` arm, so the compiler removes the redundant `if (old != NULL)`)
produced a 522-byte candidate and failed the independent owner-boundary check.

The retained source snapshots the old table pointer in a volatile pointer
local immediately before its post-copy release check:

```cpp
// Keep the retail loader's post-copy null guard observable.
EclSubroutinePtrs * volatile old_to_free = old;
if (old_to_free != NULL)
{
    free(old_to_free);
}
```

The focused audit now reports a 523-byte candidate, so the independent owner
boundary is recovered. It still reports `mismatch`, not `exact`: the target
keeps `this` in EDI and the name cursor in EBX, while the candidate uses EBX
for `this` and EDI for the name cursor; the target tests the saved old pointer
in ESI, while the candidate tests the volatile stack snapshot. Do not claim a
strict local pass. The next task is to recover those register/lifetime choices
without padding or assembly.
