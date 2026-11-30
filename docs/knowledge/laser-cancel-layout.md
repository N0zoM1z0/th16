# Laser cancellation layout

`LaserInfiniteInf::cancel` (`0x436c70`) has a complete 633-byte candidate,
matching 516 bytes in the local strict comparison. Its first sampling point
is `step + position`, followed by doubling the step's X and Y components.
The target copies step X to `xmm2`, doubles `xmm4`, then adds position X
directly from memory. The candidate loads position X into `xmm2` and adds
step X from `xmm4`. Initial store scheduling and the persistent Z registers
also differ.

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

All three controls preserve the 66 preceding local passes across the 81
annotated `Laser.cpp` owners, including the newly matching curve angle step.
None closes this cancellation owner. The committed source is restored;
`.analysis/laser-cancel-motion/` retains sources, build logs, scoped reports and
`restored.json`. Before more syntax trials, locate the first-point temporary
and operand-folding decision in the compiler. The frame and full copy lifetime
must survive along with the arithmetic.

`LaserManager::cancel_in_rectangle` (`0x431950`) is a separate 142-byte
mismatch. Its target reserves eight frame bytes with `sub esp, 8`; the
candidate reserves four with `push ecx`. A two-byte loop-alignment NOP fills
the candidate's shorter prologue. The remaining instruction sequence agrees
after address normalization. This resembles the unused-frame-slot question in
[laser allocation](laser-allocate-new-laser-compiler-context.md); adding a
dummy local would not establish its source origin.
