# Laser cancellation layout

`LaserInfiniteInf::cancel` (`0x436c70`) now passes the local strict comparison
across its complete 633-byte owner and 14 independently bound linked fields.
The first sampling point uses ordinary vector assignment,
`pos = step + position`. Each of the three effect branches binds its actual
`AnmLoaded *anm` receiver before calling `create_vm`. These receivers are used
values; no unused locals or compiler changes are needed.

Its first passing incremental replay covers all 81 annotated `Laser.cpp` owners:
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

## Straight laser: complete local pass

`LaserLineInf::cancel` (`0x434cd0`) now passes the local strict comparison
across all 657 bytes and 21 independently bound linked fields. It doubles the
whole step with `step += step` and names each branch's actual script input
before creating its effect. The final `all-script-final.json` replay under
`.analysis/laser-line-cancel/` covers all 81 annotated Laser owners: 68 local
passes, 12 incomplete and one mismatch. All 67 preceding passes survive,
including infinite cancellation and curve angular acceleration.

Whole-vector doubling first recovered the target's `0x4c` frame and direct Y
reload, giving a complete 657-byte mismatch at 544/657 (`ddf2269`). Its only
remaining differences lay at `+0x5b..+0xce`: position X loaded before step X,
shifting the first-point prefix until loop alignment. After bound-field replay,
the entire sampling loop and tail from `+0xd0` already agreed.

Naming the script inputs in the other two effect branches then recovered that
prefix too. Each local supplies `inner.bullet_color * 2 + offset` to its
branch's call, with offsets `0xd1`, `0x101` and `0x119`. This ordinary source
change preserves the recovered Y lifetime and restores the target's step-X
copy followed by the position-X memory addition. `all-script-inputs` preserves
the first passing source, owned bytes and report; `all-script-final` binds the
retained source after removing the obsolete TODO.

The preceding scalar-doubling source had a 668-byte extent. Real effect
receivers and the named inline script input restored its first-point X order,
but it cached all three coordinates across item generation and used a `0x50`
frame. Whole-vector doubling changes that lifetime: Y now reloads from the
position object, while X and Z retain their cached homes. `step *= 2.0f` also
recovers the frame and Y lifetime, but emits two memory multiplies instead of
the target's self-adds and occupies 662 bytes. Explicit self-adds of all three
components still produce 668 bytes. The whole-vector interface matters here,
not just the arithmetic value or an omitted zero component.

`whole-vector-final.json` preserves that intermediate extent checkpoint;
`double-vector-add` retains its first owned bytes and disassembly.
`double-vector-in-place` and `double-all-components` retain the other doubling
controls.

Exchanging the first vector-add receiver or using direct effect receivers is
neutral at 544/657. Constructing the first point from explicit components, or
inlining the first branch's script expression, produces 678 bytes. Those
controls are restored; they use `point-position-receiver`,
`direct-effect-receivers`, `point-component-inputs` and `inline-script-input`.

The following earlier lifetime controls use the preceding 668-byte source.

Moving the effect vector declaration outside the loop and assigning it at the
loop head is neutral at 668 bytes. Initializing it before the loop and copying
position to it unconditionally at the tail gives 663 bytes, but moves the copy
before the continuation check and changes the loop backedge. That shorter
control is rejected; the target copies the point only when another iteration
will execute.

The retained source keeps the effect vector's original loop-local lifetime.
Earlier reports and snapshots use `effect-inputs`, `persistent-effect` and
`effect-copy-tail` independently.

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

Indexed component traversal and a persistent Y reference each produce a
704-byte candidate. The Y-reference disassembly adds a security cookie and
uses a `0x58` frame. Passing the point by value into an inlined sampling loop
has the same cookie/frame problem; a value-parameter effect creator produces
678 bytes. These controls are restored. Nearby original cancellation owners
at `0x434730`, `0x435880` and `0x433860` do contain security cookies, so a
blanket per-file cookie disable would not explain the target.

A guarded `do/while` form reproduces all 81 ordinary 668-byte-baseline owner
bodies (`guarded-do-control.json`); changing that loop-entry spelling does not
recover Y's lifetime. An explicit Y/X/Z update produces 678 bytes, still with
three cached coordinates. Sources and reports use `indexed-step`,
`vertical-reference`, `value-effect`, `value-samples`, `guarded-do` and
`update-y-first`.

## Rectangle manager frame

`LaserManager::cancel_in_rectangle` (`0x431950`) is a separate 142-byte
mismatch. Its target reserves eight frame bytes with `sub esp, 8`; the
candidate reserves four with `push ecx`. A two-byte loop-alignment NOP fills
the candidate's shorter prologue. The remaining instruction sequence agrees
after address normalization. This resembles the unused-frame-slot question in
[laser allocation](laser-allocate-new-laser-compiler-context.md); adding a
dummy local would not establish its source origin.

## Circular cancellation controls

The 2026-11-30 circular controls do not transfer the straight cancellation
closure. `LaserInfiniteInf::cancel_as_bomb_circle` (`0x436670`) starts at
1,527 candidate bytes against 1,531 original bytes. Whole-vector doubling
with `step += step` shrinks it to 1,507 bytes and its frame from `0x4b4` to
`0x4ac`; it does not recover the original step/position homes. The scalar
doubling remains in this owner.

Naming each effect branch's actual ANM receiver and script input leaves the
infinite circle at 1,527 bytes. Applied to `LaserLineInf::cancel_as_bomb_circle`
(`0x434730`), it changes 1,396 bytes to 1,392 against the original 1,425.
Neither circular owner closes, and both controls are restored. Preserve the
complete source snapshots and reports under `.analysis/laser-circle-inputs/`:
`baseline.json`, `infinite-vector.json` and `circle-effects.json`.
All 68 preceding Laser passes survive each trial and the restored 81-owner
scope in `.analysis/replay-unregister-inputs/retained-callback.json`.
