# TH16 reconstruction handoff

Updated 2026-12-13. Read [AGENTS.md](../AGENTS.md) first. The latest
retained game-source changes are `cbab09e` (ANM flag words) and `0788814`
(game-thread flags). The preceding `bb7be19` reduces the gather snapshot
copy from 164 to 151 bytes against 146, and `620ab2f` recovers the dialogue
flags and color array. There is no unfinished worktree edit to recover.

## Resume from the live build

Keep `build/reference-candidate/`. The final incremental replay in
`.analysis/gpt-web-20261213-r2/final.json` covers **331 selected owners**:
**291 exact, 33 incomplete, seven mismatch**. `final-scope.txt` combines
the affected ANM and game-thread scopes. Their complete normalized owner
reports and the entire `.text`, `.data` and `.reloc` sections reproduce
the retained checkpoints. The full ANM script interpreter (`0x45f980`,
14,177 bytes) remains locally exact. The preceding 111-owner report in
`.analysis/gpt-web-20261213/final.json` includes the exact 4,780-byte
dialogue interpreter and its 1,223-byte constructor. These are scoped local
results, not whole-inventory totals or Factory acceptance.

The current session's rejected source controls are retained under
`.analysis/gpt-web-20261213-r2/`. Sharing the first-show banner's return
slot with recreation reduces the title match to 3,930 bytes. The focus
vector scale makes Player move 1,716 bytes. The screen-copy manager
receiver gives 118 bytes but loses the target's register roles and frame.
The line-laser origin-X snapshot with the acceleration result local
produces 1,477 bytes. The shared vertex locals retain 2,097 bytes; the
Player options cursor/direct-copy and D3DVECTOR controls produce 495 and
485 bytes respectively. The shared arithmetic word with per-arm writes
produces a 7,126-byte lower interpreter: ADD reaches 135 bytes (target 134),
but SUB/MUL duplicate the tail. None of these trials is retained. Follow
the existing native lifetime and control-flow evidence before repeating
these source forms.

The older handoff reports and published chart are historical; some earlier
private diagnostic directories are not mounted in the current environment.

```sh
git status --short --branch
# If source inputs changed, rebuild incrementally before auditing.
/usr/bin/time -f 'elapsed %e s, peak RSS %M KiB' \
  nice -n 10 taskset -c 5,6 scripts/repo-python scripts/build.py
# Start with the owner being edited. Expand to its affected scope before retaining it.
nice -n 10 taskset -c 5 scripts/repo-python scripts/audit-reference.py \
  --address 0x442560 --json .analysis/player-focused.json
```

Use available CPUs on another host. Build, link and audit serially. Trial
scripts may restore source without restoring the linked PE; confirm the
receipt matches the source before interpreting any report. Do not alter
source merely to tidy compiler-context idioms: even equivalent expressions
have changed other owners under LTCG. Keep complete extents, relocations,
EH and reviewed switch mappings in scope. Push only if requested.

## Large owners to continue

| Owner | Verified frontier and next useful check |
| --- | --- |
| [`EnemyData::ecl_run_over_300`](knowledge/ecl-boss-eh.md#where-the-beams-planar-additions-merge), `0x41dcb0`, `src/EnemyEcl.cpp` | Both extents are 21,408 bytes; the frame, EH graph and all 702 selector bytes agree, but only 559 resolved dispatch entries do. Keep 560's near exit and the recovered 702/703/711/713 writeback spans. `ExtractBinaryFromPhi` factors the two 713 XY pairs. The branch-local SSE control with a scalar relative-X input preserves 556, but reverses 703's Y operands; it is not retained. Other leads: 308/339 return setup, 405's angle homes, and separating 536/623's late-merged float stores. |
| [`EclRunContext::ecl_run`](knowledge/remapped-owner-scopes.md#keep-the-notf-boolean-out-of-the-orand-exits), `0x472030`, `src/EclRunContext.cpp` | 7,042 of 7,046 bytes; all 94 remap bytes and 22 resolved entries agree. Preserve NOTF, interpolation, and the ring and rotation schedules. Restore ADD and EQ as the owners of their pushes, NOT's entry at EQ's `sete`, and the original SUB and BIT_AND branch widths. `.analysis/lower-ecl-integer-tail/` records why the inspected compiler merges fail. |
| [`Player::on_tick_body`](knowledge/player-tick-geometry.md), `0x442560`, `src/Player.cpp` | 2,980 of 4,540 bytes, five state entries and 122 linked fields verified. Preserve the 445-byte geometry span at `+0x8f5` and the 257-byte clock span (target `+0xf00`, candidate `+0xf01`). Scale-only controls recover the state clock's separate write but join the stage's instead. The final `.analysis/player-tick-axis-lifetimes/geometry.log` adds rejected vector controls; naming the scaled halfsizes restores the early loads but not the previously matched later span. |
| [`Player::move`](knowledge/player-tick-geometry.md#player-move-motion-and-return-handles-reuse-two-words), `0x441cf0`, `src/Player.cpp` | 1,036 of 1,676 bytes. Keep the eight-byte frame and verified timed-effect call. Continue focus setup, the X/Y scale stores and the right-turn/right-idle join together. `.analysis/player-move-effect-call/` holds the 69-owner scope, including the five verified ANM callees. |
| [`TitleInf::do_title_screen`](knowledge/title-menu-compiler-context.md#share-only-the-recreation-return-slot), `0x44b5f0`, `src/MainMenu.cpp` | 3,963 of 3,964 bytes, all three dispatches and 227 linked fields verified. Only the first-show `0x65` return slot differs at `+0xa8`. The older ratchet matches that offset but predates the newer layout, so `check-frontier.py` still rejects it; do not overwrite or waive the record. `.analysis/title-return-lifetimes/observer/` has the calibrated stack-color trace. |

The [roadmap](ROADMAP.md) links other subsystems including the Line laser EX
interpreter, player bullet aging, ANM loading and the sound queue. Use the
[knowledge index](knowledge/README.md) to avoid rerunning failed controls.
Dated `HANDOFF_*.md` files are historical. For archived payloads and the
private inputs that must remain in place, see [ARTIFACTS.md](ARTIFACTS.md).
