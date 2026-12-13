# Curve laser angular acceleration

`LaserCurveInf::step_ex_angle_accel` (`0x439460`) updates the curve's heading
and length from EX-state slot 2, then rebuilds its tip and advances the timer.
The ordinary source now passes the local strict comparison across all 323
bytes and ten independently bound linked fields. The radial input is read
through an actual fixed-slot member declaration:

```cpp
angle = a;
length += transform_states.angular_acceleration.length_delta * g_game_speed;
```

`LaserTransformStates` overlays the existing 18-element EX-state array. Its
first three slots name speedup, acceleration and angular acceleration; the
last exposes scalar length and angle deltas at offsets `0x14` and `0x18`.
Size and offset assertions preserve the original layout. The other accesses
in this method retain the ordinary `BulletExState *st = &ex_state[2]` view.
The direct declared-member read recovers the target's load-before-store
schedule; a typed view reached through `st` did not.

The union's active `state_array` wrapper default-initializes its 18 states
through an empty user-provided constructor. Their timers initialize normally,
then the enclosing laser clears its storage as before. Value-initializing the
raw array with `ex_state()` instead zeroes the whole array first, expanding
`LaserDataInf::LaserDataInf` from 138 to 159 bytes. The wrapper restores all
138 target bytes without changing the matching curve body.

The final header-consumer replay covers 361 annotated owners in 14 translation
units: 310 local passes, 42 incomplete and nine mismatches. All 309 preceding
passes survive; this curve is the only changed result. The build is incremental
and uses the ordinary compiler and linker recipe. Private source controls,
compiler observations and strict reports remain in
`.analysis/laser-curve-motion/`; `final-member.json` is the final comparison,
with `header-baseline.json` as its preceding baseline. Factory acceptance
remains `not-submitted`.

## Earlier source controls

The starting source retained a volatile radial-growth read and occupied 327
bytes. Removing that read and its intermediate value gives the complete
323-byte extent but only 309 matching bytes. Offsets `+0x83..+0x90` differ:
the target reads radial growth, forms the tip receiver and stores angle;
the generic array candidate stores angle, forms the receiver and reads growth.
Every other byte and all ten linked fields agree.

A plain scalar radial-growth local gives 319 bytes; computing a next-length
local gives 315. A reference to the radial field or state, direct generic
array accesses and the shared `wrap_angle` helper retain 309/323. Updating
length before angle gives 319 bytes; preloading a scalar before the wrapping
loops also fails the extent. These controls were restored before the direct
fixed-member change.

## The load is blocked by a memory dependency (2026-11-30)

The read-only `trace-schedule.py` link completes normally and reproduces all
81 ordinary Laser owners byte for byte (`direct-schedule-control.json`). It
captures eleven scheduling graphs. Graph 5 contains the residual sequence:

| Operation | Input ordinal | Static priority |
| --- | ---: | ---: |
| Store angle at `this+0x6c` | 1 | `0x5c00` |
| Read radial growth at `this+0x128` | 2 | `0xd800` |
| Multiply growth by game speed | 3 | `0xd000` |
| Form the tip receiver at `this+0x60` | 9 | `0x1c00` |

A `0x20` edge runs from the angle store to both the growth read and its
multiply. The read already has higher priority; ordinal or priority tuning
cannot make it precede the store while that edge remains.

`trace-interference.py` follows the actual memory operands into
`ItfPartialInterf` (C2 RVA `0xaf230`). Both addresses use the same backend
`_this` symbol, ordinal 14, but their PAS identities are 58 and 7. The query
returns 1. This link also reproduces all 81 ordinary owners and exits normally
(`interference-control.json`). Its logs and `interference.jsonl` remain beside
the schedule evidence. Reading the two displacements alone is insufficient to
predict this compiler's dependence decision.

Using the existing MOVE scalar view for the growth read is a diagnostic
only; it produces the identical 309/323 result. Writing the angle through a
`ZunAngle::value` cast also retains that result. Both controls are restored; their field views do not recover the required
precision.

The follow-up `trace-pas-intersection.py` records the actual return address
`0x13f7e3` in `DagChkMemrefDefs`; an EBP-only backtrace skips that frameless
caller. `ItfPasInterf` (RVA `0xafcb0`) receives 58 and 7, then compares the
base PAS 7 with itself. The captured sets share bits 12, 14 and 15 and the
query returns 1. Its read-only link retains all 81 guarded bodies
(`pas-intersection-control.json`). A field cast alone does not recover a
more precise identity for this read.

`trace-nonoverlap-counterfactual.py` changes only the selected
`ItfPartialInterf` return from 1 to 0 in a private compiler process. The
result changes exactly the fourteen residual bytes, leaves all ten linked
fields unchanged and preserves the other 80 Laser owners. Replaying the
ordinary owner's independently bound fields gives agreement across all
323 target bytes (`nonoverlap-counterfactual-comparison.json`). This isolates
the needed dependence change; the modified compiler is not source evidence.

