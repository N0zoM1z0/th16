# Curve laser angular acceleration

`LaserCurveInf::step_ex_angle_accel` (`0x439460`) updates the curve's heading
and length from EX-state slot 2, then rebuilds its tip and advances the timer.
The 2026-11-30 baseline occupies 327 bytes against the independently bounded
323-byte target. It retains a volatile radial-growth read. At that update it
emits a separate game-speed load and a register multiply where the target multiplies by game speed in
memory.

The natural direct update removes that volatile read and the intermediate
radial-growth value:

```cpp
angle = a;
length += st->floats[0] * g_game_speed;
```

This generates the complete 323-byte owner and passes all ten linked fields.
It matches 309 bytes. Only offsets `+0x83..+0x90` differ: the target reads
radial growth, forms the tip receiver and stores angle; the candidate stores
angle, forms the receiver and reads radial growth. Every other byte agrees.

Keeping a plain scalar radial-growth local instead produces 319 bytes.
Computing a real next-length local before committing angle produces 315 bytes.
Neither closes the owner. A reference to radial growth, a reference to the EX
state, direct EX-state member accesses, and the shared `wrap_angle` helper all
retain the direct update's 309/323 result. The remaining difference is stable
across these value-access forms. Updating length before angle produces
319 bytes; loading a scalar radial-growth value before the wrapping loops also
fails the complete extent. Both are restored.

Private source replacements, logs and strict reports are under
`.analysis/laser-curve-motion/`. The baseline and `final.json` compare all
81 annotated owners in `src/Laser.cpp`. The final report has 65 local passes,
13 incomplete owners and three mismatches. All 65 preceding passes survive;
comparison results and extents change only for this curve method, from
incomplete at 327 bytes to a complete mismatch at 323 bytes. Factory
acceptance remains separate from these local comparisons.

The unresolved input is the radial read's offset precision before scheduling.
The observations below isolate that decision.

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

A declaration-level view in `Laser.h` names the first three state slots and
uses scalar length/angle fields for slot 2. The 361-owner header-consumer
comparison leaves the curve at 309/323 and expands the previously passing
138-byte `LaserDataInf` constructor to 159 bytes. The other 360 results are
unchanged. The header and constructor are restored; snapshots and reports
use `named-members`.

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
another class is not supported by those dispatch entries. Follow the radial
operand's definition, folding and offset-PAS creation before `Schedule`.
