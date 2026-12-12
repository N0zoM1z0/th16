# Player tick color mode, box vectors and clocks

`Player::on_tick_body` (`0x00442560`) owns 4,540 target bytes, including
its five-entry state table. The 4,520-byte candidate at `1967488` already
has all five case-entry offsets and the original dispatch instruction
position. It still fails the independent extent check: its table begins
at `+0x1194` instead of `+0x11a8`.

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
both the half-size and player-scale multiplies; the focused box has a
separate X memory-operand difference in the unscaled path. Reversing
scalar multiplication in the vector expressions leaves the decoded body
unchanged. Using the SDK scale and arithmetic functions for both sides
of all three scaled boxes expands the owner to 4,572 bytes. Separate
minimum-axis results or an SDK subtract into a local shrink it to 4,508
without recovering the load schedule. These controls are restored.

The original clocks hold 0.99 in XMM2 and reload 1.01 into XMM0 at each
upper bound. The first two write the fractional accumulator before
converting it; the shot clock writes it at the join. The candidate
caches both thresholds and joins the first two fractional stores.
Changing the stage clock to `tick_goto` or `tick_split` and the local
rate/input controls do not recover the combination.

Incremental reports and linked instruction diagnostics are in
`.analysis/sol-large-owners-dec12/`, starting with `player-base-audit.json`
and ending at `final-restored-audit.json`. The original-table and alignment
controls pass. The full direct-switch suite reports the same 197 failures
and 15 errors before and after the Player changes; see
`switch-tests-before-player.log` and `switch-tests.log`.

The owner remains incomplete; preserve the state entries and the matching
maximum while working on the scaled minimum, focused/collect boxes and
clocks.