The source controls using `ZunAngle::operator+=`, a constructed angle result,
and a value returned by `operator+` all fail the complete curve extent. The
other eight selected angle/Bullet owners keep their preceding results. A
local typed view of the first three transform states, with named length and
angle deltas, also retains 309/323. Inputs and logs use `heading-variants`
and `named-state-variant` in the same private directory.

An earlier declaration-level view in `Laser.h` named the first three slots,
but still read the radial field through `st`. That control retained 309/323;
its `ex_state()` initializer also expanded the constructor to 159 bytes.
Snapshots and reports use `named-members`. The successful direct member
access and default-initialization wrapper above resolve both differences.

Capturing both inputs in an eight-byte parameter object produces 311 bytes.
Binding the radial field before a scalar snapshot, or scaling that scalar
in place, produces 319 bytes. `bound-input-diff.txt` shows why a source-level
preload is insufficient: its read is folded into the MUL memory operand,
after the angle store. A local `__restrict` state pointer is neutral at
309/323. All controls are restored, and `restored.json` repeats the original
81-owner comparison results.

The original vftable slot 16 is consistent with the current method owner:
Curve's `0x492320` entry points to `0x439460`; Line's `0x492464` and the base
class's `0x4924d0` point to the empty `0x430f20` method. Moving this body to
another class is not supported by those dispatch entries.

## Precision is assigned before address folding

The read-only `trace-pas-phases.py` link reproduces all 81 preceding Laser
owners. It places `StructPrecision` before `PreLower` and `Lower`. The radial
address still uses an addition temporary when precision is assigned; it has
PAS 7. Lowering recovers `[st+0x14]`, and scheduling later sees
`[this+0x128]`, but the PAS remains 7. The more explicit final address arrives
too late to remove the conservative dependency.

`trace-pas-creation.py` observes `ItfStructPrecisionHelper` (C2 RVA `0x213183`)
returning zero for the radial address temporary, with no recovered base symbol
or constant offset. Its read-only image also reproduces all 81 ordinary
owners (`pas-creation-control.json`). These observations motivated exposing
the fixed member directly. The final source comparison establishes the result;
the exact PAS assigned to that successful form has not been traced.

First-element dereference syntax and `ex_state + 2u` pointer syntax are neutral
at 309/323 (`first-element-deref.json`, `state-pointer-add.json`). Repeating
pointer spelling changes is less useful than preserving declared field
identity through the compiler's early precision pass.

## Curve state vector controls (2026-12-02)

`LaserCurveNode::get_state` (`0x437ee0`) remains 1,168 bytes against the
1,164-byte target. The angular-acceleration loop's instruction sequence agrees
apart from its vector homes: the initial position starts at ESP+0x18 and
its polar step at ESP+0x28, rather than ESP+0x28 and ESP+0x34. These offsets
use ESP after the prologue, before call arguments. The general acceleration
branch also differs in the sum's X/Y evaluation and register allocation.
The straight and sentinel-angle acceleration branches already agree.

Three ordinary-source controls are restored:

| Control | Candidate bytes | Finding |
| --- | ---: | --- |
| Construct `sum` with `b + a` instead of `D3DXVec3Add` | 1,168 | Retains the homes and reverses the X input order |
| Copy `a` into `sum`, then apply `sum += b` | 1,184 | Expands the frame from 0x3c to 0x7c and retains vector copies |
| Initialize the polar step before the initial position | 1,152 | Reuses the switch's zero in EAX and changes loop alignment; does not recover the homes |

Every control preserves all 68 preceding passes in the complete 81-owner
Laser scope. Private evidence uses `.analysis/curve-state-` prefixes, with
`baseline.json`, the three source snapshots and their strict reports.
The subsequent `.analysis/text-blur-indexed.json` includes all 81 restored
Laser owners. Follow the real vector objects' stack interference and the
sum's scalar lifetimes before another declaration-order control.

## 2026-12-13 — component evaluation closes the curve-state extent

`fa72caa` replaces the general acceleration branch's SDK vector addition
with Y, X and Z component assignments. The complete `get_state` candidate
now has the independently fixed 1,164-byte extent, with 962 matching bytes
and thirteen reviewed linked fields. It is a mismatch rather than incomplete.
The straight branch's register allocation also changes; the angular branch
still uses different stack homes. This is not a complete exact result.

The 180-owner affected replay in `.analysis/gpt-web-20261213-r10/final.json`
reports 145 exact, 25 incomplete and ten mismatch. Of 157 overlapping earlier
results, only `get_state` changes. The existing `step_back` owner stays exact
at 986 bytes. The selected frontier ratchet now records the actual residuals.
A shared position/step pair gave 1,154 bytes before this change. Combining
the angular branch's position and displacement into a record gave 1,112
bytes with a larger frame; a named translated offset gave 1,163 and separate
component products gave 1,167. Those trials are restored. Follow the angular
branch's stack homes and the general acceleration branch's live sum values
before changing more aggregate expressions.
