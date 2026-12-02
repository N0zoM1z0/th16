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
loop skip expressed as a helper return, leaves the full owner at 861 bytes
with the same five stack differences. The 55-owner report combines Player's
full source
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

The collection trace below explains how these elements reach this order.

Writing the traversal as `bullet = &inner.bullets[i]` inside the loop gives
842 bytes. Both this control and the 861-byte baseline use an iteration
countdown initialized to 256. The indexed form removes the separately spilled
bullet cursor and its advance; the retained baseline advances that cursor
alongside the timer-based induction pointer. All other 54 scoped results
remain unchanged. The source, strict report and native diagnostic diff use
the `.analysis/player-bullet-indexed` prefix. This control is restored. The final restored comparison is
`.analysis/player-bullet-stack-restored.json`.

## Collection changes the tie order

The completed `.analysis/bullet-stack-usage/` link follows all thirty
`AddStackElement` calls in the selected `StackPacking` invocation. Its
`control.json` reproduces the ordinary complete text, relocations and rdata
outside debug identity, plus all 55 scoped owners. Both 317-tuple walks
terminate, all thirty collection entries have matching returns, and the
link exits normally.

The counter is first collected at row 10, before the VM at row 63. It still
precedes the VM with four references at row 203. Five separate VM reload
copies at rows 207, 211, 215, 219 and 223 raise the VM's count from one to
six. At its fifth reference the VM moves ahead of the counter, whose count
is still four. The counter's final two references at rows 300 and 307 bring
it to six without exchanging the tied elements. Thus the current order
arises during collection rather than directly from declaration order or
symbol ordinal. `collection-summary.json` records each visit and list state.

The five VM reload copies occupy labeled jump blocks. Only one VM reload
remains in the ordinary body, at `+0x238`; the initial store is at `+0xbd`.
`native-spills.txt` records those accesses and the three countdown accesses.
The stack collector therefore sees copies that later native cleanup merges.
Follow their control-flow inputs when trying to recover the target homes.

The following source controls are restored. Each compares all 33 Player
owners and preserves every other verdict, extent and matched-byte count.

| Source control | Complete owner | Finding |
| --- | ---: | --- |
| Positive VM branch, cleanup in `else` | 874 bytes | Different extent |
| Separate returns for point-boundary checks | 861 bytes | Complete raw baseline reproduced |
| Age guard nested around corner predicate | 861 bytes | Complete raw baseline reproduced |
| Four-corner predicate with early false returns | 865 bytes | Same exchanged VM/counter homes |
| Four-iteration corner predicate | 722 bytes | Different extent |

Sources, incremental logs, reports and selected native diagnostics use
`player-bullet-positive-vm`, `player-bullet-screen-returns`,
`player-bullet-age-guard`, `player-bullet-corner-returns` and
`player-bullet-corner-loop` prefixes under `.analysis/`. The two raw equality
checks have `-control.json` suffixes. The final restored comparison is
`.analysis/player-stack-collection-restored.json`. The original source inputs
to the edge copies remain unresolved.
