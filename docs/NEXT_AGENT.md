# TH16 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md) and [local artifacts](ARTIFACTS.md). Run
`git status --short --branch` and preserve incoming work. Use repository ID
`th16` and provider `th16-ghidra`. The incremental build and game analyzer
project are intact. Historical handoffs are in Git: `852c488:docs/NEXT_AGENT.md`
for the r88–r120 notes and `1caca82:docs/NEXT_AGENT.md` for earlier work.
Their reports describe the builds that produced them, not the current
executable.

## Current baseline

`ace6b7e` makes the ANM reload image input read-only without changing its
100-byte owner. The five `final-*.json` reports under
`.analysis/gpt-web-20261215-r120/` match the live build receipt: upper ECL,
enemy damage, extra drops, ANM texture reload, and snapshot VM allocation.
They cover one owner each. There is no current broad audit; r119's
`final.json` is a historical comparison. The Factory accepted snapshot is
inventory-only, so none of these local reports establishes acceptance.

## Where to continue

Extents below are candidate/target. Matched bytes and case diagnostics are
not substitutes for a complete strict pass. Recheck older scopes when you
return to them.

| Target owner | Frontier and next source question |
| --- | --- |
| `EnemyData::ecl_run_over_300` `0x41dcb0` | 21404/21408 bytes, 20/174 primary case starts agree. Preserve the 702-byte remap and SDK MOVE_RESET addition. The memberwise Bezier trial restored the extent but worsened dispatch. Try a different lifetime around the 502 loop or 560 exit without undoing cases 416/417 and 427. [Upper ECL](knowledge/ecl-boss-eh.md) |
| `EclRunContext::ecl_run` `0x472030` | 7046/7046 bytes, 39/67 primary starts agree, switch mapping incomplete. ADD and EQ should own their pushes; NOT joins EQ's SETE. Preserve the typed stack operations and POINT_ROTATE while recovering the integer tails. [Lower ECL](knowledge/remapped-owner-scopes.md), [stack inputs](knowledge/ecl-stack-inputs.md) |
| `EnemyData::step_logic` `0x41c330` | 2195/2207 bytes. Recover the raw/selected/scaled damage register roles through the statistics branch. Moving `life_damage` or aliasing the recorded or bonus values did not help. [Boss damage](knowledge/camera-sky-and-boss-query-trials.md) |
| `EnemyDrop::eject_extra_drops` `0x41d700` | 497/500 matched. Origin X and scaled X use different registers; reversing the addition does not fix their allocation. [Drop inputs](knowledge/enemy-drop-offsets.md) |
| `AnmManager::reload_texture` `0x46c8b0` | 100/101 bytes. Preserve the post-`Release` reload; receiver and input allocation remain open. [ANM loader](knowledge/anm-loader-compiler-inputs.md) |
| `AnmManager::allocate_snapshot_vm` `0x46f720` | 227/235 matched. Target copies EAX to ECX before publishing the discriminator. Scalar-local and `AnmId *` controls did not fix it. [Snapshot discriminator](knowledge/anm-snapshot-discriminator.md) |
| `PauseMenu::take_snapshot` `0x43ef20` | 463/464 bytes. Frame, rectangles, and handle/source storage are recovered; inspect the texture-entry and source registers near `+0x144`. [Snapshot context](knowledge/pause-menu-compiler-context.md) |
| `TitleInf::do_title_screen` `0x44b5f0` | 3963/3964 matched. Only the first-show banner's return slot at `+0xa8` differs. Naming an initial result broke the reviewed switch mapping. [Title context](knowledge/title-menu-compiler-context.md#share-only-the-recreation-return-slot) |
| `StageInner::run_std` `0x40b3b0` | 3204/3204 bytes, unresolved EH linkage, and the second table's case starts are two bytes early. Keep the typed cursor and fractional clock input; inspect the timer and vector stores. [Stage linkage](knowledge/ending-initialize-compiler-context.md) |
| `Player::move` / `Player::on_tick_body` | 1228/1676 and 2980/4540 matched. Preserve the turn/idle shared tail and the recovered bullet geometry while recovering clock and box lifetimes. [Player geometry](knowledge/player-tick-geometry.md) |
| `PosVel::step` `0x403110` | 696/700 matched. The target loads the polar offset X before velocity X. Do not trade away the complete `EnemyData::step_interpolators` caller over a leaf improvement. [Motion context](knowledge/bullet-compiler-context.md#common-motion-arithmetic-controls) |

Pick a substantial owner and an independent leaf rather than repeating
neutral register trials. See the [roadmap](ROADMAP.md) for other leads.
The historical handoff records additional guard owners, including the
14,177-byte `AnmVm::run` and the exact ECL float getters and typed pops.
Check the relevant guards when changing their shared inputs.

## Build and compare

Use natural C/C++ and build incrementally. Compare complete affected owners
and known callers, including extents, relocations, switch mapping and EH
where relevant. Rebuild after restoring a rejected source trial. Existing
compiler-context workarounds are not a pattern to extend.

```sh
scripts/repo-python scripts/build.py
scripts/repo-python scripts/audit-reference.py \
    --address 0x43ef20 --address 0x43f0f0 --address 0x44a700 \
    --json .analysis/pause-followup.json
```

For a broader comparison, replay the retained address list against the
current candidate. This covers the historical handoff scope, not a
whole-project cold build or an acceptance submission.

```sh
scripts/repo-python scripts/audit-reference.py \
    $(cat .analysis/handoff-ready-20261214/addresses.txt) \
    --json .analysis/handoff-followup.json
```

Record useful positive and negative results in the relevant knowledge page
and make coherent local commits. Keep private evidence out of Git and push
only when requested.
