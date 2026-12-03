# Line laser tick inputs

`LaserLineInf::on_tick` (`0x432f40`) matches 1,435 of the target's 1,473 bytes,
including all 36 linked fields. The first 1,473-byte checkpoint matched
1,429 bytes; before that, the 1,475-byte candidate failed the extent check.

`.analysis/line-tick-scope-baseline.json` and `line-tick-retained.json` compare
all 81 Laser.cpp owners. The final scope preserves all 68 preceding passes,
with eleven incomplete owners and two mismatches. The existing 84-byte
`LaserLineInf::get_point` still passes. Builds are incremental.

## Retained inputs

The two VM size helpers each read the sprite dimensions, calculate the scale,
mark `ANM_VM_SCALE_CHANGED`, and store their axis. They recover the target's
separate sprite-index reads and keep the VM in EDI and manager in ESI. The
previous direct field expressions marked the flags before division and
shared the sprite lookup between axes. Merely introducing local scale values
and one VM pointer gives 1,472 bytes, destructively rebases EBX onto the VM,
and moves the laser receiver to EDI; that control is restored.

The offscreen check uses the existing qualified `LaserLineInf::get_point`
call. It inlines, leaving the same polar helper call, and recovers the
target's zero in XMM5 and the bounding-check layout. It does not independently
recover the X coordinate's register roles. Without the size and offset
helpers it already gives 1,473 bytes, but only 777 agree.

`line_step_offset` constructs the complete scaled tip vector before the
in-place position addition. Together with the two preceding changes it
recovers the complete extent and branch offsets. All bytes after the last
difference at `+0x342` agree after encoding the verified fields, including
the VM scaling and timer tail. This is a locating observation within the
complete mismatch, not independent exact credit for that suffix.

## Remaining native differences

| Site | Target and candidate |
| --- | --- |
| `+0x43..+0x49` | The acceleration virtual-call address is in EAX in the target and EDX in the candidate. |
| `+0x1f1..+0x22c` | Both allocate X/Y/Z to XMM2/1/3. The target loads and multiplies Y before X and finishes the Z multiply before loading the old Y position and adding X. The candidate does X before Y and adds X before the Z multiply. |
| `+0x2a8..+0x32d` | The origin and tip X coordinate lifetimes exchange XMM3/XMM4. Both X adds now have the target operand directions. |

The literal-load differences matter even when a locating dump prints the
same instruction after replacing large addresses. The strict report compares
their bound identities. `.analysis/line-tick-remaining.txt` lists the 44
pre-width-snapshot differences, independently reproduced from that image
using only the report's verified fields.

Further ordinary controls are restored: capturing tip components before
multiplication retains 1,429/1,473; a returned XY endpoint gives 1,413/1,473;
a shared offscreen predicate gives 656/1,473. An acceleration wrapper changes
the call into a memory-indirect form and gives 1,466 bytes. A by-value offset
adds a GS cookie and gives 1,521 bytes; combining the offset and position
writeback in one helper gives 1,477. Sources, builds and focused reports use
`.analysis/line-tick-*`.

Follow these three native lifetime groups before trying more equivalent
vector expressions. The full control-flow layout and the VM tail are now
available as constraints for that work.

### Snapshot the offscreen width

A single width snapshot shared by both endpoint tests puts the tip Y add
in the target's coordinate-first order. Bytes `+0x332` and `+0x336` now
match. The tip X add also changes operand order: `+0x31d` no longer matches
and `+0x321` still differs. The strict result improves to 1,430/1,473 with
all other code bytes, relocations and the other 82 scoped owners unchanged.
The complete report and four-byte delta are
`.analysis/line-tick-focus-a/width-retained.json` and
`width-retained-delta.json`. Axis snapshots and reordered position updates
did not recover the X inputs; keep the two endpoints' operand directions
separate in follow-up work.

### Recover the movement vector registers

When constructing the scaled displacement, assigning components in X/Z/Y
order puts the three values in the target's XMM2/1/3. The same result comes
from Z/X/Y; the other assignment orders do not repair all three registers.
The order of the emitted work still differs. Snapshotting the old Y position
or switching to compound vector assignment perturbs the complete owner and
is not retained. The next step is to compare the dependencies for the Y load
and X add before scheduling, with the register inputs now fixed.

