# World-position parent inputs

> Status update (2026-12-02): `AnmVm::world_pos` (`0x40e490`) now passes local
> strict comparison (`e47c261`) using `volatile` casts in `anm_add_vec3_in_place`.
> The compiler-context notes below remain relevant if replacing those casts with
> a natural non-volatile C++ form.

`AnmVm::world_pos` (`0x40e490`) remains 289/297 bytes in the local strict
comparison. Both external call fields resolve. The only body difference is the
parent Y addition: the original loads output Y and adds parent Y from the
stack, while the candidate loads parent Y first. X and Z already use the
original operand roles. Keep the current pointer-output wrapper and recursive
call; the target has no stack cookie.

## Address identity before lowering

A read-only v141 C2 link reproduces all four complete AnmManager source
owners, with PDB extents, object/module ownership and every linked field
checked. Six entry/return walks cover `PreLower`, `Lower` and `PreEncode`;
all terminate without reaching their bound. The observer also captures 157
arithmetic sort-key inputs, including thirty parent-add records.

At `PreLower` entry, all three parent additions still read the output first.
By its return, Y has reversed. The output Y address now uses an unnamed
temporary instead of the earlier address definition. The late measured
keys explain why Y differs from its neighbors:

| Addition | Output input key | Parent field key | Order at `Lower` entry |
| --- | --- | --- | --- |
| X | `0x14008` | `0x102c0` | Output, parent |
| Y | `0x10008` | `0x10360` | Parent, output |
| Z | `0x1c008` | `0x10380` | Output, parent |

The parent fields belong to the actual twelve-byte `_parent_pos` object.
`Lower` introduces a load of its Y field before the ADD, and pre-encoding
retains that choice. Follow the output address producer and parent-object
lifetime together; changing the final scheduler is too late.

## Source controls

| Control | Complete owner | Finding |
| --- | --- | --- |
| Add through the recursive call's returned pointer | 315 bytes | Adds a GS cookie and reads parent components through EAX; Y remains reversed |
| Use `D3DXVec3Add(out, out, &parent_pos)` | 289/297 matched | All four complete bodies equal the baseline after field binding |
| Bind the actual output Y reference and write components | 323 bytes | Recovers output-first Y, but adds GS protection and changes initial sum allocation |
| Put those field operations in an inline helper taking the parent by reference | 319 bytes | Recovers output-first Y, but retains GS protection |
| Pass that helper's parent by value | 319 bytes | All four complete bodies equal the reference-helper control |

All controls are restored, and all three previous source-owner passes survive.
The observed GS controls load `__security_cookie` and call
`__security_check_cookie`; these are not padding differences. The paired
follow-up below locates the missing cookie elimination. A retained source
change must recover the Y address identity while preserving
the original frame and complete 297-byte owner.

Evidence is under `.analysis/world-position-input/`. `canonical-control.json`
binds the observed image to the baseline. `parent-canonical.jsonl`,
`parent-add-keys.json` and `phases.txt` retain the compiler records.
`sdk-control.json` and `helper-value-control.json` prove the two neutral
controls. Each trial has a source snapshot, image, map, PDB and strict report;
`final-restored.json` verifies the restored source.

## Cookie elimination in an inline copy (2026-12-01)

Paired read-only links now reproduce all four complete source owners in both
the normal build and a failed 319-byte control. That control binds output Y
as a const reference, writes Y through the original result field, and passes
the parent by const reference to an inline helper. Y reverts to parent-first,
and the GS cookie remains; separating the reference read from the write does
not recover the owner.

The cookie difference occurs in `GSOpt`, before stack packing. The first
mode-0 analysis of `anm_vm_world_pos` retains a cookie record in both sources.
The mode-1 pass used by `GetInlinee` behaves differently:

| Source | Cookie record at `FUNC+0x5c` | Flags at `FUNC+0xb8` |
| --- | --- | --- |
| Normal, mode-1 `GSOpt` | Nonzero at entry, zero at return | `0x6802` to `0x6800` |
| Failed read-reference helper | Same nonzero record at entry and return | `0x6802` throughout |

