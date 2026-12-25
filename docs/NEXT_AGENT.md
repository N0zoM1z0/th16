# TH16 reconstruction handoff

Updated 2026-12-24. Start with [AGENTS.md](../AGENTS.md) and
[local artifacts](ARTIFACTS.md), then run `git status --short --branch` and
preserve incoming work. The goal is exact reconstruction of every annotated
owner. Use repository ID `th16` and provider `th16-ghidra`.

## State

A full local audit of the current build gives, for 1215 annotated candidates:

| Result | Owners |
| --- | --- |
| exact | 1122 |
| incomplete | 62 |
| mismatch | 31 |

Exact owners cover 330,159 of the 464,116 annotated bytes. The function
inventory has 1912 entries, so many owners are not annotated at all. These are
local measurements; the Factory accepted snapshot is inventory-only.

## Working conventions

- Commit coherent steps often, with a plain message: no prefix, no trailers,
  no mention of the authoring tool. Push only when the user asks.
- Take the large and difficult owners first, with their small related ones.
- Build incrementally. Do not run a clean build for routine iterations.
- Other reconstruction projects build on the same machine. Run one build at a
  time and watch CPU and memory.
- The user writes in Chinese; code, documents and commit messages are English.

## Build and compare

One build takes about 50 s on an idle machine and several minutes on a loaded
one. The audit takes about a minute and refuses to run if a source file, even
a comment, changed after the last build.

```sh
scripts/repo-python scripts/build.py
scripts/repo-python scripts/audit-reference.py        # .analysis/reference-audit.json
cp .analysis/reference-audit.json .analysis/baseline-audit.json   # before changes
python3 .analysis/diff-tools/cmp.py .analysis/baseline-audit.json \
    .analysis/reference-audit.json                    # GAIN / LOST per owner
```

For iterations, `.analysis/diff-tools/focus.py` compares the build with the
last accepted one and replays only the owners whose code changed; `--accept`
merges the result into the baseline. It does not see data-only changes, so run
the full audit and `cmp.py` at the end of a batch; nothing may be LOST.
`cmp.py` compares whatever report is on disk, so confirm that the build and
the audit succeeded first.

If each compile takes about 300 s while using no CPU, this prefix's Wine
server is stuck (seen once, on 2026-12-23). Stop the build, run
`./scripts/shared_runtime.py wineserver -- -k` and build again.

## Known check failures

`scripts/run-tests.py` passes 19 of 30 files. The failing ones are
`test-doc-links`, `test-eh-allocation`, `test-eh-array-constructor`,
`test-eh-member-constructor`, `test-eh-single-state`, `test-eh-terminate`,
`test-runtime-fmod`, `test-stage-time-identities`, `test-static-identities`,
`test-switch-ownership` and `test-vtable-identities`. The last two were checked
to fail the same way on the sources of commit `e342680`; the others were not
compared. `test-doc-links` fails because `AGENTS.md` names a Factory file by
absolute path.

`scripts/check-frontier.py` reports four regressions: `0x41d700`, `0x42bcf0`
(original extent changed), `0x441cf0` and `0x44b5f0`. Both results above were
reproduced on 2026-12-24. All four are also
reported on the sources of `e342680`. `config/frontiers.toml` was last updated
on 2026-12-13, and `--update` refuses while they remain.

## Local diff tools

These live in the ignored `.analysis/diff-tools/`, so a fresh clone does not
have them.

