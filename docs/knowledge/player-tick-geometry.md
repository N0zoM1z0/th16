# Player tick color mode, box vectors and clocks

`Player::on_tick_body` (`0x00442560`) owns 4,540 target bytes, including
its five-entry state table. `aacf5a3` advances the candidate from 4,520 to
4,536 bytes; `de7aa4c` restores the 4,540-byte extent and the table at
`+0x11a8`. All five case-entry offsets and the dispatch position agree.
The December 13 [handoff replay](../NEXT_AGENT.md) reproduces the
`340d936` body after linkage resolution: 2,980 of 4,540 bytes match,
with 122 linked fields and 83 relocation sites.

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
that span.

`9ba6812` applies the player scale as the right operand of both scaled
collect-box expressions, after halving the vector. This keeps both
multiplies and recovers the entire collect box plus the adjacent
hurtbox minimum tail and focused minimum head. `+0x8f5..+0xab1` now
matches all **445 bytes** after binding its 0.5 literal; the final 384
bytes have no relocations. The minimum's first loads and the focused
box's later writes still differ.

## Clock writebacks

The original clocks hold 0.99 in XMM2 and reload 1.01 into XMM0 at each
upper bound. The first two write the fractional accumulator before
converting it; the shot clock writes it at the join. `aacf5a3` uses a
nested clock helper for the state and stage clocks, with the fraction
updated in each source branch and the integer frame committed at the join.
The linked result now loads 0.99 into XMM2 and reloads 1.01 at all three
upper bounds, into XMM0 for the first two and XMM2 for the third. The
stage clock's ordinary-speed arm matches all **27 raw bytes** at target
`+0xf6e..+0xf88` (candidate `+0xf68..+0xf82`), with no base relocations
in either span. At this checkpoint C2 still merged both scaled
fractional stores with the ordinary-speed stores.

`de7aa4c` uses ordinary `tick()` for the shot clock. It shares the
1.0f register with the preceding clock, restores the XMM3 speed and XMM0
upper-bound registers, and keeps the accumulator store at the join. Its
**120-byte** span at target `+0xf89..+0x1000` matches candidate
`+0xf83..+0xffa` after replaying the speed-table, 1.01 and GUI fields.
`9ba6812` moves that same matching span three bytes later. `tick_mixed`
produces the same body here; `tick_goto` also reaches the full extent but
puts the fractional store in the scaled arm, as needed by the first two
clocks instead. Using `tick_goto` for either of those earlier clocks
keeps the upper threshold cached for later clocks and still joins the
scaled store. Reusing a named rate reproduces the retained shot-clock
checkpoint byte for byte.

`340d936` splits the fractional write and integer conversion into an
inline helper with a reference to the accumulator. In the stage clock,
C2 now adds through the accumulator memory operand, stores the scaled
fraction, then converts it. The entire stage and shot clocks match at
candidate `+0xf13..+0x1001`, one byte after target `+0xf12..+0x1000`.
That span is 239 bytes with five independent bindings. The preceding
18-byte state-clock tail also matches at the same shift. The state
clock still merges the scaled fractional store, and schedules its
ordinary-speed 1.0 load differently. Changing the helper to take speed
by reference or first reproduces the preceding candidate without the
stage recovery. Naming the converted result or chaining the assignment
preserves the new body but does not fix the state clock.

The follow-up state-only controls also preserve the candidate byte for
byte when they bind the fraction, reverse the ordinary addition, return
the updated fraction before converting it, or pass the integer frame
as a reference output. Early-return and shared-label clocks instead
cache the upper bound again and drop to 4,524 bytes. A whole-frame
helper for both clocks loses the scaled stage write, as does passing
the whole timer instead of the accumulator to the state-only helper.

Incremental reports and linked instruction diagnostics are in
`.analysis/sol-large-owners-dec12/`, starting with `player-base-audit.json`
and ending at `final-restored-audit.json`. The original-table and alignment
controls pass. The full direct-switch suite reports the same 197 failures
and 15 errors before and after the Player changes; see
`switch-tests-before-player.log` and `switch-tests.log`.

## Geometry and clock controls

The unscaled X memory operand at target `+0xc5c` belongs to the hurtbox
maximum. Swapping vector operands fixes X but reverses the correct Y and
Z memory operands. Separate coordinate additions let C2 reuse values
from the minimum and still load the wrong X operand. Binding the
unscaled vectors to references leaves the extent unchanged but loses the
scaled hurtbox maximum match in the preceding branch. Separate focused
X references recover some memory multiplies but shorten the owner.
With the collect interval in place, swapping only the addition in the
focused maximum brings its X memory add and most of the preceding minimum
tail into order. It loses the next unfocused minimum's X multiply, so it
is not retained. Mixed per-axis maximum expressions shorten the owner
to 4,524 bytes. A shared center reference in the scaled branch folds
several separate center loads into arithmetic and shortens the owner to
4,460 bytes; it loses the 445-byte matching interval.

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

