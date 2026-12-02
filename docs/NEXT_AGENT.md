# TH16 next-agent handoff

Updated 2026-12-02. The latest full baseline local strict linked-owner audit
(`.analysis/current-scan.json`) against `build/reference-candidate/th16.exe`
(at commit `98e4642` plus the 3 preserved dirty files) reports
**1,097 / 1,215 exact** (`93 incomplete`, `25 mismatch`; `110` non-exact outside
the 3 preserved dirty files and `8` inside them: 4 in `src/EclRunContext.cpp`,
4 in `src/Enemy.cpp`).

The newest local strict closure is `lzss_decompress` (`0x457f00`): all 469
bytes and four linked fields pass. `.analysis/lzss-final.json` checks all
eight LZSS owners and six callers, preserves all 12 preceding passes and adds
decompression. See
[the bit-result note](knowledge/lzss-bit-result-inputs.md).
The preceding `SoundBufferEntry::load` closure (`0x45e990`, 702 bytes,
37 fields) remains in `.analysis/sound-com-final.json` (27 related owners,
23 preceding passes preserved); see
[the loader note](knowledge/sound-buffer-load-inputs.md).
The texture-conversion closure remains in
`.analysis/texels-final.json` (18 owners, all 13 preceding passes preserved,
one new pass). The full baseline has not been replayed.

Focused checkpoints retain the following partial improvements. They
close no complete owner; their detailed findings remain in the linked notes.

