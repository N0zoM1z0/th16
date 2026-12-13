# TH16 next-agent handoff

Updated 2026-12-13. Start with [AGENTS.md](../AGENTS.md). The latest
retained game-source checkpoint is `af43a00`. Keep
`build/reference-candidate/` for incremental work.

## Verified baseline

The incremental restore after the last ECL trials rebuilt `EnemyEcl.cpp` and
relinked normally. Use `.analysis/handoff-ready-20261212/strict.json` and its
`scope.txt`: **309 exact, 11 mismatch, 27 incomplete** across **347 selected
owners**, not a full audit. `baseline-comparison.json` records that the prior
Player, upper ECL, lower ECL and title scope rows reproduce their results,
extents, byte differences and binding identities. The build took 32.72 s
(297,580 KiB peak RSS); the audit took 18.27 s (326,120 KiB).

After recovering the floating stack words, the 102-owner replay in
`.analysis/lower-ecl-push-owners/retained-audit.json` preserves **92 exact,
seven incomplete and three mismatch** results. Only the lower interpreter's
extent and rejection reason changed; its upper-interpreter guard report is
unchanged. The build took 27.26 s (297,460 KiB peak RSS); the audit took
17.11 s (150,304 KiB).

The ring interpolation checkpoint in `.analysis/lower-ecl-generic-stack/`
replays 126 owners: **114 exact, nine incomplete and three mismatch**.
It adds the remaining `EclRunContext.cpp` context, including the direct
caller, and four math/RNG dependencies. Only the lower interpreter's
extent and rejection reason changed from the 122-owner pre-edit run.
The multiply/divide operand change in `.analysis/lower-ecl-ring-colors/`
reproduces those 126 results, 2,929 bindings and the upper case report.
The NOTF and interpolation checkpoint in `.analysis/lower-ecl-compare-owner/`
adds `InterpFloat::step`, which passes its 473-byte replay. Only the lower
interpreter's extent and rejection reason change in the previous scope.
The 702 flag-write checkpoint in `.analysis/ecl-upper-distinct-writes/`
reproduces all 127 results and the lower interpreter's linked body.
The 405 speed fallback in `.analysis/ecl-upper-front-results/` preserves
that scope and changes only two bytes in the upper owner. The restored
replays in `.analysis/ecl-upper-float-join/` and
`.analysis/ecl-upper-motion-lifetimes/` reproduce both interpreter bodies,
relocation offsets, scoped results and binding identities. The Player
geometry restore in `.analysis/player-state-geometry/` reproduces the
64-owner replay with the current ECL rows, both ECL bodies and the Player
geometry and clock spans. `.analysis/player-move-turn-lifetimes/` restores
`Player::move` to its full 1,676-byte extent. The current 69-owner replay in
`.analysis/player-move-effect-call/` recovers the timed effect call and
compares at 1,036 of 1,676 bytes. Five related ANM callees pass. The prior
other 63 rows, Player caller body and ECL guard code reproduce after
checking shifted addresses. The subsequent 129-owner replay in
`.analysis/ecl-beam-inputs/` recovers 713's beam timing writeback and
preserves the upper layout, lower body and both Player guards. The
[beam flow trace](knowledge/ecl-boss-eh.md#where-the-beams-planar-additions-merge)
observes `ExtractBinaryFromPhi` factor the X and Y result PHIs during
`SSAOptimizer::Execute`, before native tail merging. The branch-local packed
control regresses 556 and 703 and is not retained. The title return checkpoint in `.analysis/title-return-lifetimes/`
changes three stack operands, preserves the other 86 scoped rows and all
2,929 bindings, and reproduces both linked interpreter bodies.

`exact` here means the complete local linked-owner replay passed. The README
chart is a separate, older full audit of annotated candidates; neither is a
project-wide result or Factory acceptance. The shared Factory snapshot is
inventory-only. The isolated historical `AnmManager::restore_snapshot` pilot
is separate; its receipts are under `.analysis/th16-pilot-*/`.

## Open owners worth continuing

| Owner | Current result | Next useful action |
| --- | --- | --- |
| [`Player::on_tick_body`](knowledge/player-tick-geometry.md), `0x442560` (`src/Player.cpp`) | Mismatch, 2,980/4,540 bytes; five reviewed state entries, 122 linked fields | Keep the 445-byte geometry span at `+0x8f5` and the 257-byte state-tail/stage/shot span (target `+0xf00`, candidate `+0xf01`). The SDK scale control restores the first 55 hurtbox bytes and separates the state write, but changes the later geometry and joins the stage write instead. Trace the allocation before the C2 merge at `0xe22ff`; see `.analysis/player-state-geometry/`. Keep the XY pack, X memory operand and Z write of the unscaled maximum. |
| [`EnemyData::ecl_run_over_300`](knowledge/ecl-boss-eh.md#2026-12-12--line-laser-writeback-and-movement-controls), `0x41dcb0` (`src/EnemyEcl.cpp`) | Incomplete at switch ownership. Both extents are 21,408; the `0x478` frame, Fog `EBP-0x420` and EH graph still match. All 702 remap bytes and 559 resolved entries agree. Opcodes 702, 703, 711 and 713 match 100-, 53-, 70- and 50-byte raw parameter spans. | Keep those spans, the EH graph and 560's near return. Recover 308's handle slot and the 308/339 call setup together. The 773-byte 405 control preserves 416 but makes 560 short: the first displacement estimate is 126 instead of 130 although both final displacements are 117. Check earlier branch growth in `.analysis/ecl-upper-motion-lifetimes/`. For 536/623, move 623's angle spill between destination setup and the call to separate the late-merged stores; see `.analysis/ecl-upper-float-join/`. |
| [`EclRunContext::ecl_run`](knowledge/remapped-owner-scopes.md#keep-the-notf-boolean-out-of-the-orand-exits), `0x472030` (`src/EclRunContext.cpp`) | Incomplete, 7,042/7,046 bytes; all 94 remap bytes agree. NOTF is back to 78 bytes and the 178-byte interpolation loop agrees apart from its resolved call displacement. Ring and rotation keep their prior instruction schedules. | Restore the ADD/EQ owning pushes. The target NOT enters EQ at `sete`, three bytes before the comparison push; SUB and BIT_AND need their original near branches. The code currently ends three bytes short. Splitting off bitwise writes makes BIT_AND and NEG branch backward, but the shared push lands in AND rather than EQ. See `.analysis/lower-ecl-arithmetic-lifetimes/`. |
| [`TitleInf::do_title_screen`](knowledge/title-menu-compiler-context.md#share-only-the-recreation-return-slot), `0x44b5f0` (`src/MainMenu.cpp`) | Mismatch, 3,963/3,964 bytes. All three dispatches and 227 linked fields agree. | Move only the first-show `0x65` return from `ESP+0x18` to `ESP+0x1c` at `+0xa8` (with three arguments already pushed). Sharing all three banner returns shifts the VM spills; keep the recovered recreation and root operands. |

Retain the exact related owners, especially `BulletManager::shoot_one`
(2,984 bytes), `BulletManager::shoot_bullets` (279), `Bullet::run_ex` (5,436),
`LaserInfiniteInf::run_ex` (195) and `LaserCurveInf::run_ex` (1,548). The
handoff replay also confirms `GuiMsgVm::run` (4,780), `AnmVm::run` (14,177),
`EclRunContext::get_int_arg_given_value` (175), `TitleInf::do_player_data`
(2,304) and `PauseMenu::tick_open` (4,676). Related open work includes
[`Player::move`](knowledge/player-tick-geometry.md#player-move-motion-and-return-handles-reuse-two-words)
(combine the focus receiver with the scale and turn layout; keep the timed call),
[`Player::tick_bullets`](knowledge/player-bullet-age-compiler.md),
[`LaserLineInf::run_ex`](knowledge/line-run-ex-compiler-trace.md) and
[`SoundManager::update_sound_thread`](knowledge/audio-scalar-and-sound-data.md).
The [roadmap](ROADMAP.md) covers other subsystems.

## Resume locally

```sh
git status --short --branch
/usr/bin/time -f 'elapsed %e s, peak RSS %M KiB' \
  nice -n 10 taskset -c 5,6 scripts/repo-python scripts/build.py
/usr/bin/time -f 'elapsed %e s, peak RSS %M KiB' \
  nice -n 10 taskset -c 5 scripts/repo-python scripts/audit-reference.py \
  --address 0x442560 --json .analysis/player-focused.json
```

Use available CPU IDs on a different host. The single-address audit is a
probe; before retaining a source change, repeat `--address` for affected
owners and known consumers. The four prior scopes are under
`.analysis/player-dec12-writeback/`, `.analysis/ecl-boss-focus/dec12-sol-writeback-types/`,
`.analysis/ecl-boss-focus/dec12-sol-lower-cases/` and
`.analysis/title-sol-dec12-return/`. Build and audit serially. After restoring
trial sources, rebuild before trusting the PE or receipt. A matching extent,
case score or read-only compiler trace cannot replace an independent complete
comparison. Do not use padding, fabricated locals or compiler interventions
to claim a match. Keep coherent local commits; push only on request.

Keep private inputs and the live build graph. See [ARTIFACTS.md](ARTIFACTS.md)
for archived observer payloads and trial reports. The
[December 5–12 chronology](HANDOFF_20261205-12.md) and
[December 2 handoff](HANDOFF_20261202.md) preserve earlier checkpoints.
Their instructions and measurements are historical.
