# Player update and circle-check source contexts

## Historical source controls

Four natural source contexts were compiled, compared over their complete
affected owners and rejected. Player.cpp was restored byte for byte and
rebuilt. No game source change or exact credit was retained in that batch.
At that checkpoint, canonical results were **815 exact, 63 mismatch and 337 incomplete**, covering
145,004 exact primary bytes and 878 retained comparison units.

The full player update remains an independently reviewed **4,540-byte** original
against a **4,508-byte** candidate. Its original comprises 4,519 code bytes,
one alignment byte and five DWORD targets. The candidate has 4,487 code bytes,
one alignment byte and the same number of target slots. Both complete scopes
and their actual table locations are retained; neither is shortened to the
other's code prefix.

## Update-body differences

Diagnostic alignment of the full instruction streams locates several distinct
differences behind the net 32-byte extent gap:

- The item-drop path uses NEG plus ADD in the original power calculation and
  a subtraction in the candidate. The original carries the item-position
  address in EDI; the baseline candidate saves/reloads it through a stack slot.
- Two inlined timer-decrement paths retain a multiplication by the fixed
  1.0f value in the original. The candidate folds these operations away. This
  is the same unresolved context already documented in ZunTimer.cpp; the
  Player review does not establish a replacement timer implementation.
- The afterimage path clears and reloads the original mode word differently
  from the candidate's cached ECX value. Bitfield/type and alias context
  remain unproven; no new flag type or forced access is introduced.
- Scaled hurt/collection/attraction boxes have different load, multiply,
  packing and store schedules, including different memory operand choices.
  Register or scheduling normalization would hide real byte differences.

These are diagnostic findings, not independent exact credit for matching
subranges. The existing strict complete-owner profile still refuses the body.

Two used position-pointer contexts were tested:

| Trial | Natural source context | Complete candidate | Code / alignment / table bytes | Result |
| --- | --- | ---: | --- | --- |
| Baseline | Direct member coordinates and repeated item-origin expression | 4,508 | 4,487 / 1 / 20 | Extent refusal |
| Drop pointer | Read coordinates and pass the item origin through a local pointer | 4,504 | 4,482 / 2 / 20 | Extent refusal |
| Call origin | Keep direct coordinate reads; use the local pointer for item creation | 4,508 | 4,487 / 1 / 20 | Extent refusal |

The first pointer context changes stack/data flow but also reloads Y from the
short pointer-relative address instead of retaining the original cached value.
The second still has a different complete owner. Neither context recovers the
original five-case mapping or full extent. Matching one stack slot is not a
reason to retain the surrounding differences. Both contexts are restored.

## Complete circle-check trials

The original and baseline Player::check_hit_circle both own 258 bytes; baseline
replay is **181/258**. The original first loads Y, then X, before completing the
two coordinate differences. Its shared zero return appears beside the dialogue
guard; the candidate places that return after its final successful return.
These choices affect instruction order and branch offsets throughout the tail.

| Trial | Natural source context | Complete candidate | Strict result |
| --- | --- | ---: | --- |
| Float2 displacement | Construct the two coordinates actually used by circle distance | 261 | Full extent refusal against 258 |
| Combined guard | Combine dialogue and non-graze invalid-state rejection, preserving short-circuit behavior | 258 | Complete mismatch, 190/258 |

The Float2 trial also changes the separate LTCG caller
`Bullet::check_player_collision` from a complete 449-byte candidate to 460
bytes. Its original is now independently reviewed as a dense complete
448-byte owner with 130 reachable instructions, immediately followed by the
next entry. Thus the trial also widens that existing extent refusal. This
side effect is recorded with its full payload, PDB producer, linked fields and
relocations; no prefix comparison or credit is taken. Restoration returns the
caller to 449 bytes. See `.analysis/player-secondary-original-scope.json` and
`.analysis/review-player-secondary-owner.py`.

Both contexts are rejected and restored. The latter's nine additional matching
bytes do not recover the original complete control flow or load order. No
register, stack displacement, branch location or timer operation is normalized.
No dead local, volatile access, padding helper or artificial arithmetic is
introduced. Do not repeat these four contexts or force the unresolved timer
multiplications or shared-return placement.

## Validation and retained evidence

All 209 existing controls across nine suites pass. Every preceding exact result,
complete mismatch and retained unit remains retained. Restoration checks prove
baseline source/build input identity, all 1,719 complete source-qualified linked
owner entries/extents/raw hashes, current artifact hashes and all 192 dependency
stamps. No clean build or archived-output substitution is used.

`.analysis/player-context-source-trials.json` retains full original/trial
payloads, complete PDB producers, every linked field and PE relocation, actual
table locations/cases, artifact/source identities and strict outcomes. It also
records each trial's complete linked-owner changes. Source/output sets remain
under `.analysis/player-tick-source-baseline/`,
`.analysis/player-tick-{drop-pointer,call-origin}-artifacts/` and
`.analysis/player-circle-{vector2,combined-guard}-artifacts/`.