`collect-retained-audit.json` and `collect-checks.txt` in the same
directory verify the 445-byte span, the 27-byte ordinary stage arm and
the relocated shot clock. The current
`.analysis/player-dec12-focused/clock-retained-audit.json` and
`clock-checks.txt` also verify the complete stage clock and state tail;
the other 63 rows are unchanged. The retained incremental build took 31.88
seconds and peaked at 299,096 KiB RSS.

Continue with the initial hurtbox loads, the rest of the focused box and
the state clock's scaled fractional store. Preserve the reviewed switch
and the recovered spans.

The targeted `late-trace/` relink of the stage-clock checkpoint completes
and reproduces the Player contribution and its relocations; it does not
reproduce the whole image's text or relocation table. The float-store
walks retain all three writes of each of the first two clocks through
Lower, Peeps and pre-register Late Global. After Clean, the state clock
has only the joined write, while the stage's scaled and ordinary writes
are both present. The asymmetry therefore arises after the sampled
pre-register pass, not when the helper's statements first lower.
`stores.jsonl` records the state IDs `0x2d6`/`0x2da` and stage IDs
`0x2db`/`0x2df`.

The follow-up in `.analysis/player-dec12-writeback/late-bracket/` finds
that all six stores survive register assignment and both final lowering
steps. `late-narrow/stores.jsonl` brackets the change at C2 RVA `0xe22ff`,
after `MdmClearStackLevels` and before Clean. It reduces the three
state stores to one but keeps two stage stores. On entry the state
stores share one source register descriptor; the stage's ordinary and
scaled stores have different descriptors. This matches the emitted
register distinction: the state result uses XMM0 on both paths, while
the stage's scaled result uses XMM3. The next state-clock experiment
should change that register lifetime, not add another source store.

Both diagnostic relinks completed and reproduced the full Player owner
and its relocations, not the whole image. All new source controls were
restored. `.analysis/player-dec12-writeback/replayed-audit.json` and
`replayed.json` reproduce all 64 focused rows and the retained owner.
The restoring incremental build took 25.28 seconds and peaked at
291,764 KiB RSS.

### Hurtbox input order and state clock allocation

Constructing the scaled hurtbox minimum by components, using the existing
scaled extent, restores the loads at `+0x8ca..+0x900`. Scaling the extent
through `D3DXVec3Scale` before the original vector subtraction restores
the same 55 raw bytes. These controls change the later multiply and pack
order; the existing 445-byte interval no longer matches. The input
ordering is recoverable without re-expressing the minimum in terms of
new box fields, but the load and writeback schedules must be verified
together.

Using the SDK subtraction for the scaled minimum also changes the
unscaled maximum, without touching its source. Its 48-byte X/Y/Z
load-and-add sequence at target `+0xc54` agrees at candidate `+0xc57` in
the in-place control. That drops the complete owner to 4,536 bytes, and
the scaled minimum uses three scalar destination stores instead of the
original XY pack and separate Z write.

The scale-only control, and a separate control that accumulates the
unscaled maximum's coordinates, keep the scaled state result in XMM1 and
restore the separate fractional store. The state-clock sequence agrees
for 143 bytes (`+0xe83..+0xf12`) apart from the five linked fields. The
stage's scaled result then uses XMM0 and joins the ordinary write, and
the shot clock's threshold registers change. Changing the scaled state
addition into `rate += current_f` alone does not recover its store. The
trial sources, disassembly, and complete bodies are in
`.analysis/player-state-geometry/`.

The read-only relinks of the baseline and scale-only control reproduce
each 4,540-byte body and its 83 relocation offsets. `observer/` samples
coloring, final flow and scheduling. In the baseline the state paths
already share one source register as they enter final flow, and the
stage's scaled path has a different register. The scale-only relink
shows a different allocation after coloring and the linked result swaps
which clock has a separate write. Compare the destination addresses in
new traces rather than assuming that memory descriptor numbers stay
fixed across source changes.

In `.analysis/player-tick-axis-lifetimes/`, a helper that names the
scaled halfsizes restores the first 55 hurtbox bytes but changes later
packing. Scaling a local extent in place restores the state-clock scaled
write while moving geometry and later clock entries. The corresponding
unscaled maximum controls also change neighboring schedules. None was
retained; `geometry.log` records each complete extent and the handoff replay
reproduces the original checkpoint after restoring source and linked outputs.

### Player move: motion and return handles reuse two words