| Command | Use |
| --- | --- |
| `scripts/repo-python .analysis/diff-tools/td.py 0x40b3b0 [-c N] [-l] [--orig\|--cand]` | Symbol-normalized instruction diff of one owner; `-l` ignores registers and stack slots |
| `... td.py --rank .analysis/reference-audit.json` | Unmatched instruction count of every non-exact owner |
| `.analysis/diff-tools/try.sh 0x403ec0 0x404600` | Build, then one summary line per owner |
| `... focus.py [--save\|--accept]` | Replay only the owners that changed since the saved build |
| `... slots.py 0x41dcb0` | Map original stack slots to candidate slots |
| `... probe.py file.cpp symbol` | Small standalone `/GL` `/LTCG` probe |
| `... permute.py [--rounds N] [addr...]` | Sweep semantics-preserving rewrites of the non-exact owners |
| `... permhelp.py [rounds]` | The same sweep over inline helpers, scored per source file |
| `... operands.py [--apply] [--rounds N]` | `permute.py` swapping the two operands of one `+` or `*` |
| `... globalcopy.py`, `... ticks.py` | The same, dropping or adding a local copy of a global, and trying each `ZunTimer` tick spelling |
| `python3 .../variants.py spec.py addr...` | Try hand-written source variants one at a time; `spec.py` sets `VARIANTS = {name: [(file, old, new)]}` |
| `python3 .../prologue.py spec.py addr` | The same, also reporting whether the owner realigns its frame |
| `... standins.py [site...]` | Remove one alignment stand-in at a time, then build, audit and compare |
| `... portdead.py [name...]` | Add one of the reference's stand-ins at a time, then build, audit and compare |
| `.analysis/diff-tools/refbuild.sh` | Build the reference's sources with this toolchain in `.analysis/refbuild` |
| `... refcmp.py [addr] [-l]` | List the owners where that build is closer than ours, or diff one of them |

In the summary lines `strict` counts matching instructions and `loose` also
ignores registers and stack slots.

The sweeps rewrite files under `src/` while they run and restore them after
each round. Do not edit or commit meanwhile, and run `git checkout -- src`
if one is stopped. They only print candidates. Read every suggested swap
before applying it: the independence check misses calls through function
pointers and aliasing between a whole object and its members. Apply, then
rebuild and audit.

## What has worked

- [Declaration, swap and write order](knowledge/declaration-and-swap-order.md):
  took `collision_segment_intersection` to exact.
- [Component order and null returns](knowledge/vector-component-order.md):
  took `LaserInfiniteInf::on_tick` to exact.
- [Unused arguments and tail merges](knowledge/unused-arguments-and-tail-merges.md).
- Call form of `create_effect`. A direct call passes the callee's wish for an
  aligned stack to the caller; `create_effect_via_pointer`
  ([AnmManager.h](../src/AnmManager.h)) does not. Switching the menu states
  and four `GuiMsgVm::run` calls, with one stand-in in
  `TitleInf::set_substate`, gave the menu states their `ebp` frames and made
  `do_practice_stage_select` exact.
- Cursors in a loop. Indexed loops normalize to one induction-variable order
  whatever the source order; explicit pointer cursors keep the written order.
  This took `Gui::on_tick_body` to exact with a `tick_nested` timer spelling.
- A `ZunTimer` tick spelling can change `xmm` allocation at other tick sites of
  the same function, not only its own.
- Realigned frames. `DECOMP_DEAD_DOUBLE_2` restored the frame of
  `sht_on_tick_laser`. The same stand-in in `BombMarisaAInf::cancel_bullets`
  made its callee `cancel_rectangle_as_bomb` pad its frame and lose exactness,
  so check callees after adding one.
- A conditional expression passed to `wrap_angle` hoists `-pi` out of the wrap
  loops; an `if`/`else` into a local does not.
- A member that never uses `this` can be `static __stdcall` in the original
  (`SoundManager::stop_sound`): the caller does not load `ecx`.
- Local copies of `g_Player`. Where the original reloads a global after
  borrowing its register, read the global at each use
  (`repopulate_options`).
- Searching loops. An inline helper that indexes the array and returns, plus a
  counting-up update loop, brought `BombReimuAInf::on_tick` to 294 of 298.
- Declaring a vector before assigning a sum (`Float3 pos; pos = a + b;`)
  allocates differently from initializing it, and a local
  `AnmLoaded *anm` in each creation branch helped too (laser rectangle
  cancels). A sweep of 49 other declaration sites found nothing else.
- Writing work out in both arms instead of selecting a value and sharing it:
  the option focus offset in `repopulate_options`, and the copy of the
  preferred position in `Player::update_options`.
