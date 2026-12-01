# TH16 next-agent handoff

Updated 2026-12-01. Current local strict linked-owner audit (`.analysis/current-scan.json`)
against `build/reference-candidate/th16.exe` reports **1,088 / 1,215 exact**
(`98 incomplete`, `29 mismatch`). Local strict audits do not constitute Factory
acceptance: Factory acceptance remains `not-submitted`, and the shared Factory
accepted snapshot is inventory-only and returns no Oracle results.

## Worktree and build state

- **Preserved pre-existing dirty files (do not revert, edit or stage)**:
  `src/Ecl.h`, `src/EclRunContext.cpp`, `src/Enemy.cpp`.
- **Untouched git stash**: `stash@{0}` ("Always inline AnmVm::show_tree_inline")
  is unrelated and remains untouched.
- **Retained incremental build**: `build/reference-candidate/` holds the current
  PE/MAP/PDB, `build-receipt.json` and incremental object/dependency graph
  matching the current worktree (including the 3 preserved dirty files).
- **Latest full local scan**: `.analysis/current-scan.json` (1,215 annotated
  candidates). `config/reference-functions.csv` and `.analysis/reference-audit.json`
  are older snapshots, not current totals.
- Read [AGENTS.md](../AGENTS.md), [ARTIFACTS.md](ARTIFACTS.md) and the relevant
  [knowledge notes](knowledge/) before editing. Follow the active user's commit
  message prefix and push `main` only when explicitly requested. Detailed earlier
  chronologies remain in [HANDOFF_20261201.md](HANDOFF_20261201.md) and
  [HANDOFF_20261119.md](HANDOFF_20261119.md); [ROADMAP.md](ROADMAP.md) tracks
  broader subsystem notes.

## Recent committed exact closures

These passed local strict linked-owner comparison over their complete affected
scopes (not Factory acceptance):

| Commit | Function | Address | Size | Key recovery |
| --- | --- | --- | ---: | --- |
| `65bee27` | `TitleInf::do_score_name_entry` (+ `do_player_data` aligned) | `0x4532f0` | 1,460 B | Replaced indirect/wrapper `create_effect` calls with direct `title_anm->create_effect(...)` |
| `eba3d99` | `StdObject::is_culled` | `0x40a7d0` | 1,111 B | Recovered exact projection/culling control flow and locals |
| `4475346` / `a4f1721` | `ZunAngle::operator-` | `0x403c40` | 142 B | Extracted shortest-difference scalar inputs into inline helper |
| `87d2583` | `TitleInf::load_spell_list` | `0x4560b0` | 2,286 B | Recovered exact loop/text setup and local lifetimes |
| `d21374c` | `AnmManager::setup_entry` | `0x46d3b0` | 734 B | Recovered exact entry setup flow and locals |
| `a980540` | `AnmManager::load_texture_from_data` | `0x46cb60` | 459 B | Recovered exact texture creation path and cleanup |
| `3c9bef2` | `collision_test_circle_rect` | `0x403d30` | 400 B | Recovered exact rotated circle-rect math and `Float3` offset |

Earlier closures preserved in the tree include Aya bomb start (`578 B`), ANM
script start (`365 B`), player circle collision (`258 B`), big-power pickup
(`373 B`), laser curve angle acceleration (`323 B`), infinite/straight laser
cancellation (`633 / 657 B`), replay destructor with EH (`416 B`),
decrypt/encrypt (`264 / 262 B`), file read (`444 B`), shake callback (`476 B`)
and `InterpInt3::step` (`926 B`).

## Highest-ROI next targets

1. **`Bullet::check_player_collision` (`0x4124b0`, `src/BulletManager.cpp`, 448 B)**:
   Only called within `src/BulletManager.cpp`, but currently lacks `HARNESS_CALLED`,
   so `/INCLUDE` forces `and esp, -8` (`460 B`). Adding `HARNESS_CALLED` drops
   alignment and brings it to `449 / 448 B` (`+1 B`), leaving only `goal` slot
   placement (`[ebp-0x10]` vs `[ebp-0xc]`), `g_game_speed * velocity.x` multiply
   operand order, and tail-return merging on `result == 1`.
2. **`TitleInf::do_player_data` (`0x452330`, `src/MainMenuStates.cpp`, 2,304 B)**:
   Already exact size (`2,304 / 2,304 B`) and exact stack alignment after `65bee27`;
   only 2 bytes differ in the auto-vectorized cheat-key OR loop (candidate loads
   `g_cheat_keys_pressed + 0x10` before `+ 0x00`, target loads `+ 0x00` first).
3. **`AnmManager::draw_3d_vertex_strip` (`0x467d00`, `src/AnmDraw.cpp`, 1,255 B)**
   and **`AnmManager::draw_3d` (`0x467410`, 2,280 B)**:
   Adding `HARNESS_CALLED` and `build_world_matrix`'s `D3DXMATRIX *world_mat`
   pattern to `draw_3d_vertex_strip` aligns almost the entire body, dropping
   `and esp, -16` to `EBX_ALIGN` (`and esp, -8`). Investigate why both `draw_3d`
   and `draw_3d_vertex_strip` still emit `EBX_ALIGN` when called only by
   `draw_vm` (`0x468490`, already 8-aligned), whereas `build_world_matrix`
   (`0x466f00`) emits no realignment (`mov [ebp-8], eax`).
4. **`sht_on_hit_laser` (`0x446870`, `src/PlayerShot.cpp`, 1,409 B, delta `-5`)**:
   Clear structural differences in the circle branch (`ry * ry + rx * rx` vs
   `rx * rx + ry * ry`, and `rx` reloaded after `sqrtf` and at the branch merge).
