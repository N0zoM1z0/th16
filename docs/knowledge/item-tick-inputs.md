# Item tick inputs and pickup entries

`ItemManager::on_tick_body` (`0x42f4e0`) now has a 3,132-byte candidate
against the 3,100-byte target, down from 3,192 bytes. Its frame matches the
target's `0x20` bytes instead of `0x28`. The complete owner remains incomplete;
no new exact function is claimed. The retained comparison is
`.analysis/item-tick-retained.json`: all 31 preceding local passes survive
across the 34 Item and Globals owners. Factory acceptance remains
`not-submitted`.

## Recovered behavior and inputs

The target inlines free-list release only in the rising item's off-screen
branch (`+0x18b`). It calls the out-of-line release from the season,
falling and collected branches (`+0x341`, `+0x6d3`, `+0x9ce`). A private
inline implementation now serves that first branch and the ordinary
`Item::release` entry. The latter retains its complete 44-byte pass.

Autocollection's inlined angle calculation reads the cached player in ESI,
including its coordinates at `+0x610` and `+0x614`; it does not reload
`g_Player`. Passing that player into the angle helper recovers the frame and
entry register roles. The attracted item's separate, out-of-line angle call
still uses the global player. The season branch also retains a velocity
pointer for its vector input and polar call, while its writes remain Item
field accesses.

The collection and attraction rectangles reject an item when any strict
outside comparison succeeds. The old conjunction of `<=` comparisons had
different behavior for unordered inputs. Keep the negated `>` disjunctions
and the actual additions of the zero half-size; simplifying away those
additions would also change floating behavior. Capturing X, Y and the two
upper coordinates before the checks recovers their shared input lifetimes.

The slowdown jitter draws Y first, then X. The first RNG result is saved at
target `+0x5fc`, reloaded at `+0x60a`, and placed in the Y slot before the
vector copy. Explicit sequential calls preserve this order. The former
two-call constructor expression let this compiler assign the first draw to
X instead.

## Receiver-free pickup ABI

The target's season, life, bomb and bomb-fragment entries use `g_Globals`,
receive no `this`, and pop an unused four-byte stack slot. The season, life
and fragment declarations now express that ABI with static `__stdcall`
members while retaining their generic `/INCLUDE` roots. Their complete
92-, 57- and 131-byte bodies still pass. This removes the three unnecessary
receiver loads in Item tick. Its callers still push zero where the target
allocates the unused slot with `push ecx`.

Bomb collection needs caller visibility without prohibiting the copy inlined
into fragment collection. The private empty `HARNESS_CALLED_INLINE` marker
uses the existing build scanner's `HARNESS_CALLED` visibility selection but
adds no `noinline` attribute. Its 62-byte entry and the fragment's complete
body both pass. The known calls to these four helpers occur only in Item
and Globals; no comparator or build-helper rule changed.

## Controls and remaining work

- Inlining all four releases expands the candidate to 3,344 bytes. Keep the
  selective boundary. Extracting a rectangle-result helper can also make
  MSVC inline the collected release; that control is restored.
- Making all four pickup entries caller-visible without retaining generic
  roots lets MSVC split guards into the caller and leave partial entries.
  Three preceding callee passes fail. Forcing the season entry out of line
  instead still gives a wrong 90-byte owner.
- Whole-vector assignment introduces stack temporaries. Scalar displacement
  parameters produce a smaller 3,096-byte owner but change the constant
  registers and movement instructions. Using the season velocity pointer
  for every write similarly shortens addresses that the target retains as
  Item field accesses. These size reductions are not retained.
- Separate attraction branches with a shared label leave the same
  continuation difference. `tick_goto()` leaves the same extent and reverses
  the timer's integer/fractional writeback order; retain ordinary `tick()`.

The remaining differences include movement operand and store order, the
focused attraction continuation, the PIV value's saved SIMD register, timer
addition, and the placement of constant reloads after calls. The target
reloads XMM4 after delayed initialization and collected release; the
candidate delays those reloads into the loop footer. Follow the real input
and callee summaries before adding more local allocation controls.

The private controls use the `.analysis/item-*` and
`.analysis/globals-*` prefixes. `item-tick-retained.diff` is only a locating
disassembly; the complete linked-owner report supplies the strict result.

## 2026-12-13 — common power pickup continuation and rising motion

`f735a74` closes the complete 665-byte `Item::collect_power` owner
(0x430100), including all 33 linked fields. In the maximum-power branch,
both the full-value and reduced-value cases share the final white score
popup. Moving that single operation to the join retains both distinct
first popups, score counters, and the subsequent score award. The old
652-byte candidate is no longer the comparison input.

`816cb51` forms the scaled displacement for a rising item and uses the
SDK vector addition with displacement first. The generated rising-state
movement itself is unchanged; the seasonal and autocollection movement
blocks elsewhere in the same owner recover folded additions. The complete
candidate shrinks from 3132 to 3116 bytes against 3100 original bytes.
The normalized instruction alignment for the code prefix (excluding the
64-byte table suffix) improves from 570 to 572 matching instructions.
This is diagnostic progress, not a complete strict pass.

The 425-owner incremental reports `item-retained.json` and
`rising-retained.json` in `.analysis/gpt-web-20261213-r19/` report 377 exact,
35 incomplete and 13 mismatch. The second report changes only the active
tick owner's extent. The 665-byte pickup remains exact. Rewriting every
state's position components at once reaches 3096 bytes but degrades the
instruction diagnostic. Adding the SDK form to the season branch gives
3120; adding it to falling gives 3112 but loses five aligned instructions.
The free-list unlink helper grows spawn_item from 805 to 838. These trials
are restored; continue from the isolated rising-motion checkpoint.