- Adding in two steps. `x = a * b; x += c * d;` keeps the sum in the first
  product's register, unlike `x = a * b + c * d`. It gained in `rotate_point`
  and in the `local_y` of the line laser's bomb rectangle. A partial sweep of
  the other sums of products (2026-12-24, one site per function, the first
  three to four of twelve rounds) found mostly losses; sites deeper in the
  large functions are untried.
- Dropping the forced keep-alive of one function (`HARNESS_CALLED`, or
  `NATURAL_LINK` with `DECOMP_NOINLINE`) once its callers hold it. It changes
  what LTCG knows about that callee, and so the code of callers that do not
  look related: `get_total_rotation` moved `draw_3d` from 360 to 406 strict,
  and `InterpFloat3::reset_timer` moved `run_std` from 615 to 624. To find
  such an entry, relink without a whole group of `/INCLUDE`s, score every
  owner, then bisect the group for each owner that gained (about nine links).
  On 2026-12-25 this covered the included functions that have direct call
  references; what remained after the two above was +1 or +2. Forcing all
  `HARNESS_CALLED` functions back loses many exact owners.
- Object link order changes a few decisions (`Bullet::run_ex` among them) but
  gained nothing tried: reversed order, and the order of the original's
  addresses. `/CGTHREADS` changes nothing.
- `permute.py`, `permhelp.py` and `operands.py` have each run over the current
  source. Their last rounds found no further gain that survived an audit.

## Alignment stand-ins

[decomp.h](../src/decomp.h) provides dead doubles that stand in for deleted
floating-point work; LTCG's stack alignment pass still weighs it. They are
needed: 13 of them were removed one at a time (before `set_substate` got its
own) and each removal lost 1 to 15 exact owners.

The pinned reference has about twice as many. `portdead.py` ports them one at
a time; so far none changed the exact count.

| Reference stand-in | Effect here |
| --- | --- |
| `out_of_line_interrupt`, `create_vm`, `setup_stage_hud`, `infinite_initialize` | None |
| `cancel_in_radius` | `0x431a70` grows from 109 to the original 119 bytes, not exact |
| `line_on_tick` | Makes `LaserLineInf::on_tick` worse |
| `line_initialize`, `stage_on_tick`, `sht_on_tick_laser`, `step_logic`, `infinite_on_tick`, `masked_effect`, `angle_multiply`, `bullets_on_tick` | Not measured |

## Closer in the reference

The reference also marks most of our non-exact owners `TODO`, but its build
is closer by a few instructions on `0x447fd0`, `0x403110`, `0x431a70`,
`0x459830` and `0x46c8b0`. `refcmp.py` lists them.

## Open owners

Counts are matching instructions out of the original's total.

