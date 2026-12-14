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


## 2026-12-14 — reproduce the retained loader and remove the volatile snapshot

The 523-byte result above belongs to the earlier `r32/load-ecl-volatile-guard.json`
experiment, not to the committed pointer snapshot. Both r35 reports and the
fresh incremental build at `7fd8a9b` report 538 bytes. The snapshot expands the
owner 15 bytes beyond the original and is not supported by the original
register-based null check.

Return to an ordinary old-table pointer and compute the combined count before
forming the name cursor, consistent with the retail instruction order at
`0x47457d–0x474589`. The loader is now 522/523 bytes again, with the source
null check still present but optimized away. The 25-owner ECL translation-unit
scope reports 21 local exact, four incomplete, and preserves every previously
passing owner. No new exact credit is claimed.

Evidence: `.analysis/gpt-web-20261214-r41/base.json`,
`loader-ordered.json`, and `loader-ordered-scope.json`.


## 2026-12-14 — separate allocation branches close the owner (r109)

The successful natural source keeps the first-load branch and the merge
branch separate. The first branch allocates its new table directly; the
merge branch first captures the old table, then allocates the replacement.
The compiler combines the allocations while preserving the original
receiver and name-cursor registers, delayed argument cleanup, and the
post-copy null check before `free`. A shared named allocation result is
neutral at 522 bytes; no volatile snapshot is needed.

Commit `7f4048f` recovers all 523 bytes, with all 182 normalized instructions
aligned. The 137-owner incremental report `ecl-retained.json` under
`.analysis/gpt-web-20261214-r109/` preserves the other 136 local outcomes.
The final 172-owner report retains the loader and the r108 interpolation
pass. This supersedes the older extent and mismatch descriptions above;
Factory acceptance remains unsubmitted.