The outer `world_pos` begins its own early analysis without a cookie in both
cases. By `StackPack` entry, the normal owner still has none, while the failed
owner carries the same record as its inline copy. No new cookie allocation
was observed during that stack-packing interval. `MscFuncHasSecurityCookie`
checks this record field, and the linked images independently confirm the
corresponding absence or presence of the cookie operations.

Both mode-1 `GSOptAnalyzeFunc` calls return zero. Their first three recorded
info words are `[0x402, 0x5e80401, 0xc0402]` in the normal source and
`[0x400, 0x5e80401, 0xc0402]` in the failed control. The normal inline analysis
has thirty use checks and ten call checks returning one. The failed control
has two call checks and two enclosing use checks returning zero. Follow those
rejected call uses and their current callee identities to locate the missing
elimination; the analyze return value alone is not the cookie verdict.

Further controls all retain the three previous passes:

| Control | Complete owner | Result |
| --- | --- | --- |
| Field helper returns the updated vector reference | 319 bytes | GS remains |
| Caller returns the address of that returned reference | 319 bytes | GS remains |
| Apply a vector constructed from the parent's X/Y/Z values | 301 bytes | No GS, but initial sums change and parent Y remains first |
| Use SDK indexed Y access between scalar X/Z additions | 323 bytes | GS remains |

All are restored. Evidence is under `.analysis/world-position-gs/`:
`baseline/gs-control.json` and `read-y/gs-control.json` bind each observed link
to its ordinary image. `paired-cookie-summary.json` and
`inline-use-results.json` retain the paired decisions. `security-fields.json`
binds the emitted cookie operations. Each source control has a source, native
snapshot and strict report; `final-restored.json` checks the restored build.

For future observers, read function identity directly from current inferior
memory before filtering an entry. C2 reuses function objects and stack pages;
a cached lookup can silently miss a later owner. Function/front-end symbols
also use a different name layout from operand symbols. The retained valid
records include entry calibration and matched world-position packing events;
the earlier empty and stale-filter captures remain separate diagnostics.

## Missing output-argument summaries (2026-12-01)

A second paired read-only link reproduces all four complete owners for each
source and resolves the two rejected mode-1 call checks. Both reach
`GSOptGetCallArgumentInfo` with a valid callee and summary; the requested
argument is absent. The rejection occurs at C2 RVA `0xa52f9`, with EAX zero
and the zero flag set. These are not missing callee identities or eligibility
flags.

| Callee in the failed inline analysis | Requested argument | Summary entries |
| --- | --- | --- |
| Recursive `AnmVm::world_pos` | 2, output pointer | `[0x5e80401]` |
| `add_parent_world_position` | 1, mutable result reference | `[0x80402]` |

The summary lookup matches each entry's low five bits to the argument index.
The failed helper describes only its const parent, and the recursive method
describes only its VM receiver. The early analyses show that loss propagating
from the helper's output to `anm_vm_world_pos`, then to `world_pos`. In the
normal mode-1 analysis the recursive method has
`[0x402, 0x5e80401, 0xc0400]`, including output argument 2; its call check passes.
All ten normal call checks pass, while exactly two of nine failed-source
checks reject. The early mode-0 recursive call has no summary yet in either
source; keep that expected result separate from the later mode-1 failure.

An inline helper taking the result as a pointer and adding directly to X/Y/Z
reproduces all four baseline bodies, including the reversed Y. Saving its Y
field address in a used local pointer instead produces a 319-byte owner.
Returning that field address through a small accessor also produces 319
bytes. Neither closes the owner. Further work should follow the rejected
output use inside the helper before adding more field aliases.

Evidence is under `.analysis/world-position-calls/`. Each paired
`gs-control.json` binds its observed link to the ordinary image;
`inline-calls.json` records actual callee names, matched argument operands,
summary entries and rejection sites. `baseline/direct-pointer-control.json`
proves the neutral helper. Every control retains source, image, map, PDB and
a strict report. `final-restored/baseline.json` verifies the restored source:
three prior passes and the unchanged 289/297-byte world-position mismatch.
