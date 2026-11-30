# Laser cancellation layout

`LaserInfiniteInf::cancel` (`0x436c70`) now passes the local strict comparison
across its complete 633-byte owner and 14 independently bound linked fields.
The first sampling point uses ordinary vector assignment,
`pos = step + position`. Each of the three effect branches binds its actual
`AnmLoaded *anm` receiver before calling `create_vm`. These receivers are used
values; no unused locals or compiler changes are needed.

The final incremental replay covers all 81 annotated `Laser.cpp` owners:
67 local passes, 13 incomplete and one mismatch. All 66 preceding passes
survive, including curve angular acceleration; cancellation is the only changed
result. Source controls, logs and reports remain in
`.analysis/laser-cancel-motion/`; `effect-receivers.json` is the retained
source result and `baseline.json` records its predecessor. Factory acceptance
remains `not-submitted`.

## First-point controls

The preceding complete candidate matched 516/633 bytes. The target copies
step X to `xmm2`, doubles `xmm4`, then adds position X directly from memory.
The candidate loaded position X into `xmm2` and added step X from `xmm4`.
Initial stores and persistent Z register choices also differed.

Three natural source controls were compared on 2026-11-30:

| First-point source | Complete size | Result |
| --- | ---: | --- |
| Existing scalar constructor assignment | 633 | 516 matching bytes |
| `pos = step + position` | 633 | 521 matching bytes |
| `pos = step; pos += position` | 624 | Incomplete |
| `Float3 pos = step + position` after the polar call | 609 | Incomplete |

The assignment control recovers the target's persistent Z register choices,
but retains the reversed X operand folding and the initial schedule difference.
Copy/add and direct construction reduce the frame from `0x38` to `0x2c` and
change first-point stores and loop allocation. Construction also allows the
initial length threshold to fold to 16. Replacing assignment with construction
therefore changes more than the mathematical value.

A later origin-vector snapshot after the polar call produces 634 bytes;
using position as the vector-add receiver preserves 633 bytes but only matches
521. Those controls are restored. The three used effect receivers, combined
with ordinary `step + position`, recover the complete target schedule and
register allocation.

## The exchange precedes scheduling

The read-only `trace-phases.py` link reproduces all 81 ordinary baseline owner
bodies (`phases-control.json`). The first X addition has step scalar ordinal
12 on the left at interference construction. At `PreLower` entry, the same
addition already has the position memory read on the left; `Lower` retains
that order. The last scheduler is therefore not the source of this reversal.

`trace-canonical.py` also reproduces all 81 ordinary bodies and exits normally
(`canonical-control.json`). Its first three `FactCanonSort` returns retain the
scalar-first chain with scalar key `0x10180`. Later returns see the position
read with weight `0x102011d` before that scalar. The native tree is rebuilt
between those observations; swapping only an early source chain would not
preserve the desired input through later optimization. This is consistent with
the independently traced `OptTree`/`OptLeftWeightTree` behavior in
[line EX processing](line-run-ex-compiler-trace.md#opttree-and-optleftweighttree-restore-the-input-order).
The successful source's internal weights have not been traced; its ordinary
complete comparison establishes the retained result.

## Rectangle manager frame

`LaserManager::cancel_in_rectangle` (`0x431950`) is a separate 142-byte
mismatch. Its target reserves eight frame bytes with `sub esp, 8`; the
candidate reserves four with `push ecx`. A two-byte loop-alignment NOP fills
the candidate's shorter prologue. The remaining instruction sequence agrees
after address normalization. This resembles the unused-frame-slot question in
[laser allocation](laser-allocate-new-laser-compiler-context.md); adding a
dummy local would not establish its source origin.
