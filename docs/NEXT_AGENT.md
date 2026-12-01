# TH16 next-agent handoff

Updated 2026-12-02. Current full local strict linked-owner audit
(`.analysis/current-scan.json`) against `build/reference-candidate/th16.exe`
(at commit `fcfb504` plus the 3 preserved dirty files) reports
**1,096 / 1,215 exact** (`95 incomplete`, `24 mismatch`). Local strict audits
do not constitute Factory acceptance: Factory acceptance remains
`not-submitted`, and the shared Factory accepted snapshot is inventory-only and
returns no Oracle results.

## Worktree and build state

- **Preserved pre-existing dirty files (do not revert, edit or stage)**:
  `src/Ecl.h`, `src/EclRunContext.cpp`, `src/Enemy.cpp`.
- **Untouched git stash**: `stash@{0}` ("Always inline AnmVm::show_tree_inline")
  is unrelated and remains untouched.
- **Retained incremental build**: `build/reference-candidate/` holds the current
  PE/MAP/PDB, `build-receipt.json` and incremental object/dependency graph
  matching `HEAD` plus the 3 preserved dirty files.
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
| `fcfb504` | `PopupManager::on_tick` | `0x449ea0` | 342 B | `previous = current; i32 cur = current;` switched both loops' induction bases to `&timer.current`; `popup_tick_nested` matched hoisted float regs and `&str->time` local matched both `addss` forms |
| `575399e` | `anm_masked_effect_on_switch` | `0x407900` | 336 B | Moved `D3DXVECTOR3(320, 240, 0)` loop into cases 7–10 (tail-merged by MSVC), matching load order and reverse `movq` stores |
| `fff60f4` | `collision_test_points_in_rect` | `0x403a90` | 661 B | Recovered exact coordinate expressions and branch/loop structure |
| `0243394` | `CSound::Unpause` | `0x471380` | 103 B | Recovered exact loop/buffer flag check and return flow |
| `9371059` | `InterpFloat2::step` & `step_radial_dist` | `0x463d40` / `0x425570` | 757 B each | Exact local match; currently uses a `volatile` cast on `a.x` in vector addition (cleanup candidate if a clean non-volatile C++ form is found) |
| `e47c261` | `AnmVm::world_pos` | `0x40e490` | 297 B | Exact local match; currently uses `volatile` casts on `y`/`z` in `anm_add_vec3_in_place` (cleanup candidate if a clean non-volatile C++ form is found) |
| `62aaa63` | `init_d3d` | `0x45b7d0` | 673 B | Recovered exact D3D device/adapter initialization flow |
| `65bee27` | `TitleInf::do_score_name_entry` (+ `do_player_data` aligned) | `0x4532f0` | 1,460 B | Replaced indirect/wrapper `create_effect` calls with direct `title_anm->create_effect(...)` |
| `eba3d99` | `StdObject::is_culled` | `0x40a7d0` | 1,111 B | Recovered exact projection/culling control flow and locals |
| `4475346` / `a4f1721` | `ZunAngle::operator-` | `0x403c40` | 142 B | Extracted shortest-difference scalar inputs into inline helper |

Earlier closures preserved in the tree include `TitleInf::load_spell_list`
(`2,286 B`), `AnmManager::setup_entry` (`734 B`), `AnmManager::load_texture_from_data`
(`459 B`), `collision_test_circle_rect` (`400 B`), Aya bomb start (`578 B`),
ANM script start (`365 B`), player circle collision (`258 B`), big-power pickup
(`373 B`), laser curve angle acceleration (`323 B`), infinite/straight laser
cancellation (`633 / 657 B`), replay destructor with EH (`416 B`),
decrypt/encrypt (`264 / 262 B`), file read (`444 B`), shake callback (`476 B`)
and `InterpInt3::step` (`926 B`).

## Highest-ROI next targets

1. **`Stage::on_draw_03` (`0x409f90`, `src/Stage.cpp`, `1,144 / 1,147 B`, delta `+3`)**:
   Every instruction across all 1,144 bytes already matches except `+022f..+0249`
   around `ScreenEffect::create_inline(SCREEN_EFFECT_FADE_IN, 30, 0, 0, 0, 10)`:
   candidate pops `operator new`'s argument immediately (`add esp, 4`) and spills
   `esi` before `and [esi+0x3c], -2` and `push 0x40, 0, esi`, whereas target
   defers the pop into `add esp, 0x10` after `memset` (and spills `esi` to
   `[esp+0x18]` after the pushes and `and`). Test non-`__forceinline` / constructor
   allocation forms without regressing other `create_inline` callers.