| Owner | Bytes | strict / loose / total | Notes |
| --- | --- | --- | --- |
| `EnemyData::ecl_run_over_300` `0x41dcb0` | 21408 | 4166 / 4444 / 4562 | Largest. Frame size matches (0x478); stack slot mapping is many to many; opcode 443 still needs its `volatile`. [Upper ECL](knowledge/ecl-boss-eh.md) |
| `EclRunContext::ecl_run` `0x472030` | 7046 | 1527 / 1617 / 1807 | Switch layout and integer result tails; the float-interpolation loop's cursor sits on the offset field in the original (indexed and by-value forms do not move it). [Lower ECL](knowledge/remapped-owner-scopes.md), [stack inputs](knowledge/ecl-stack-inputs.md) |
| `Player::on_tick_body` `0x442560` | 4540 | 895 / 903 / 929 | Block order and registers |
| `TitleInf::do_title_screen` `0x44b5f0` | 3964 | 1059 / 1060 / 1102 | 3963 of 3964 bytes match: one return slot differs. Swept twice; [Title context](knowledge/title-menu-compiler-context.md) lists what was tried |
| `StageInner::run_std` `0x40b3b0` | 3204 | 625 / 626 / 677 | EH linkage, and the last tick: the original loads `current_f` then adds the speed and stores once after both branches. Two-step, local-base, local-step and hoisted-load spellings do not give it |
| `Gui::on_draw_2_body` `0x428e70` | 3187 | 476 / 575 / 593 | Slot order; the original keeps 620.0f in a slot. The last `season_level()` loop compares the threshold pointer with its end in the original, a counter in ours |
| `ItemManager::on_tick_body` `0x42f4e0` | 3100 | 588 / 594 / 641 | Where constants are reloaded. The other `pos += velocity` sites do not move with their spelling |
| `WinMain` `0x459830` | 2919 | 694 / 704 / 725 | [Startup trials](knowledge/winmain-loop-inputs.md) |
| `AnmManager::draw_3d` `0x467410` | 2280 | 406 / 555 / 603 | Frame alignment (below) |
| `PlayerInner::repopulate_options` `0x4440e0` | 2244 | 317 / 418 / 518 | The original's focus arms only choose a pointer (held in `eax` and on the stack) and share the additions; accessor, ternary and pointer forms do not give that. Frame 0x30 against 0x38 |
| `EnemyData::step_logic` `0x41c330` | 2207 | 489 / 528 / 534 | `damage` and `&life` sit in the other registers |
| `collision_test_rect_rect` `0x4049c0` | 2168 | 450 / 476 / 479 | The half-size slots of the first rectangle are swapped, and `xmm4`/`xmm5` trade places in the edge loop. Declaring `dx` before `dy` in `segments_cross` gives 453 but loses `0x403ec0` |
| `AnmVm::update_special_vertices` `0x4632f0` | 2101 | 290 / 403 / 516 | `this` in `edi`, `color_outer` in `esi`, vertex cursor in `ecx`. Color, loop and wrap spellings do not move it |
| `cancel_as_bomb_rectangle` `0x433860`, `0x435880` | 1968, 1922 | 231 and 287 of 451 and 419 | Register allocation throughout |
| `ReplayManager::save` `0x448400` | 2061 | 560 / 564 / 570 | The original reads `compressed_size` back through a fresh `replay->rpy_file`; reading it through `header` (applied) matches one more. Through `replay->rpy_file` ours takes one more stack slot and keeps `CloseHandle` in `edi` |
| `Player::move` `0x441cf0` | 1676 | 353 / 356 / 362 | After `LEFT_TO_IDLE` the original jumps past the second idle test; ours reloads the direction and tests again |
| `Bullet::on_tick` `0x411e70` | 1592 | 312 / 331 / 356 | The hit state now merges with state 5 entirely; the original keeps the hit state's own x multiply before joining |
| `StageInner::step_fog` `0x40c4a0` | 2156 | 512 / 520 / 522 | The `radius` and `radius_squared` spill slots are swapped; declaration positions do not change them |
| `TitleInf::do_character_select` `0x4502c0` | 2096 | 554 / 554 / 565 (the rest of the total is the jump table) | One difference: the script VM check writes a zero the original does not. Without that store ours builds `&anm_ids[script]` and allocates differently; see below |
| `SoundManager::update_sound_thread` `0x45e330` | 1428 | 366 / 367 / 379 | The queue loop's exit test uses the pan row pointer, the original's the count pointer |
| `TitleInf::do_replay_save` `0x453c10` | 1432 | 376 / 377 / 389 | A folded `last_replay_name` offset and one `[cursor + this]` |
| `BombReimuAInf::on_tick` `0x410de0` | 1145 | 294 / 298 / 298 | Only the frame-200 check reads the timer into `eax` instead of `edx` |
| `Stage::on_draw_03` `0x409f90` | 1144 | 271 / 271 / 274 | The original pops `operator new`'s argument together with `memset`'s |
| `InterpCameraSky::step` `0x40cd10` | 1623 | 395 / 405 / 408 | Ours places the finished block after the `end_time == 0` test |
| `Player::compute_damage_to_enemy` `0x445a30` | 774 | 112 / 186 / 216 | The original keeps `enemy_id` in `esi` and rereads `size`; ours the reverse. A hit-test helper, a local id, an indexed loop and an `if` form of the total do not change that. It also shares one `collision_test_circle_rect` call between two arms; a ternary or an arm-local result shares it too but scores 110 / 174, with or without those other forms |
| `LaserCurveInf::sum_rect_damage` `0x439d60` | 1410 | 266 / 316 / 341 | The original scales the boss sprite height before the width; declaration order alone does not move it |
| `GameThread::finish_stage_transition` `0x42dee0` | 623 | 165 / 166 / 166 | One SIB byte: base and index of the `bgm_unlocked` store. Index type, pointer, reference and declaration placements do not move it |
| `LaserLineInf::on_tick` `0x432f40` | 1473 | 339 / 356 / 356 | `xmm3` and `xmm4` swapped in the off-screen test |