`.analysis/line-tick-focus-a/scale-regs-retained.json` matches 1,431 of 1,473
bytes. `scale-regs-retained-delta.json` accounts for the ten changed motion
bytes: three corrections, two displaced matches, and five still differing.
Relocations and the other 82 scoped owner results are unchanged.

The read-only `.analysis/line-step-sched/` link reproduces all 83 bodies,
raw text and PE relocations. Its complete movement graph has a `0x20` edge
from the X position store (`+0x54`, node 11) to the old Y position load
(`+0x58`, node 12). The target loads old Y before the X add and store, so
reversing ready-list priorities cannot recover that part of the schedule.
The tip X and Y loads have no direct edge between them. Follow the X
store/Y load relation before scheduler entry. Explicitly computing a new
position vector or carrying the X sum in the displacement does not retain
the target's folded X addition; those controls are restored.
`.analysis/line-step-sched/final-restored.json` checks that earlier 159-owner
scope.

The calibrated `.analysis/line-step-phase/` walks on the current build show
that the inline `D3DXVec3Add` already writes X before reading Y at PreLower
entry (rows 327 and 329). Lower preserves the order at rows 289 and 290.
Neither register allocation nor the scheduler creates this ordering.

Adding into the scaled displacement and then committing the three scalar
components separates the Y read from the X store. The X/Z/Y control emits
all three products before reading the old Y, and still folds the X add.
It allocates the factor to XMM1 rather than XMM0 and delays both X and Y
stores until after the Z add. Staging only XY gives the target's factor and
product registers and the initial Y/X/Z load order, but folds the old Y
load into an early add and shrinks the owner to 1,465 bytes. Neither form
is retained. Preserve the scalar store order and the old Y operand's
register lifetime together; the displacement assignment order alone does
not resolve both.

### Keep the tip's right edge in its X component

Subtracting the width in place for the tip's right-edge comparison gives
192 and 448 the target's XMM7 and XMM6 roles, respectively. The two literal
loads now bind in target order, and the subsequent Y comparisons use the
correct constants. The old origin and tip X values still exchange XMM3
and XMM4. Mutating the tip's Y component too undoes the constant repair.
`.analysis/line-tick-focus-a/tip-x-retained.json` and its `-delta.json`
record the gain from 1,431 to 1,434 matching bytes, with eight raw changes
confined to the bounds block and the other 82 owners unchanged.

Keeping a scalar copy of the tip center X for the left edge, while still
computing the right edge in the vector, restores the target's width-first
add. The owner reaches 1,435/1,473 and `tip-center-retained-delta.json`
records two changed instruction bytes with all linked fields and relocation
sites unchanged. Mutating the scalar instead of the vector loses the earlier
literal allocation.

The calibrated `.analysis/line-bound-ncol/` observer of the right-edge
checkpoint puts the tip X (`_tip$2`) in XMM3 at priority 1,012 before it
assigns the origin X (ordinal 1143) to XMM4 at priority 768. The tip Y and
origin Y are distinct lifetimes; the origin Y is free to reuse XMM4 later.
Recover the X live ranges before the allocator rather than treating the
current assignments as a priority tie. The subsequent scalar-center change
keeps these physical X registers.

### Acceleration call register

The calibrated `.analysis/line-accel-ncol/` link reproduces 83 ordinary
owners and their raw text and relocations. Before NColor, the acceleration
vtable load produces ordinal 1088 and its slot at `+0x3c` produces ordinal
1089. The allocator gives the former ECX at priority 610 and the latter
EDX at 609. For the slot's interval 44–46, EAX passes the initial register
mask but is saved as a fallback after a later overlap check against
37–47. ECX only covers 44–45; EDX is accepted. Follow the wider EAX
reservation rather than trying to exchange equally ranked loads.

A base-receiver helper folds the slot into `call [edx+0x3c]`; the member
pointer instead inserts a dispatch thunk. Joining the speedup result with
zero at the source branch selects `call [eax+0x3c]`, not the target's
separate slot load and `call eax`. These controls and the motion controls
are restored. `.analysis/line-tick-focus-a/register-controls-restored.json`
reproduces the attested source inputs, raw text, relocations and all 83
scoped results.