2. **`Player::tick_bullets` (`0x4456d0`, `src/Player.cpp`, `861 / 863 B`, delta `+2`)**:
   Applying the `ZunTimer` induction-base pattern (`timer->previous = timer->current;
   i32 cur = timer->current;` in a `__forceinline` helper) reaches `856 / 861 B`
   (`delta = +0`): every single instruction matches except two swapped stack
   slots (`i` at `[ebp-0x40]` vs target `[ebp-0x3c]`, `vm` at `[ebp-0x3c]` vs
   target `[ebp-0x40]`). Non-LTCG and `tick_in_place` already place `vm` at
   `-0x40` and `i` at `-0x3c`; check member-method vs local-lifetime ordering
   under LTCG.
3. **`PopupManager::on_draw` (`0x44a000`, `src/PopupManager.cpp`, `1,086 / 1,087 B`, delta `+1`)**:
   Moving `PopupString *s = strings;` before the fog check, writing `spacing` as
   `(s->time.current < 8) ? (8.0f / s->time.current_f) : 8.0f`, and ordering
   `v->sprite_size.x = ...;` before `v->flags_lo |= ANM_VM_SCALE_CHANGED;`
   matches the prologue, spacing computation and sprite-setup stores. Only
   `esi`/`edi` register coloring (`g_AnmManager` stealing a callee-saved reg
   from `0x3c - j*2`) remains.
4. **`Bullet::check_player_collision` (`0x4124b0`, `src/BulletManager.cpp`, 448 B)**:
   Only called within `src/BulletManager.cpp`, but currently lacks `HARNESS_CALLED`,
   so `/INCLUDE` forces `and esp, -8` (`460 B`). Adding `HARNESS_CALLED` drops
   alignment and brings it to `449 / 448 B` (`+1 B`), leaving only `goal` slot
   placement (`[ebp-0x10]` vs `[ebp-0xc]`), `g_game_speed * velocity.x` multiply
   operand order, and tail-return merging on `result == 1`.
5. **`TitleInf::do_player_data` (`0x452330`, `src/MainMenuStates.cpp`, `2,302 / 2,304 B`)**:
   Exact size and stack alignment; only 2 bytes differ in the auto-vectorized
   cheat-key OR loop (candidate loads `g_cheat_keys_pressed + 0x10` before
   `+ 0x00`, target loads `+ 0x00` first).
6. **`AnmManager::draw_3d_vertex_strip` (`0x467d00`, `src/AnmDraw.cpp`, 1,255 B)**
   and **`AnmManager::draw_3d` (`0x467410`, 2,280 B)**:
   Adding `HARNESS_CALLED` and `build_world_matrix`'s `D3DXMATRIX *world_mat`
   pattern to `draw_3d_vertex_strip` aligns almost the entire body, dropping
   `and esp, -16` to `EBX_ALIGN` (`and esp, -8`). Investigate why both `draw_3d`
   and `draw_3d_vertex_strip` still emit `EBX_ALIGN` when called only by
   `draw_vm` (`0x468490`, already 8-aligned), whereas `build_world_matrix`
   (`0x466f00`) emits no realignment (`mov [ebp-8], eax`).
7. **Other tight-delta / structural candidates**:
   - `AnmManager::render_sprite_2d` (`0x465280`, `src/AnmDraw.cpp`, `1,937 / 1,936 B`, `-1`)
   - `AnmManager::draw_billboard_fog` (`0x466820`, `src/AnmDraw.cpp`, `1,735 / 1,736 B`, `+1`)
   - `LaserLineInf::on_tick` (`0x432f40`, `src/Laser.cpp`, `1,473 / 1,475 B`, `+2`)
   - `sht_on_hit_laser` (`0x446870`, `src/PlayerShot.cpp`, `1,409 / 1,404 B`, `-5`):
     circle branch `ry * ry + rx * rx` vs `rx * rx + ry * ry`, `rx` reload
   - `AsciiInf::draw_string` (`0x408650`, `src/AsciiManager.cpp`, `2,128 B`, `+92`):
     direct `*p` reads, unfolded unsigned bounds checks, `addss` instead of `subss`
   - `anm_on_tick_fan` (`0x46a0b0`, `src/AnmRender.cpp`, `583 / 639 B`): 3 `addss` operand swaps
   - `BombReimuAInf::on_tick` (`0x410de0`, `937 / 1,145 B`) and `BombReimuAOrb::update` (`0x410550`, `959 / 1,148 B`)
   - Large structural owners: `ItemManager::on_tick_body` (`0x42f4e0`, `3,100 B`),
     `LaserInfiniteInf::cancel_as_bomb_rectangle` (`0x435880`, `1,922 B`),
     `Bullet::step_ex_08` (`0x4162d0`, `1,390 B`), `ReplayManager::save` (`0x448400`, `2,061 B`),
     `PlayerInner::repopulate_options` (`0x4440e0`, `2,244 B`),
     `Player::compute_damage_to_enemy` (`0x445a30`, `774 B`),
     `SoundBufferEntry::load` (`0x45e990`, `702 B`).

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
- **Menu / Pause / Ending frames**: see
  [pause-menu-compiler-context.md](knowledge/pause-menu-compiler-context.md),
  [title-menu-compiler-context.md](knowledge/title-menu-compiler-context.md),
  [ending-initialize-compiler-context.md](knowledge/ending-initialize-compiler-context.md).