5. **`AsciiInf::draw_string` (`0x408650`, `src/AsciiManager.cpp`, 2,128 B, delta `+92`)**:
   Target reads `*p` directly rather than caching `char c = *p`, emits unsigned
   unfolded bounds checks on `'a'..'z'`/`'A'..'Z'`, and emits `addss` (never
   `subss`) across all alignment and shadow-offset updates.
6. **Other large structural candidates**:
   - `ItemManager::on_tick_body` (`0x42f4e0`, `src/Item.cpp`, `3,100 B`)
   - `LaserInfiniteInf::cancel_as_bomb_rectangle` (`0x435880`, `src/LaserInfinite.cpp`, `1,922 B`)
   - `Bullet::step_ex_08` (`0x4162d0`, `src/BulletManager.cpp`, `1,390 B`)
   - `ReplayManager::save` (`0x448400`, `src/ReplayManager.cpp`, `2,061 B`)
   - `PlayerInner::repopulate_options` (`0x4440e0`, `src/Player.cpp`, `2,244 B`)
   - `Player::compute_damage_to_enemy` (`0x445a30`, `src/Player.cpp`, `774 B`)
   - `SoundBufferEntry::load` (`0x45e990`, `src/SoundManager.cpp`, `702 B`)
   - `init_d3d` (`0x45b7d0`, `src/WinMain.cpp`, `673 B`)

## Open deep-compiler frontiers

- **`AnmVm::run` (`0x45f980`, 14,177 B)**: owns all 14,177 bytes and passes
  switch/583 field bindings (`14,142 / 14,177 B` match; 35 bytes differ).
  Preserve common ADD/MUL integer writeback (`43c2380`) and `AnmPolarSample`
  (`c29ca83`). Remaining sites: GameThread freeze branch, MUL constant reload
  schedule, random-radius SSE conflict (`Range` prio 5646 takes `XMM0` ahead of
  `Radius` prio 5644 in `XMM1`), `SCROLL_MODE` V-address merge, and `FSET_RAND`
  back edge (`0x220` vs `0x21a`). See
  [interpreter-and-laser-complete-owner-trials.md](knowledge/interpreter-and-laser-complete-owner-trials.md#current-radial-sse-allocation).
- **ECL boss (`EnemyData::ecl_run_over_300`, `0x41dcb0`)**: committed
  branch-local opcode-601 vectors (`ef65dfc`), `21,424 / 21,408 B`, EH3 and
  switch gates pass. See [ecl-boss-eh.md](knowledge/ecl-boss-eh.md).
- **Paired 2D interpolators (`0x425570` / `0x463d40`, 757 B)**: `747 / 757 B`;
  acceleration X operand order remains open. See
  [float2-interpolator-compiler-context.md](knowledge/float2-interpolator-compiler-context.md).
- **Menu / Pause / Ending frames**: see
  [pause-menu-compiler-context.md](knowledge/pause-menu-compiler-context.md),
  [title-menu-compiler-context.md](knowledge/title-menu-compiler-context.md),
  [ending-initialize-compiler-context.md](knowledge/ending-initialize-compiler-context.md).

## Verified pitfalls (do not repeat)

- **Do not add dead/dummy code** (`DECOMP_DEAD_DOUBLE_*`, `decomp_want_aligned_stack()`,
  dummy locals) and never relax strict Oracle checks. Write natural C/C++.
- **Removing `HARNESS_CALLED` from `EnemyManager::get_boss` (`0x417580`)** helps
  `LaserInfiniteInf::on_tick` (`0x4352f0`, 792/800 B) but regresses 4 exact
  functions in `src/Enemy.cpp` (`0x423810`, `0x423f80`, `0x424110`, `0x424c10`).
- **Replacing `title_anm->create_effect(0x61, ...)` with `create_effect(0x61)` in
  `TitleInf::on_tick` (`0x44af80`)** removes `and esp, -8` from `on_tick` (exact
  1,452 B size) but drops alignment in `do_key_config` (`0x44e930`), regressing
  `get_controller_state` (`0x401c30`) and `update_key_config_cursor` (`0x44f810`).
- **Pure commutative float swaps (`a + b` vs `b + a`)** are canonicalized by
  MSVC IR (confirmed on `write_sprite_corners__without_rot`, `CSound::Unpause`,
  `collision_test_points_in_rect`, `InterpFloat2`). Focus on genuine CFG,
  inlining, lifetime and stack-alignment causes instead.
- **Always run a full audit** (`scripts/repo-python scripts/audit-reference.py --json .analysis/current-scan.json`)
  after any cross-TU, header, `HARNESS_CALLED` or stack-alignment change, and
  audit all `// FUNCTION: TH16 0x...` in the modified TU before every commit.

## Workflow and storage

- Incremental build: `scripts/repo-python scripts/build.py` (without `--clean`,
  typically ~15–25 s).
- Focused audit: `scripts/repo-python scripts/audit-reference.py --address 0x... --json .analysis/<name>.json`.
- Full audit (~10 s): `scripts/repo-python scripts/audit-reference.py --json .analysis/current-scan.json`.
- Storage was cleaned on 2026-12-01 (second pass, reclaiming `1.47 GiB`,
  `.analysis/` down to ~53 MiB). See [ARTIFACTS.md](ARTIFACTS.md) for retained
  inputs and deletion manifest `.analysis/cleanup-20261201b.txt.gz`.