| Work | Retained result | Focused evidence |
| --- | --- | --- |
| [Replay save](knowledge/replay-save-inputs.md) | 2,052 against 2,061 bytes; snapshot/chunk rereads, count arithmetic and main register/stack layout recovered; shared close call preserves all code bytes | `.analysis/replay-save-shared-close-final.json`: 85 owners, all 79 preceding passes preserved |
| [Piercing shot](knowledge/table-entry-scopes.md#piercing-source-inputs) | 34/39 bytes; complete extent and direct EAX damage return recovered | `.analysis/piercing-retained.json`: 62 owners, 53 preceding passes preserved |
| [Line laser tick](knowledge/line-tick-inputs.md) | 1,429/1,473 bytes; complete extent, VM scale tail and branch layout recovered | `.analysis/line-tick-retained.json`: 81 owners, 68 preceding passes preserved |
| [Text pixels](knowledge/text-alpha-inputs.md) | Color bleed: 933/954 bytes; alpha blur: 389/388 bytes, destination induction and mask spill recovered | `.analysis/text-blur-final.json`: 103 owners, all 86 preceding passes preserved |
| [Player](knowledge/player-bullet-age-compiler.md) / [ASCII](knowledge/ascii-position-compiler.md) | Bullet age writeback: 856/861 bytes; ASCII drawing: 2,204 against 2,128 bytes | `.analysis/reconstruction-focused.json`: 107 owners, 90 preceding passes preserved |
| [Dialogue](knowledge/dialogue-position-array-exact.md) | Raw-byte argument addressing recovers ADD at `GuiMsgVm::run +0x34c` | `.analysis/ui-followup-final.json`: 99 owners, 88 preceding passes preserved |
| [Item](knowledge/item-tick-inputs.md) | Tick: 3,132 against 3,100 bytes, with the target's `0x20`-byte frame | `.analysis/item-tick-retained.json`: 34 owners, 31 preceding passes preserved |
| [Collision](knowledge/collision-predicate-endpoints.md) | Segment: 863 against 860 bytes; line–rectangle: 704/947 bytes matched | `.analysis/collision-retained.json`: 152 owners, 122 preceding passes preserved |

Local strict audits do not constitute Factory acceptance:
Factory acceptance remains `not-submitted`, and the shared Factory accepted
snapshot is inventory-only and returns no Oracle results.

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
| `2f3e7b4` | `AnmManager::convert_texture` | `0x46c0d0` | 2,014 B | Byte channel writes, scoped left-neighbor inputs and cursor-first loop updates |
| `3b9b3df` | `Bullet::step_ex_08` | `0x4162d0` | 1,390 B | Recovered exact ex-08 movement/timer control flow and vector expressions |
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

Commit `98e4642` also lands four verified, zero-regression near-exact refinements
(no exact credit claimed): `SoundManager::update_sound_thread` (`0x45e330`,
`1,418 / 1,428 B`, exact size, `#pragma loop(no_vector)` removed),
`SoundBufferEntry::load` (`0x45e990`, `701 / 702 B`),
`Bullet::check_player_collision` (`0x4124b0`, `HARNESS_CALLED`, `449 / 448 B`),
`AnmManager::draw_3d_vertex_strip` (`0x467d00`, `HARNESS_CALLED`, `1,280 / 1,255 B`),
and `GuiMsgVm::run` (`0x42a1d0`, `4,780 / 4,780 B`, direct `create_effect` calls
and `tick_nested()`).

## Highest-ROI next targets

1. **`Stage::on_draw_03` (`0x409f90`, `src/Stage.cpp`, `1,144 / 1,147 B`, delta `+3`)**:
   Every instruction across all 1,144 bytes already matches except `+022f..+0249`
   around `ScreenEffect::create_inline(SCREEN_EFFECT_FADE_IN, 30, 0, 0, 0, 10)`:
   candidate pops `operator new`'s argument immediately (`add esp, 4`) and spills
   `esi` before `and [esi+0x3c], -2` and `push 0x40, 0, esi`, whereas target
   defers the pop into `add esp, 0x10` after `memset` (and spills `esi` to
   `[esp+0x18]` after the pushes and `and`). Note `Stage::start_exit` (`0x40c0d0`,
   exact) already defers `add esp, 0x10` with an `ebp`-indexed frame; `on_draw_03`
   uses an `esp`-indexed `and esp, -8` frame where the `mov [esp+8], esi` spill
   sits before the pushes. Expanding allocation, memset and initialization
   directly in this caller leaves the same 1,147-byte candidate; that control is
   restored. Test without regressing other `create_inline` callers.
2. **`Bullet::check_player_collision` (`0x4124b0`, `src/BulletManager.cpp`, `448 / 449 B`, delta `+1`)**:
   `HARNESS_CALLED` is now committed (`98e4642`), eliminating `and esp, -8` and
   matching `T+0000..T+0128` and `T+0185..T+01bd` 100% byte-for-byte. Only two
   items remain around `goal`: stack slot `[ebp-0x10]` vs candidate `[ebp-0xc]`,
   and `movaps xmm1, xmm0; mulss xmm1, [esi+0xc2c]` (`11 B`) vs candidate
   `movss xmm1, [esi+0xc2c]; mulss xmm1, xmm0` (`12 B`). Chaining
   `create_vm(...).find_or_clear()->set_pos_time(...)` evaluates args before
   `create_vm`, and a named `AnmId id` local breaks `ecx`/`eax` order.
3. **`SoundManager::update_sound_thread` (`0x45e330`, `src/SoundManager.cpp`, `1,418 / 1,428 B`, delta `+0`)**:
   Now exact size (`1,428 B`) with the natural `for` pan loop (`#pragma loop(no_vector)`
   removed). Only three tiny diffs remain: `+03c5` (`strcpy` SIB `[edx+esi-1]` vs
   `[esi+edx-1]`), `+04a1` (`queued_ids[i] = -1` scheduled before reading
   `queued_counts[i]`), and `+053d` (`cmp esi, ...` vs `cmp ecx, ...`). Note
   duplicating `queued_ids[i] = -1` into both branches changes register coloring
   (`1,424 B`). Capturing `queued_counts[i]` and using that local throughout
   the pan loop enables vectorization and grows the owner to 1,672 bytes.
   A manual byte-copy loop does not reproduce the intrinsic's induction form.
   These controls are restored.
4. **`GuiMsgVm::run` (`0x42a1d0`, `src/Gui.cpp`, `4,780 / 4,780 B`, delta `+0`)**:
   Raw-byte argument addressing now recovers `add ecx, 4` at `+034c`.
   Two floating sites remain: `+10af` (`entity_pos.x + pos.x` operand order)
   and `+111e` (`movaps+mulss` for `scale * pos.x`, +1 B shortening the
   pre-jump-table NOP from 3 B to 2 B). Scalar scaling helpers, a local X
   result and vector-copy/expression controls do not close the owner. See
   [the dialogue controls](knowledge/dialogue-position-array-exact.md#dialogue-argument-and-position-controls-2026-12-02).
5. **`Player::tick_bullets` (`0x4456d0`, `src/Player.cpp`, `856 / 861 B`, delta `+0`)**:
   The inline age helper now retains the target's induction base and complete
   timer sequence. Only the swapped counter/VM stack slots remain. Hoisted
   declarations, an unsigned counter, a bullet-parameter timer helper and an
   extracted off-screen helper do not recover the homes. See
   [the bullet-age note](knowledge/player-bullet-age-compiler.md).
6. **`PopupManager::on_draw` (`0x44a000`, `src/PopupManager.cpp`, `1,086 / 1,087 B`, delta `+1`)**:
   The earlier setup prescription is a historical trial lead. Fresh combined
   controls (string pointer before fog, ternary spacing, size before scale flag)
   produce 1,082 bytes and exchange outer string/player registers and stack homes.
   Moving the spacing declaration before the active test, naming the fade
   threshold and extracting digit rendering do not close the owner. All are
   restored. Re-establish the prefix and input lifetimes before allocation work.
7. **`TitleInf::do_player_data` (`0x452330`, `src/MainMenuStates.cpp`, `2,302 / 2,304 B`)**:
   Exact size and stack alignment; only 2 bytes differ in the auto-vectorized
   cheat-key OR loop (candidate loads `g_cheat_keys_pressed + 0x10` before
   `+ 0x00`, target loads `+ 0x00` first). Extracting the reduction into an
   inline helper leaves the same two differences; a pointer loop grows the
   owner to 2,356 bytes. Signed-input and paired-reduction controls also fail;
   see [the key reduction note](knowledge/title-menu-compiler-context.md#player-data-key-reduction-controls-2026-12-02).
8. **`_WinMain@16` (`0x459830`, `src/WinMain.cpp`, `2,919 B`)**:
   Reverted in `HEAD` to preserve exact synthetic EH sibling `0x45a3a0`
   (`??_GUpdateFuncRegistry`, 162 B), which failed its complete-PDB-owner EH
   check when `_WinMain@16` grew to `2,935 B`. Known clean improvements ready to
   re-apply once `T+06b4..T+0780` is closed to `2,919 B`: fix
   `hw->prev = hw->cur; hw->cur = input;`, remove `instance_copy`, and hoist
   `i32 width = g_resolution_x; i32 height = g_resolution_y;` before
   `SetWindowLongA` in the fullscreen branch — that matches `T+0000..T+06b4`
   (415 insns) and `T+0780..T+0b64` (222 insns) 100%, leaving only
   `T+06b4..T+0780` where candidate keeps `result` in `esi` instead of `ecx`
   (`+16 B`). Always audit `0x45a3a0` alongside `0x459830`.
9. **`AnmManager::draw_3d_vertex_strip` (`0x467d00`, `src/AnmDraw.cpp`, `1,255 / 1,280 B`, delta `+25`)**
   and **`AnmManager::draw_3d` (`0x467410`, `2,280 / 2,308 B`, delta `+28`)**:
   `HARNESS_CALLED` on `draw_3d_vertex_strip` is now committed (`98e4642`),
   dropping `and esp, -16` and `movaps` down to `EBX_ALIGN` (`sub esp, 0xd8`),
   matching `draw_3d`. Investigate why both still emit `EBX_ALIGN` when called
   only by `draw_vm` (`0x468490`, already 8-aligned), whereas `build_world_matrix`
   (`0x466f00`) emits no realignment.
10. **Other tight-delta / structural candidates**:
    - `Player::update_options` (`0x442380`, `src/Player.cpp`, `480 / 485 B`, `+5`):
      `__declspec(safebuffers)` cleanly drops the spurious `/GS` cookie (`485 -> 469 B`),
      `if (dx == 0 && dy == 0) { snap } else { add }` eliminates `goto place`, and
      target adds `inner.pos_subpixel.x + rel[focused].x` / `rel[focused].y + inner.pos_subpixel.y`;
      remaining gap is register coloring (`ebx = this`, `edi = option+0x60`, `esi` spilled to `[ebp+8]`).
    - `AnmManager::render_sprite_2d` (`0x465280`, `src/AnmDraw.cpp`, `1,937 / 1,936 B`, `-1`)
    - `AnmManager::draw_billboard_fog` (`0x466820`, `src/AnmDraw.cpp`, `1,735 / 1,736 B`, `+1`)
    - `LaserLineInf::on_tick` (`0x432f40`, `src/Laser.cpp`, `1,429 / 1,473 B` matched):
      the extent, branch layout, XMM5 zero and VM scale tail now agree. Remaining
      sites are the acceleration-call register, movement SSE inputs and
      offscreen coordinate/constant roles. See [the tick note](knowledge/line-tick-inputs.md).
    - `sht_on_hit_laser` (`0x446870`, `src/PlayerShot.cpp`, `1,409 / 1,404 B`, `-5`):
      circle branch `ry * ry + rx * rx` vs `rx * rx + ry * ry`, `rx` reload
    - `AsciiInf::draw_string` (`0x408650`, `src/AsciiManager.cpp`, `2,128 / 2,204 B`, `+76`):
      direct `*p` reads recover the receiver/frame; coordinate-delta arguments
      preserve negative multiplication and addition for shadow reversal.
      Scale setup, sprite dimensions and SSE allocation remain open. See
      [the ASCII note](knowledge/ascii-position-compiler.md).
    - `ItemManager::on_tick_body` (`0x42f4e0`, `src/Item.cpp`, `3,100 / 3,132 B`, `+32`):
      retained input/ABI and behavior fixes preserve all 31 related passes.
      Movement order, focused attraction continuation, PIV SIMD allocation,
      timer addition and call-site constant reloads remain open. See
      [the Item note](knowledge/item-tick-inputs.md).
    - `anm_on_tick_fan` (`0x46a0b0`, `src/AnmRender.cpp`, `583 / 639 B`): 3 `addss` operand swaps
    - `collision_segment_intersection` (`0x403ec0`, 863/860 candidate/target bytes)
      and `collision_line_rect` (`0x404600`, 704/947 matching bytes): direct
      rejection and endpoint inputs are retained; register and stack homes remain
      open. See [the collision note](knowledge/collision-predicate-endpoints.md).
    - `BombReimuAInf::on_tick` (`0x410de0`, 937/1,145 matching bytes) and
      `BombReimuAOrb::update` (`0x410550`, 959/1,148 matching bytes): both already
      have the correct complete extent. A frame-input helper leaves the same
      register and scheduling differences and is restored.
    - Large structural owners: `Gui::on_tick_body` (`0x427cf0`, `4,469 B`),
      `Player::on_tick_body` (`0x442560`, `4,540 B`),
      `LaserInfiniteInf::cancel_as_bomb_rectangle` (`0x435880`, `1,922 B`),
      `ReplayManager::save` (`0x448400`, `2,052 / 2,061 B`; see the replay-save note),
      `PlayerInner::repopulate_options` (`0x4440e0`, `2,244 B`),
      `Player::compute_damage_to_enemy` (`0x445a30`, `774 B`).

## Open deep-compiler frontiers

- **Left-aligned ANM text** (`0x46d990`, 255/281 bytes): the height receives
  EDI with priority 474; the initial font-argument region receives EAX with
  priority 179. The difference already exists at NColor. Four formatting
  controls preserve all 18 passes in the 22-owner scope and are restored.
  The calibrated font/blur observer covers 103 complete owners; follow the
  initial index and result lifetimes. See
  [the formatting input note](knowledge/anm-text-format-inputs.md).
- **Replay save** (`0x448400`, 2,052/2,061 bytes): remaining snapshot-read
  scheduling, two output-address SIBs and cached header writes are isolated.
  A calibrated C2 pair explains the header reload control: the compressed
  size's priority falls from 1,406 to 1,174, below CloseHandle's 1,188.
  CloseHandle takes EDI, giving a 2,069-byte body with different stack homes.
  Scalar-copy, count-type and shared-writer controls are restored. The shared
  `file_close()` call is retained with identical native code. Follow real
  compressed-length uses and value merges; see
  [the save input note](knowledge/replay-save-inputs.md).
- **Piercing damage** (`0x4474a0`, 34/39 bytes): the first
  `GoptSingleUseCopyProp` moves the index read after the player load.
  This keeps the source in ECX across the player load before NColor;
  the final native load order hides that overlap. Declaration, const-view,
  reader-helper, copy and mixed member/byte-address controls are restored.
  Follow the pass's substitution and move-safety decisions; see
  [the callback input note](knowledge/table-entry-scopes.md#compiler-input-lifetimes).
- **ANM loading**: a calibrated C2 observation gives the script total priority
  829 and the entry count 801 in `AnmLoaded::load` (`0x46cdd0`, 461/430 bytes).
  EDI therefore holds the script total instead of the target's entry count.
  Per-block observation attributes the 28-point gap to the script total's
  lifetime through VM allocation; count-loop contributions are equal.
  PreLower copy propagation and `GoptRemoveRedundantCmp` remove the first
  loading-loop null guard; initial optimization still retains it.
  Source controls, including a 486-byte common-result exit, are restored.
  Record the reused comparison's inputs before another source change.
  Fresh texture-reload controls also fail to recover its receiver lifetimes.
  See [the loader input note](knowledge/anm-loader-compiler-inputs.md).
- **`AnmVm::run` (`0x45f980`, 14,177 B)**: owns all 14,177 bytes and passes
  switch/583 field bindings (`14,142 / 14,177 B` match; 35 bytes differ).
  Preserve common ADD/MUL integer writeback (`43c2380`) and `AnmPolarSample`
  (`c29ca83`). Remaining sites: GameThread freeze branch, MUL constant reload
  schedule, random-radius SSE conflict (`Range` prio 5646 takes `XMM0` ahead of
  `Radius` prio 5644 in `XMM1`), `SCROLL_MODE` V-address merge, and `FSET_RAND`
  back edge (`0x220` vs `0x21a`). The last freeze guard already has its
  final equality sense and shared false target at InitialOpts entry, and
  retains both through Lower. Return/arm-order controls are restored; see
  [the freeze trace](knowledge/interpreter-and-laser-complete-owner-trials.md#freeze-branch-formation-2026-12-02)
  and [radial allocation](knowledge/interpreter-and-laser-complete-owner-trials.md#current-radial-sse-allocation).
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
  Fresh `world_pos` controls remain 289/297 bytes: scalar helpers for both
  components or a by-value parent vector leave Y reversed; removing only Z's
  volatile access instead reverses Z. The input definitions interact, so a
  component that matches in one control is not independently removable.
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
  - `HARNESS_CALLED` probes already verified: adding `HARNESS_CALLED` has no
    effect on `Gui::update_season_gauge` (`0x42c600`), `PlayerInner::repopulate_options`
    (`0x4440e0`), `TitleInf::on_tick` (`0x44af80`), `TitleInf::do_key_config`
    (`0x44e930`), `TitleInf::do_practice_stage_select` (`0x450ef0`), or
    `BulletManager::destroy_all` (`0x411b70`), and converts `AnmManager::preload_anm`
    (`0x46d020`) to `__fastcall` (`145 B -> 125 B`).
  - `_WinMain@16` (`0x459830`): `run_game_frame()` helper, ternary, `i32 r` temp,
    and `if (result == 0) { ... continue; } break;` all keep `result` in `esi`
    (`2,935 B`); per-branch `if (result != 0) break;` / `goto frame_exit;` fixes
    `result` to `ecx` and merges `T+0778` but lets `ShowCursor` beat `PeekMessageA`
    for `edi` (`2,903 B`).
- Compare complete affected owners and all annotated owners in each modified TU
  before committing. For shared headers, `HARNESS_CALLED` or alignment changes,
  include known affected callers and consumers; widen the scope when dependencies
  cannot be bounded. Follow the Factory lightweight workflow rather than making
  a full audit or cold build a routine gate.

## Workflow and storage

- Incremental build: `scripts/repo-python scripts/build.py` (without `--clean`,
  typically ~15–25 s).
- Focused audit: `scripts/repo-python scripts/audit-reference.py --address 0x... --json .analysis/<name>.json`
  (repeat `--address` once per address).
- Full audit (~10 s): `scripts/repo-python scripts/audit-reference.py --json .analysis/current-scan.json`.
- Storage was cleaned on 2026-12-01 (1.47 GiB reclaimed) and on 2026-12-02
  (second pass reclaimed 38.44 MiB / 102 temp workspace files plus 1.40 MiB / 64
  scratch probe files; `.analysis/` ~56 MiB, `build/reference-candidate/` ~103 MiB
  intact). See [ARTIFACTS.md](ARTIFACTS.md).