## Reusable findings and verified pitfalls (do not repeat)

- **Reusable `ZunTimer` induction-base rule**: in loops ticking a `ZunTimer`,
  `ZunTimer::tick()` only accesses `current` twice while `speed()` accesses
  `speed_index` three times, so MSVC picks `&timer.speed_index` as the loop
  base. Writing `timer->previous = timer->current; i32 cur = timer->current;`
  gives `current` 3+ accesses while keeping `cur` in `eax`, switching the loop
  induction base to `&timer.current` (closed `PopupManager::on_tick` `0x449ea0`
  and brought `Player::tick_bullets` `0x4456d0` to `856 / 861 B`).
- **Do not add dead/dummy code or `volatile` hacks** (`DECOMP_DEAD_DOUBLE_*`,
  `decomp_want_aligned_stack()`, dummy locals, `volatile` casts) and never relax
  strict Oracle checks. Write natural C/C++. (Note: earlier commits `e47c261`
  and `9371059` used `volatile` operand-order casts; do not copy that pattern
  for new matches, and replace them when a natural C++ form is found.)
- **Removing `HARNESS_CALLED` from `EnemyManager::get_boss` (`0x417580`)** helps
  `LaserInfiniteInf::on_tick` (`0x4352f0`, 792/800 B) but regresses 4 exact
  functions in `src/Enemy.cpp` (`0x423810`, `0x423f80`, `0x424110`, `0x424c10`).
- **Replacing `title_anm->create_effect(0x61, ...)` with `create_effect(0x61)` in
  `TitleInf::on_tick` (`0x44af80`)** removes `and esp, -8` from `on_tick` (exact
  1,452 B size) but drops alignment in `do_key_config` (`0x44e930`), regressing
  `get_controller_state` (`0x401c30`) and `update_key_config_cursor` (`0x44f810`).
- **Pure commutative float swaps (`a + b` vs `b + a`)** are canonicalized by
  MSVC IR (confirmed on `PosVel::step` `0x403110` and `write_sprite_corners__without_rot`).
  Focus on genuine CFG, inlining, lifetime and stack-alignment causes instead.
- **Session dead ends not worth repeating unchanged**:
  - `PosVel::step` (`0x403110`, `696/700 B`): swapping `offset + velocity` in
    `POSVEL_MODE_CIRCLE` keeps `velocity.x + offset.x` and flips `POSVEL_MODE_WAVE`.
  - `AnmManager::draw_circle` (`0x469640`, `570/588 B`): stepping `angle` param
    fixes preheader hoist order but delays `addss xmm1, xmm5`; local `f32 a`
    gets early `addss` but loads `angle` before `xmm4`/`xmm3`.
  - `SoundManager::preload_bgm` (`0x45dc50`, `472/473 B`): switching `g_SoundManager.`
    to `this->` breaks LTCG constant-prop of `this` (`506 B`); separate arrays
    and `u32 slot` still emit `lea edi, [esi*4]`.
  - `GameThread::begin_stage` (`0x42dc50`, `649/648 B`): `-1 B` at `+00ef..+00f8`
    where candidate merges `add esp, 0xc; push ecx` into `add esp, 8`; `0`, `1`,
    globals, `= {}` and zero-init helpers all still merge it under LTCG.
  - `InterpStrange1::step` (`0x4258b0`, `1,113/1,232 B`): direct `initial`/`bezier_2`/`goal`
    updates match `CONSTANT_ACCEL` naturally, and `InterpMode m = methods_1d[i]`
    fixes `esi`/`edi` in non-LTCG, but LTCG still assigns `this` to `edi` (`1,245 B`).
- **Always run a full audit** (`scripts/repo-python scripts/audit-reference.py --json .analysis/current-scan.json`)
  after any cross-TU, header, `HARNESS_CALLED` or stack-alignment change, and
  audit all `// FUNCTION: TH16 0x...` in the modified TU before every commit.

## Workflow and storage

- Incremental build: `scripts/repo-python scripts/build.py` (without `--clean`,
  typically ~15–25 s).
- Focused audit: `scripts/repo-python scripts/audit-reference.py --address 0x... --json .analysis/<name>.json`.
- Full audit (~10 s): `scripts/repo-python scripts/audit-reference.py --json .analysis/current-scan.json`.
- Storage was cleaned on 2026-12-01 (1.47 GiB reclaimed) and topped off on
  2026-12-02 (6.50 MiB of temp JSONs, root `vc140.pdb` and bytecode caches
  removed; `.analysis/` ~56 MiB, `build/reference-candidate/` ~103 MiB intact).
  See [ARTIFACTS.md](ARTIFACTS.md).
