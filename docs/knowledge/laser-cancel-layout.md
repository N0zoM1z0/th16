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

## Straight laser: first-point order recovered, owner still incomplete

`LaserLineInf::cancel` (`0x434cd0`) retains the same real ANM receiver locals
in its other two branches, and names the script passed to the first branch's
inlined creator. This recovers the target's scalar-first X addition and
reduces the complete candidate from 678 to 668 bytes against the independently
bounded 657-byte target. The owner remains incomplete.

The candidate still reserves `0x50` frame bytes instead of `0x4c`. It caches
all three position components across the item-generation call. The target
caches X and Z, then reloads Y from the actual position object and adds step Y
in the opposite register role. Recovering that Y lifetime should precede more
first-point expression changes.

Moving the effect vector declaration outside the loop and assigning it at the
loop head is neutral at 668 bytes. Initializing it before the loop and copying
position to it unconditionally at the tail gives 663 bytes, but moves the copy
before the continuation check and changes the loop backedge. That shorter
control is rejected; the target copies the point only when another iteration
will execute.

The retained source keeps the effect vector's original loop-local lifetime.
`final.json` under `.analysis/laser-line-cancel/` compares all 81 Laser owners;
all 67 preceding local passes survive. Source snapshots and reports preserve
`effect-inputs`, `persistent-effect` and `effect-copy-tail` independently.

### The extra Y home is created during register allocation

At source checkpoint `4f58b55`, a read-only observation of the pinned v141
compiler captures `NColor` entry/return and the actual `StackPack` invocation.
Its linked image reproduces all 81 ordinary Laser owner bodies
(`slots-control.json` under `.analysis/laser-line-cancel/`). Both IR walks
reach their ends without truncation.

The loop coordinates enter `NColor` as scalar fields of the actual position
object. Allocation creates separate spilled locals for all three:

| Coordinate | Input field ordinal / offset | Spill local | Final EBP offset |
| --- | --- | --- | --- |
| X | 337 / 0 | `_pos$1` (616) | -4 |
| Y | 338 / 4 | `_pos$2` (617) | -8 |
| Z | 339 / 8 | `_pos$3` (618) | -12 |

These ordinals describe this source and compiler context. The real 12-byte
position object occupies EBP-`0x38` through EBP-`0x2d`; its Y home is
EBP-`0x34`. StackPack enumerates 16 elements. Its interference graph prevents
the Y spill from sharing the position object's color, and all three scalar
spills conflict with one another. The extra slot already exists before frame
packing; changing padding or slot order does not recover its source lifetime.

`trace-replacement.py` observes the allocator's memory-replacement checks.
`NColCanReplaceWithMem` considers `_pos$2`, then
`NColMdCanReplaceCandWithMem` rejects a `MOVSS` (pseudo-opcode `0x125`) whose
source is the original Y field 338. Both queries return zero. The same pattern
also occurs for X and Z. This is an earlier load-to-cache boundary, not a
rejection at the final Y addition. Its normal-exit image also reproduces all
81 ordinary owner bodies (`replacement-control.json`). Follow the Y field's
scalar replacement and cache lifetime through this boundary before trying
another final instruction ordering change.

Both operand orders of the inline SDK `D3DXVec3Add` remain incomplete at 668
bytes. Explicit component increments, scalar construction of the effect copy,
and a component update with step Y written first each produce 678 bytes.
Value-return vector addition and direct scalar construction of the next point
each produce 626 bytes. All seven controls preserve the 67 preceding local
passes, but none closes this owner. They are restored; `restored-final.json`
rechecks the retained 668-byte source. The private snapshots and reports use
`vector-add-*`, `step-components`, `step-vector-value`, `effect-components`,
`step-y-first` and `step-component-value`.

## Rectangle manager frame

`LaserManager::cancel_in_rectangle` (`0x431950`) is a separate 142-byte
mismatch. Its target reserves eight frame bytes with `sub esp, 8`; the
candidate reserves four with `push ecx`. A two-byte loop-alignment NOP fills
the candidate's shorter prologue. The remaining instruction sequence agrees
after address normalization. This resembles the unused-frame-slot question in
[laser allocation](laser-allocate-new-laser-compiler-context.md); adding a
dummy local would not establish its source origin.