Diagnostic instruction evidence is `.analysis/player-tick-baseline-layout.json`
and `.analysis/player-tick-{drop-pointer,call-origin}-layout.json`. Reproducers
are `.analysis/review-player-tick-layout.py` and
`.analysis/review-player-context-trials.py`; their diagnostic alignment is not
an Oracle or an acceptance source. Restoration and canonical evidence are
`.analysis/player-context-restored-build.log`,
`.analysis/player-context-restored-check.json`,
`.analysis/player-context-full-audit.log` and
`.analysis/player-context-regression-check.json`. Suite logs use
`.analysis/player-context-<suite>-controls.log`, matching `scripts/test-<suite>.py`.
Source-origin review remains open; Factory acceptance remains unsubmitted.
That historical batch was not published.

## XY projection closes circle collision (2026-12-01)

`Player::check_hit_circle` (`0x4439e0`) now passes its complete 258-byte owner
and all six bound linked fields in the local strict comparison. Keep
`circle_displacement`: capture the player's Y and X coordinates in one
`Float2`, construct the other point's XY value, and return their vector
difference before computing squared distance. Both projected points and the
returned displacement are used values. The public signature and headers are
unchanged.

The preceding scalar candidate matched 247/258 bytes. Its radius copy and
squared distance occupied XMM4 and XMM3, opposite the target. A read-only C2
link reproduces all 142 selected ordinary owners with their complete PDB
extents, module/object identities, linked fields and PE relocations. Six
complete walks cover register allocation, NColor and PreEncode. The baseline
NColor assignments are explained by unequal priorities:

| Lifetime | Weighted use benefits | Live cost | Priority | Register |
| --- | ---: | ---: | ---: | --- |
| Squared distance | 400 | -6 | 394 | XMM3 |
| Radius copy | 376 | -6 | 370 | XMM4 |

A second read-only link reproduces the same 142 owners and records every
priority contribution for those two lifetimes. With budget 15, the distance
has eight uses in entry block 1 and one each in blocks 3 and 4. Radius has
one, two and three uses in those blocks. Both incur the same six-point
penalty in block 2. The 24-point gap comes entirely from weighted use benefits,
not a tie or extra live cost. The distance lifetime includes the X load,
subtraction, square and accumulation after NColor combines those values.

The returned XY displacement recovers the target radius/distance registers,
but result construction and input capture must also agree. These complete
258-byte controls distinguish them:

| Source control | Matched bytes | Finding |
| --- | ---: | --- |
| Compute radius squared before the coordinate differences | 163 | Moves arithmetic and changes allocation |
| Name radius squared at its original use | 247 | Complete body equals the scalar baseline |
| Save the actual radius input before coordinate reads | 247 | Complete body also equals the scalar baseline |
| Return component differences assigned Y then X | 242 | Recovers radius in XMM3 but reverses distance accumulation |
| Return component differences assigned X then Y | 246 | Recovers the registers and accumulation, but reads X too early |
| Construct that returned pair directly, or save scalar input Y first | 246 | Both reproduce the complete X/Y-assignment control |
| Project both actual XY input points, then subtract | 258 | Complete local strict pass |

The retained projection reads player Y before X while keeping X-first
subtraction and accumulation. The helper with direct component differences
and the scalar Y snapshot are not interchangeable with those input point
values. All failed controls are restored.

Evidence is `.analysis/player-circle-input/`: source/native snapshots,
strict reports and `neutral-controls.json`; `allocation/` retains the first
read-only link and `distance-chain.json`. `priority/priority-control.json`
and `priority-summary.json` retain the fully reproduced contribution walk.
The final 142-owner comparison is `exact-final.json`; `exact-retained.json`
checks that all 123 preceding passes survive and adds this collision check.
The scope includes Player, both known caller units (Enemy and BulletManager),
and the preceding GameThread/BGM control group.

## 2026-12-13 — planar bullet hitbox and common return

`Bullet::check_player_collision` (0x4124b0) now passes all 448 bytes and
15 independently bound linked fields in the local strict comparison.
The preceding 449-byte candidate had two differences: the cancellation
position occupied EBP-0xc rather than EBP-0x10, and its X velocity product
loaded X before multiplying by frame speed rather than copying frame speed
and multiplying by the memory operand.

`f51bdd9` declares the actual two-component hitbox at Bullet+0xc40, leaving
the integer bullet index at +0xc48 outside the rectangle. The scaled size
and `Player::check_hit_rect` now use Float2. All four goal stack offsets
match; the 283-byte rectangle query stays locally exact. `5ded32c` places
the displacement calculation in an inline helper taking the velocity and
frame speed. The native X product and complete 448-byte extent recover,
leaving 444 matching bytes. The four residual bytes were branch displacements
to the duplicate return after grazing. `b6aeccd` shares the hit return with
non-grazing paths while leaving the successful graze return separate.
An ordinary early-return expansion instead produced 450 bytes and was
restored. These changes use actual data types and control flow.

The incremental 272-owner scope in
`.analysis/gpt-web-20261213-r13/collision-exact.json` reports 232 exact,
28 incomplete and 12 mismatch, with all other 271 results unchanged.
The 5436-byte transform dispatcher and 283-byte rectangle query stay exact.
The selected frontier records this complete closure. Reusing
`circle_displacement` in the larger damage-query owner changed its candidate
extent from 767 to 762 against 774, and is restored.
