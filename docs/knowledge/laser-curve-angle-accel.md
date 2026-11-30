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

Follow C2's memory-dependency and scheduling decisions for the three
instructions at `+0x81..+0x90`. Naming field references and moving the state
updates have now been checked independently of the complete owner extent.
