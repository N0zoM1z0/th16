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

Extracting the complete per-bullet update into `tick_player_bullet`, with each
loop skip expressed as a helper return, also retains 861 bytes with 856 matching bytes and the same
five stack differences. The 55-owner report combines Player's full source
scope with the restored text/caller scope; every prior verdict, extent and
matched-byte count survives. The control is restored. Its source, build logs
and reports use `.analysis/player-bullet-body` prefixes. Follow the counter
and saved VM through stack-element enumeration and coloring rather than
another equivalent inline boundary.

## Stack-element order

The read-only `.analysis/bullet-stack-order/` link follows the selected
`StackPack::StackPacking` invocation (C2 RVA `0x1dbd04`), its
`ColorStackElements` entry and four `colorElemental` calls. Both complete
317-tuple walks terminate. `control.json` verifies the ordinary complete
`.text`, relocations and `.rdata` outside debug identity, plus all 55 scoped
complete PDB owners; the link exits normally.

At coloring entry, the saved VM precedes an anonymous loop-counter spill.
Both have size four and a reference count of six in their stack elements.
The bullet cursor has nine references and precedes both. The resulting homes
are `EBP-0x38` for the cursor, `EBP-0x3c` for the VM and `EBP-0x40` for the
counter. The 48-byte corner array occupies `EBP-0x34`. The target exchanges
only the VM and counter homes. `summary.json` records the four elements,
including ordinals 470 and 1117 for the VM and counter.

This bounds the remaining difference to the two equally counted stack
elements; it does not establish how the original source produced their order.
Follow their collection and the color tie ordering, or a real counter/cursor
source relationship that changes those inputs without changing the machine
loop.

Writing the traversal as `bullet = &inner.bullets[i]` inside the loop gives
842 bytes. It replaces the incrementing index with an iteration countdown
initialized to 256; the complete owner therefore differs before the stack
question can close. All other 54 scoped results remain unchanged. The source,
strict report and native diagnostic diff use `.analysis/player-bullet-indexed`
prefixes. This control is restored. The final restored comparison is
`.analysis/player-bullet-stack-restored.json`.
