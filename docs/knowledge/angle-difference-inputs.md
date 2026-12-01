# Shortest-angle difference inputs

`ZunAngle::operator-` (`0x405390`) now passes the local strict comparison of
its complete 142-byte owner and three linked fields. Extracting the actual
shortest-difference calculation into `shortest_angle_difference(f32, f32)`
before applying `wrap_angle` recovers the target's XMM3 pi constant and XMM4
right operand. The helper returns directly from each adjustment branch and
from the unadjusted path. The earlier implementation exchanged those registers
and matched 130 bytes. No compiler flags or shared angle declarations change.

The historical scalar-helper control in `.analysis/angle-difference-input/`
retained a shared `d` local and one final return; it reproduced the mismatch.
That result does not apply to the retained branch-return form. The native
allocation reason for the difference has not yet been traced.

Copying the right operand into a local `ZunAngle` instead materializes an
integer copy through the argument slot and grows the owner to 156 bytes.
That trial is restored. The successful helper takes scalar inputs and returns
the unwrapped difference; the public operator constructs the wrapped result.

The incremental final comparison is `.analysis/gpt61-angle/final.json`.
All seven annotated angle owners pass. A direct-call scan of the original
inventory and candidate PDB owners identifies `PosVel::step` (`0x403110`)
and `InterpAngle::step` (`0x464080`) as subtraction callers. The latter
preserves its complete 813-byte pass; the former remains 696/700 bytes, with
the circle branch's X addition operands exchanged. Its remaining difference
should be investigated through the offset and velocity inputs.

The same 52-owner comparison covers the restored ANM snapshot unit: moving
`load_from`'s `read` declaration after advancing the source pointer does not
change its three argument-slot differences (647/650 bytes). That independent
trial is also restored. Trial sources, build logs and focused reports remain
under `.analysis/gpt61-angle/`. These are local results; shared Factory
acceptance remains unsubmitted.
