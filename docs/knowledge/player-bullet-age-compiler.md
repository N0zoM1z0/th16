# Player bullet age writeback

The retained `Player::tick_bullets` (`0x4456d0`) now owns the target's full
861-byte extent instead of 863 bytes. A local inline timer helper keeps the
integer and fractional results until their common writeback. Reading
`previous = current` before capturing `cur = current` also makes MSVC choose
`&age.current` as the induction base. The complete timer sequence at
`+0x2ce..+0x328` matches after independently bound fields are replayed.

The complete local strict comparison matches 856/861 bytes. All five remaining
differences are stack displacements: the counter uses `EBP-0x40` instead of
`EBP-0x3c`, and the saved VM uses the opposite home. They occur at offsets
`0x2c`, `0xbf`, `0x23a`, `0x32a` and `0x341`. No complete owner closes.

The following controls do not recover those homes:

- Hoisting the VM or corner-array declaration.
- Using an unsigned counter and exchanging the two loop-increment expressions.
- Passing the bullet to the timer helper instead of its timer.
- Extracting the corner write and off-screen predicate into an inline helper.

A signed countdown loop also changes the loop-end instructions. A nested
speed test grows the owner to 865 bytes and changes the SSE allocation.
Expanding timer operations directly through `bullet->age` instead of a timer
parameter changes the induction base and grows the owner further.

The retained source and removal of redundant scopes preserve all 27 previous
local passes in the 33-owner Player translation unit. Reports and controls are
under `.analysis/player-tick-*`; the final combined affected comparison is
`.analysis/reconstruction-focused.json`. Follow stack allocation of the counter
and saved VM together; declaration placement alone does not select their homes.