`dc865fd` restores the 1,676-byte extent of `Player::move` (`0x441cf0`),
which `Player::on_tick_body` calls in its normal state. The original
returns the focused ANM handle in the word later used for the horizontal
velocity at `ESP+8`. The other word holds the vertical direction, the
vertical velocity at `ESP+0xc`, and finally the timed effect handle.
Two separate unions recover those lifetimes, the eight-byte aligned
frame without an EBX save, and the horizontal reload after turn-left.
Ordinary placement constructs the result in the right storage but adds
exception cleanup. A single two-handle array adds a security cookie;
the separate nonallocating slots avoid both. Binding the position and
velocity fields also restores both in-memory subpixel additions.

At that checkpoint the full owner passes boundary review and is a
mismatch, with **1,011 of 1,676 bytes** agreeing after replay of 44 linked
fields. The prefix is
continuous through `+0x10c`; the first difference is the XMM register
holding 1.0 in the focus branch. The focus scale still needs the two
separate additions, the turn code joins right-turn with left-to-idle
instead of right-to-idle, and the subpixel path reloads Y instead of
keeping both converted deltas in registers. Grouping the idle tests
recovers the right-hand shared call in a control but changes the branch
order and extent. Using subtraction of negative one recovers the XMM2
literal allocation but emits a different arithmetic instruction.

The incremental replay in `.analysis/player-move-turn-lifetimes/`
compares 64 owners: the other 63 results and 2,929 bindings are unchanged.
The Player caller's 4,540 bytes after linkage replay, relocation offsets
and five state entries reproduce. Independent symbol checks account for
all shifted fields in both ECL guards; their other bytes and relocation
offsets reproduce.

#### Capture the timed effect receiver before constructing the handle

`c639c25` names the loaded ANM file and recovers the 30-byte timed setup
and call at `+0x535`, including the manager and callee fields. C2 computes the handle's
stack address in ECX and pushes it before loading the ANM file into ECX.
This moves the manager relocation from `+0x537` to `+0x542`. The other
bytes and relocation offsets reproduce. The incremental replay in
`.analysis/player-move-effect-call/` moves the strict comparison from
1,011 to **1,036 of 1,676 bytes**, with no new residual offsets. The five
added ANM callees pass, including the 14,177-byte `AnmVm::run`. All other
63 prior rows, 2,929 bindings, the Player caller and both ECL guards
reproduce. The build took 35.76 s (293,032 KiB peak RSS), and the audit
took 9.76 s (185,356 KiB).

The same change restores the 24-byte focused setup at `+0x133` in a
control but removes an extra byte before the scale block. Checking the
previous velocity first in left-to-idle recovers the original seven-byte
immediate compare, at an earlier offset, and returns the extent to 1,676.
That combination agrees at 1,127 bytes but introduces eleven new
mismatching offsets in the intervening code. The frontier check rejects
it. Keep the timed setup, and revisit the focused call with the pending
scale and turn layout changes rather than updating the residual on this
control.

Two controls isolate the remaining effects of allocation. Explicitly
initializing the integer X and Y deltas before storing either lets C2 keep
both conversions in registers and reproduce all 40 bytes from target
`+0x3c5` at candidate `+0x3bf`. It removes the six-byte reload and is not
retained by itself. A shared scalar/SSE unit constant in the focus scale
recovers the 19-byte subtraction-through-additions sequence at target
`+0x189`. It puts the X write first and moves the 1.0 load between the
player-scale load and subtraction instead of keeping it live across
effect creation. Keep the
recovered call sequences while fixing the store order and constant
lifetime. Source and disassembly controls are in
`.analysis/player-move-turn-lifetimes/`.

### 2026-12-14 — rightward animation tail and subpixel inputs

The focused effect creation now names its ANM file before constructing the
handle, as the timed-effect path already does. The right-turn and right-idle
cases share the real animation initialization tail, rather than leaving the
compiler to merge right-turn with left-idle. The two integer subpixel deltas
are computed before publishing the velocity fields. The right-turn path
skips the later zero-horizontal tests, which cannot hold for that path.

Together these changes preserve the 1,676-byte complete owner and increase
the locally matched bytes from 1,036 to 1,228. The normalized instruction
alignment diagnostic rises from 324 to 340 of 362 original instructions;
the full owner is still a mismatch. The 214-owner comparison retains 183
local exact, 20 incomplete and 11 mismatch, with no other row's verdict,
extent or matched-byte count changed. Evidence:
`.analysis/gpt-web-20261214-r76/right-tail-scope.json` and the two linked
images in that directory. The old frontier's individual residual offsets
are not automatically superseded by the new aggregate count. The focus
scale and remaining branch displacement differences still require work.