`draw_string` `0x408650` (426 / 445 / 464), `anm_gather_effect_on_tick`
`0x405700` (412 / 437 / 460) and `render_sprite_2d` `0x465280`
(346 / 408 / 420) are also large; each has a `TODO` in the source.

`TitleInf::do_key_config` `0x44e930` matches 810 of 812 bytes: the original
loads the pressed word as a byte in the up and down tests.

Fifteen owners are within four instructions, among them
`draw_circle` `0x469640`, `setup_special_anms` `0x43d970`,
`allocate_snapshot_vm` `0x46f720`, `cancel_in_rectangle` `0x431950` and
`finish_stage_transition` `0x42dee0`. Most differ only in register choice and
carry a `TODO` in the source describing what was tried.

## Recurring blockers

- **Frame alignment.** Five open owners choose a different frame form.
  `cancel_bullets` `0x40fe80`, `Gui::update_score` and `on_tick_record`
  should realign and do not (a dead double in `update_score` gives the
  `and esp` form, not the original's `ebx` form); `draw_3d` and
  `draw_3d_vertex_strip` realign through `ebx` and should not. It follows from
  what LTCG knows about the callers' alignment.
  A prologue scan (2026-12-24) finds only these five owners with a different
  realignment form. `draw_3d` and `draw_3d_vertex_strip` have the original's
  call references (only from `draw_vm`), and keep the `ebx` form with their
  helpers, rotations and world copy removed, with a dead double in `draw_vm`,
  and without forced keep-alive on any of the three.
- **Switch loop tail.** `LaserLineInf::run_ex` and `ecl_run` place a shared
  loop tail after another case than we do.
- **Laser origin writes in `ecl_run_over_300`.** All four laser cases (the
  beam's helper included) share one original shape: `offset.y` is loaded
  before the branch, each branch writes `start_pos.z` itself, and the join
  writes `x` and `y` with `unpcklps`/`movq`. Ours writes `xy` first and merges
  the `z` copy. Summing into the origin and then clearing `z` (applied)
  brings the first arm closer but not the join. Direct member or `Float2`
  writes, a ternary, a shared helper and by-value returns do not reproduce it, in probes or in the full build.
- **Cached globals.** Passing a global as an inline parameter (including
  `this` of a member called on it) keeps it in a register; a helper that reads
  the global at each use does not. Reading `g_EnemyManager` or `g_Player` at
  the use instead of through a local can change a whole function's allocation.
- **Register-only differences** (`loose` equals the total). Operand order
  inside one expression is usually canonicalized; look at statement order,
  local lifetimes and inline helper boundaries instead.

## Character select, tried without the zero store

Matching the original needs `script` to stay in `edi`. Checking the script VM
with `get_vm_or_clear` does that, at the cost of one store. These leave the
store out and all give the other allocation (510 of 565): a non-clearing
reference or index helper, a by-value copy (allocates differently again),
`interrupt_and_clear` and `create_effect` members, a second or differently
spelled zero store, `create_effect_via_pointer`, and clearing inside the badge
helpers only.

Read the knowledge page and the source `TODO` of an owner before repeating
pointer, declaration-order or helper variants.
