# Collision rejection and endpoint inputs

The retained `segments_cross` rejects the second orientation product with an
explicit `if (c3 * c4 > 0) return 0`, then returns one. This recovers the
target's direct COMISS/JA sequence at `collision_segment_intersection +0x1e7`
instead of materializing a Boolean and testing it again. The old negated
expression returned through an integer conversion; changing only the helper's
return type to `bool` narrows the extra test but does not remove it.

The segment owner (`0x403ec0`) shrinks from 870 to 863 bytes against 860.
The rectangle-pair caller (`0x4049c0`) changes from 2,155 to 2,148 bytes
against 2,168; its allocation differences remain. Neither owner passes.
The first segment's delta spills into an argument slot where the target keeps it in a
register; its intercept instead stays in a register where the target spills
it. Ordinary pointer-output and forced-inline reference-output equation
helpers do not recover these lifetimes and are restored.

`line_endpoints` owns the trigonometric calculation and its four scalar
outputs. This boundary recovers X-before-Y input reads and the complete
947-byte extent of `collision_line_rect` (`0x404600`), replacing the 940-byte
candidate. The strict comparison matches 704/947 bytes. The first difference
is at `+0x14a`: the target loads the position pointer into ESI before the
trigonometric calls, while the candidate loads it into EAX afterwards.
Start X/Y stack homes and the distance terms also remain different. The
earlier source TODO about the corner rotation loop was stale; the current
prefix agrees up to that first difference.

A read-only position reference and reuse of the scalar rotation helper both
leave the 940-byte endpoint calculation. Ordering the new endpoint helper's
outputs as start/end rather than end/start leaves its 947-byte result and
remaining differences unchanged. Keep the calculation boundary; these
declaration and view controls do not resolve the input homes.

`.analysis/collision-retained.json` compares 152 complete owners: Collision,
the known Player, PlayerShot and Laser consumers, PosVel's shared trigonometric
providers, and four restored Bomb/Effect controls. All 122 preceding local
passes survive; no new complete owner passes. This is local strict evidence,
not Factory acceptance. The iteration reports and source snapshots use
`.analysis/collision-*` prefixes. The retained segment, line and rectangle
locating dumps use `collision-retained-*.diff`.

Two unrelated controls were restored before the retained build. Passing the
Reimu orb frame into a motion helper leaves both complete bomb baselines
unchanged, and a const effect-table input leaves its callback-copy registers
unchanged. Their reports are `bomb-orb-frame-input.json` and
`effect-const-input.json`. For the bomb owners, 959/1,148 and 937/1,145 are
matching-byte counts, not candidate/target extents.
