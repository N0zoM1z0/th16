# Player tick color mode, box vectors and clocks

`Player::on_tick_body` (`0x00442560`) owns 4,540 target bytes, including
its five-entry state table. `aacf5a3` advances the candidate from 4,520 to
4,536 bytes; `de7aa4c` restores the 4,540-byte extent and the table at
`+0x11a8`. All five case-entry offsets and the dispatch position agree.
The complete linked comparison now reports a byte mismatch, rather than
an extent refusal.

## Recovered code

`a45b923` clears the non-invincible VM's two-bit color mode through its
typed flag view. The mask assignment let C2 carry the modified flags in
ECX into the red and yellow afterimage branches. The bitfield clear emits
the target memory `and` and leaves each branch with its own flag reload.
The first difference in the linked instruction diagnostic moves from
`+0x6c8` to `+0x8ca`, where the scaled hurtbox starts. Changing the later
color-mode setters instead does not recover their instruction order.

`1967488` binds the hurtbox's X halfsize before constructing the scaled
minimum offset. The minimum's X multiply now copies the scale register
and multiplies by the halfsize in memory. The resulting maximum side
matches all **99 raw bytes** at `+0x932..+0x994`, with no linked fields in
that span. This is a local region inside the still-incomplete owner.
Both checkpoints preserve the other 63 scoped owner rows.

## Remaining order differences

The minimum still loads the center's X before the halfsize's Y, and its
Y/Z calculation and packed store order differ. The collect box needs
both the half-size and player-scale multiplies. The unscaled X memory
operand at target `+0xc5c` belongs to the **hurtbox** maximum, not the
focused box. Reversing scalar multiplication in the minimum vector
expressions leaves the decoded body unchanged. Using the SDK scale and
arithmetic functions for both sides of all three scaled boxes expands the
owner to 4,572 bytes. Separate minimum-axis results or an SDK subtract
into a local shrink it to 4,508 without recovering the load schedule.
These controls are restored.

The original clocks hold 0.99 in XMM2 and reload 1.01 into XMM0 at each
upper bound. The first two write the fractional accumulator before
converting it; the shot clock writes it at the join. `aacf5a3` uses a
nested clock helper for the state and stage clocks, with the fraction
updated in each source branch and the integer frame committed at the join.
The linked result now loads 0.99 into XMM2 and reloads 1.01 at all three
upper bounds, into XMM0 for the first two and XMM2 for the third. The
stage clock's ordinary-speed arm matches all **27 raw bytes** at target
`+0xf6e..+0xf88` (candidate `+0xf68..+0xf82`), with no base relocations
in either span. C2 still merges the scaled fractional stores with the
ordinary-speed stores.

`de7aa4c` uses ordinary `tick()` for the shot clock. It shares the
1.0f register with the preceding clock, restores the XMM3 speed and XMM0
upper-bound registers, and keeps the accumulator store at the join. Its
**120-byte** span at target `+0xf89..+0x1000` matches candidate
`+0xf83..+0xffa` after replaying the speed-table, 1.01 and GUI fields.
The six-byte position difference starts before this clock. `tick_mixed`
produces the same body here; `tick_goto` also reaches the full extent but
puts the fractional store in the scaled arm, as needed by the first two
clocks instead.

Incremental reports and linked instruction diagnostics are in
`.analysis/sol-large-owners-dec12/`, starting with `player-base-audit.json`
and ending at `final-restored-audit.json`. The original-table and alignment
controls pass. The full direct-switch suite reports the same 197 failures
and 15 errors before and after the Player changes; see
`switch-tests-before-player.log` and `switch-tests.log`.

## Geometry and clock controls

The three unscaled hurtbox maximum coordinates compile together: swapping
vector operands fixes X but reverses the otherwise-correct Y and Z memory
operands. Writing the three additions in the desired order lets C2 reuse
values from the minimum, so it still loads the wrong X operand. The
scaled collect maximum's explicit components advance the Y halfsize
load, but also pull a Z load into the preceding minimum and move the
unscaled geometry. Separate focused X references recover some memory
multiplies but change register allocation and shorten the owner.

Using `tick_nested` for all three clocks reloads 1.01 at each comparison,
with 0.99 held across clocks. This isolates the threshold allocation from
the unresolved accumulator writeback: the fractional stores still join,
and the second and third upper bounds use the wrong register. The
4,536-byte control therefore leaves more differences than the retained
nested helper. Mixing `tick_mixed` or `tick_goto` into the second clock
leaves the later thresholds cached.

The retained incremental build took 33.71 seconds and peaked at 285,644 KiB
RSS. `.analysis/player-dec12-clocks/retained-audit.json` verifies all 64
scoped owners: the other 63 keep their verdicts, extents, binding identities
and byte differences after the 16-byte link shift. All 39 compound-switch
controls pass. `retained-checks.txt` records the two byte-matched spans and
the literal reads and candidate relocations. The subsequent 34.74-second,
287,300 KiB shot-clock build is in `.analysis/player-dec12-flow/`. Its
`shot-retained-audit.json` compares all 4,540 bytes with 122 linked fields,
and the other 63 rows are unchanged. `shot-checks.txt` verifies the five
switch entries, the dispatch and table relocations, and the shot-clock
span alongside the prior 99-byte and 27-byte spans.

Preserve the five state entries and scaled hurtbox maximum. Check the
unscaled X operand with the preceding collect geometry in place, and
separate the first two clocks' scaled fractional stores from the third
clock's joined store.

The related `Player::move` (`0x441cf0`) remains 1,648/1,676 bytes.
The target saves the new horizontal velocity at
`ESP+8` and reloads it after the left-turn animation; the candidate keeps
it in EBX and can then use EBX as zero in the left-to-idle block. An
`Int2` result, separate push-velocity inputs, and named subpixel deltas
all reproduce the full candidate body and relocations. The evidence is
`move-diagnostic.json` and the three `velocity-pair*` and
`subpixel-motion-pair` trial artifacts in the same directory.
