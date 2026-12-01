# TH16 next-agent handoff

Updated 2026-12-01. Latest source work closes Aya bomb start, ANM script start,
player circle collision and the big-power pickup. World-position and common-motion circle inputs remain open.
Recent source work covers shake timers, replay callbacks, file reading, crypt
and laser motion/cancellation below.
The last broad local audit (`.analysis/reference-audit.json`, 2026-11-28) gives **1,069 exact,
112 incomplete, 34 mismatch** of 1,215 annotated owners. The focused boss,
Laser, crypt and file-read audits below are incremental; no full cold replay was run. Factory
acceptance remains `not-submitted`; the shared accepted snapshot is inventory-only.

## Resume safely

- Read [AGENTS.md](../AGENTS.md), [ROADMAP.md](ROADMAP.md) and the relevant
  knowledge note. Commit locally with your agent's own prefix; push only when
  the user asks.
- `src/EnemyEcl.cpp` now retains the branch-local `D3DXVECTOR3` assignments
  in `ET_ON` (`ef65dfc`). The complete boss candidate is 21,424 / 21,408 bytes;
  EH3 and switch mapping pass, but the owner remains incomplete. Opcode 601 is
  244 / 231 bytes (46 / 44 instructions, 0.87 sequence ratio); 30 switch
  groups differ with weighted score 155.8. See
  [the ET_ON/EH context](knowledge/ecl-boss-eh.md). The earlier `a4e853e`
  offset-Y/memberwise extent experiment failed the EH parent and is superseded.
- `BombAyaAInf::begin` (`0x40e780`) now passes all 578 bytes and 23 bound
  fields locally. Capture the actual primary ANM receiver after sound and
  before staging creation arguments. This recovers both pointer registers
  and the sound-ID push. All 121 earlier passes survive across the 128-owner
  Bomb/ScreenEffect/SoundManager/AnmLoaded scope. See
  [the Aya input note](knowledge/aya-bomb-start-inputs.md).
- `AnmLoaded::set_vm_script` (`0x45f160`) now passes all 365 bytes and
  three linked fields locally. The private `run_first_script_frame` helper
  owns VM execution, the start count and freeze transfer, recovering the
  target's entry/exit padding. All 104 earlier passes survive across the
  124-owner AnmLoaded/BulletManager/Laser scope. The 14,177-byte run provider
  is unchanged and retains its switch refusal. See
  [the script-start note](knowledge/anm-script-start-inputs.md).
- `LaserManager::allocate_new_laser` (`0x431760`) remains 248 / 252 bytes.
  The natural duplicated case tails are retained; an explicit common-tail
  control did not restore the target prologue. A v141 C2 StackPack trace shows
  four branch temporaries coalescing into the dead `kind` argument slot, but
  does not explain the target's `push ecx`. Continue from
  [the Laser StackPack note](knowledge/laser-allocate-new-laser-compiler-context.md).
  Do not add a dummy local to manufacture the missing stack slot.
- `LaserCurveInf::step_ex_angle_accel` (`0x439460`) now passes the local strict
  comparison: 323 bytes and ten bound linked fields. Read radial growth through
  `transform_states.angular_acceleration.length_delta`, an actual fixed-slot
  member; the generic `st` view lost offset precision before address folding.
  The union's `state_array` wrapper preserves default initialization and the
  exact 138-byte base constructor. All 309 preceding header-consumer passes
  survive across 361 compared owners. Evidence: `final-member.json` under
  `.analysis/laser-curve-motion/` and
  [the angle-acceleration note](knowledge/laser-curve-angle-accel.md).
- `LaserInfiniteInf::cancel` (`0x436c70`) now passes all 633 bytes and 14
  bound linked fields locally. It uses ordinary vector assignment and real
  ANM-file receivers in the three effect branches. All 66 preceding Laser
  passes survive in the 81-owner replay (`effect-receivers.json` under
  `.analysis/laser-cancel-motion/`). The read-only baseline observations locate
  the X operand reversal before `PreLower`, after earlier canonical returns
  retained scalar-first order. The adjacent rectangle manager still differs
  in frame reservation/alignment. See
  [the cancellation layout note](knowledge/laser-cancel-layout.md).
- `LaserLineInf::cancel` (`0x434cd0`) now passes all 657 bytes and 21 bound
  linked fields locally. Preserve whole-vector doubling (`step += step`) and
  the actual script input locals in all three effect branches. Together they
  recover the `0x4c` frame, Y reload and first-point X schedule. All 67 preceding
  Laser passes survive; the final 81-owner replay has 68 local passes. Earlier
  668-byte allocator observations and the 657-byte mismatch are historical
  controls. Evidence: `.analysis/laser-line-cancel/all-script-final.json` and
  [the cancellation layout note](knowledge/laser-cancel-layout.md).
- `LaserInfiniteInf::run_ex` (`0x436fd0`) remains 188/195 bytes. A matched
  89-owner NColor link assigns type to EAX at priority 760 and the instruction
  pointer to EDX at 748. Pointer gains 32 benefit points but incurs 44 more
  live-cost points. Cursor accessor, readiness and argument-reference
  controls reproduce the baseline and are restored. A second matched link
  confirms both retain EAX in the candidate vector: type takes it first,
  overlapping the pointer's 15–40 range despite its EAX preference. Early
  argument capture and an `if` chain change the extent; the blend bitfield
  is neutral. Follow [the instruction note](knowledge/infinite-laser-ex-inputs.md)
  before further lifetime controls.
- `TextHelper::blur_alpha` (`0x458af0`) remains 366/388 bytes in a fresh
  15-owner scope with thirteen passes. Separate pixel components, a real
  row-copy helper, alpha bitfield writes and neighbour bitfield reads all
  reproduce the complete baseline. Member receiver inputs give 376 bytes
  and regress `draw_text`; all controls are restored. Follow destination
  allocation and mask hoisting in [the text alpha note](knowledge/text-alpha-inputs.md).
- `EnemyDrop::eject_extra_drops` (`0x41d700`) has a fresh complete baseline
  of 497/500 bytes. Only origin-X / scaled-X XMM roles differ. Removing its
  volatile distance read changes scheduling and gives 455/500. A validated
  NColor trace gives scaled X priority 203/XMM0 and origin X 199/XMM1;
  the single-block point spans explain the gap. A later origin read fixes
  those roles but changes scheduling (463/500). Scalar helpers, origin-field
  capture and XY-input controls do not close the owner and are restored. Follow
  [the offset evidence](knowledge/enemy-drop-offsets.md) before further trials.
- `Player::check_hit_circle` (`0x4439e0`) now passes all 258 bytes and six
  bound fields locally. Keep the two real projected XY input points in
  `circle_displacement`, including the player's Y-first capture, before the
  returned vector subtraction. Direct component differences recover the
  registers but still read X too early. The final 142-owner comparison
  preserves all 123 earlier passes and adds this collision check. See
  [the XY projection note](knowledge/player-context-trials.md#xy-projection-closes-circle-collision-2026-12-01).
- `ZunAngle::operator-` (`0x405390`) remains 130/142 bytes. Its validated
  184-owner NColor link gives the other angle priority 576/XMM3 and PI
  517/XMM4; the 59-point gap includes PI's 51-point live cost. Scalar helper
  and direct-field controls reproduce the baseline. Branch-result and
  per-branch-wrap controls fail the extent; the latter also regresses the
  interpolation caller. All are restored. See
  [the shortest-angle note](knowledge/bullet-compiler-context.md#shortest-angle-value-controls-2026-12-01).
- `EnemyManager::kill_all_in_group` (`0x41da30`) remains 301/305 bytes.
  A read-only NColor link reproduces 69 complete related owners: enemy gets
  EDI at priority 1996, node gets ECX at 1194. The next snapshot already comes
  before the entry load at NColor return; PreEncode later reverses them.
  Ordinary/ordered next, cursor, live-node and owner-helper controls fail and
  are restored. Follow the node's register regions and preferences in
  [the grouped-deletion note](knowledge/enemy-group-allocation.md).
- `AnmManager::allocate_snapshot_vm` (`0x46f720`) has a fresh 227/235-byte
  baseline, differing only in the discriminator copy/store schedule. Local
  discriminator controls fail the extent; increment-plus-mask is neutral. See
  [the snapshot note](knowledge/anm-snapshot-discriminator.md).
- Rectangle helpers remain 835/843 and 863/869 bytes. Their baseline x87
  homes already agree; the target caches negative half while using positive
  half from memory. Scalar, typed-corner, half-expression and closing-copy
  controls did not close either owner and are restored. Preserve the five
  passing primitive owners and read
  [the corner context](knowledge/rectangle-corner-context.md) before repeating
  these controls. The final focused report is
  `.analysis/rectangle-corners/restored.json`.
- `zun_decrypt` (`0x402220`, 264 bytes) and `zun_encrypt` (`0x402330`, 262)
  now pass locally, with three bound fields each. Preserve the used volatile
  block cursor, the independent end pointer, and the separate remainder input
  selected through the less-than branch. Encryption initializes its input
  cursor before the null guard. All 52 preceding passes survive across the
  58-owner Crypt/caller scope; see `.analysis/crypt-tail/exact-final.json` and
  [the cursor context](knowledge/crypt-cursor-context.md). The earlier extent
  checkpoint and scalar compiler trace explain the missing end home and
  zero-default selection; their mismatches are superseded.
- `file_read_all` (`0x402440`) now passes all 444 bytes and 35 bound fields
  locally. Keep ordinary pointer inputs, the cached archive-size value and
  shared success return after the branch-specific lock releases. Remove both
  earlier volatile-home qualifiers. All ten FileSystem/Crypt/leave-helper
  owners pass in `.analysis/file-read-cursors/exact-final.json`. Two read-only
  observations explain the superseded 396-byte-match checkpoint: the path's
  944 priority is 952 use benefits minus eight live costs, while basename's
  912 is 944 minus 32. The gap is not an extra read. See
  [the input-lifetime context](knowledge/file-read-cursor-context.md) for the
  complete controls and priority construction.
- `ScreenEffect::on_tick_shake` (`0x45cd30`) now passes its complete 476-byte
  owner and 28 bound fields locally. Keep the timer's per-branch writeback
  and use its returned integer frame for the expiry comparison. This recovers
  the speed lookup, timer arithmetic and ESI save together. All nineteen
  preceding ScreenEffect passes survive across twenty compared owners.
  A wrapper around the existing `tick_goto()` returning `timer.current`
  remains 472/476; retain both branch writeback and the returned local.
  Evidence is `.analysis/shake-frame-input/final-restored.json`; see
  [the timer result note](knowledge/timing-literal-identities.md#shake-timer-result-input-2026-11-30).
- Effect creators remain open: world `0x418af0` is 161/171 bytes matched;
  UI `0x418ba0` is 175/180 bytes in extent. The last five callback copies use
  EAX rather than the target's ECX. A read-only C2 control reproduces all
  eleven source owners and locates that choice in NColor. Naming creation
  inputs, taking a return snapshot and copying the contiguous suffix do not
  close either owner; source is restored. See
  [the callback-copy context](knowledge/effect-callback-copy-context.md),
  especially C2's reused FUNC address when associating trace records.
- `Item::collect_big_power` (`0x4304a0`) now passes all 373 bytes and 24 bound
  fields locally. Keep `add_item_power_level`: read the real level-size field
  for addition, save its earlier value for the comparison after the notice,
  and use the returned integer result. A direct expansion produces 366 bytes.
  The generic helper is unchanged. The read-only C2 link reproduces all 24
  Item/helper bodies and locates the old `_amount` copy at `Inline` return;
  later propagation keeps both ADD/SUB reads. The final 60-owner comparison
  protects all 53 earlier passes and adds this pickup as the 54th local pass.
  Evidence: `.analysis/item-power-propagation/retained.json`
  and [the power input note](knowledge/item-power-inputs.md).
- `PosVel::step` (`0x403110`) still matches 696/700 bytes. Direct member inputs
  and a used polar-X snapshot reproduce the same fourteen complete bodies,
  with the circle ADD unchanged and a worse wave schedule. Direct component
  stores expand the owner to 732 bytes. All twelve previous passes survive;
  source is restored. See [the motion arithmetic controls](knowledge/bullet-compiler-context.md#common-motion-arithmetic-controls)
  and `.analysis/posvel-circle-input/final-restored.json`.
- `AnmVm::world_pos` (`0x40e490`) remains 289/297 bytes. A read-only C2 link
  reproduces all four source owners and locates the parent-Y reversal between
  `PreLower` entry and return. Its output-address key is `0x10008`, below the
  parent field's `0x10360`; X/Z output keys remain higher. A real output-Y
  reference recovers the local ADD order but introduces GS protection, also
  through an inline field helper. Paired GS observations reproduce all four
  source owners: mode-1 `GSOpt` clears the inline copy's cookie only in the
  baseline; the failed copy carries it into the outer owner's `StackPack`.
  The two rejected mode-1 calls lack the requested output-argument summaries:
  recursive `world_pos` argument 2 and the field helper's argument 1. Both
  reach the argument-info lookup with valid callees and summaries. A direct
  pointer helper reproduces all four baseline bodies; a used Y pointer and
  a Y-address accessor both produce 319-byte owners. All controls are restored
  and three prior passes survive. Follow the helper's rejected output use
  in [the world-position note](knowledge/world-position-inputs.md).
- `EclRunContext::get_int_arg_given_value` (`0x473e40`) remains 162/175
  bytes in extent. A shared integer return recovers the target ECX/AL roles
  at 165 bytes; an explicit value offset and offset helper each give 166.
  None retains the target's separate index-times-eight-plus-four calculation.
  All are restored and nineteen source-owner passes survive. See
  [the ECL stack-value note](knowledge/ecl-stack-inputs.md) before more
  equivalent-expression controls.
- ANM vertex strip/fan remain 316/339 and 309/313 bytes matched. Read-only
  NColor observations find tied device/vtable priorities (134 and 105) and
  reproduce all 22 source owners. Five field/receiver controls do not close
  either owner; all 21 passes in the final 24-owner caller scope survive.
  Follow [the device allocation context](knowledge/anm-device-context.md).
- `ReplayManager::~ReplayManager` (`0x447c80`) now passes all 416 bytes and
  38 bound fields locally, including its complete 27-byte EH handler and
  36-byte FuncInfo through the existing saved-register profile. Keep the
  outer callback null checks and pass each member directly by value to
  `unregister_locked`; an explicit callback local fed to that helper still
  produces 437 bytes. All 28 preceding passes survive in the final 33-owner
  scope (`.analysis/replay-api-input/guarded-field-final.json`). Earlier
  read-only controls locate import preload insertion in `AvoidAirlocks` and
  filtering in `NColHandleWorthlessCandidates`, but describe the superseded
  437-byte baseline. Details are in
  [the lock-input context](knowledge/status-and-replay-lock-inputs.md).
- Replay recording (`0x447fd0`) remains 281/337 bytes. A controlled read-only
  observation reproduces the 33 Replay/caller owners and both EH blocks:
  its global alignment weights are zero, and both native reference-weight
  walks return zero with counters `[0, 0]`. Save instead returns 2 with
  counters `[0, 1]`. Pre-store edge snapshots (283 bytes) and a real double
  FPS intermediate (285) do not recover the frame; both are restored.
  Preserve the destructor's pass and read
  [the recording follow-up](knowledge/registered-callbacks.md#replay-recording-inputs-and-alignment-2026-11-30)
  before repeating those controls.
- The masked-effect switch (`0x407900`) still differs within its complete
  336-byte owner. Explicit Y/X/Z center construction fixes literal-load order
  (295 matching bytes instead of 291), but keeps the zero home before XY.
  A controlled sampler reproduces all 19 callback bodies and eight priority
  walks: zero definition/read have priorities `0x1400`/`0x9c00`, ahead of
  each XY store at `0x1000`, with no XY-to-zero-definition dependency path.
  Const-reference helper and base-vector controls reproduce earlier bodies;
  `/favor:ATOM` grows to 340 bytes without fixing zero order. All are restored
  or private diagnostics. Follow the zero home's source lifetime in
  [the center construction note](knowledge/switch-ownership.md#shared-zero-dependencies-and-priorities).
- An unrelated old stash (`stash@{0}`, "Always inline
  AnmVm::show_tree_inline") predates this work; leave it alone.
- Build incrementally (`scripts/repo-python scripts/build.py`, ~30 s) and
  compare focused owners with `audit-reference.py --address ... --json
  .analysis/<name>.json`. A full audit takes ~35 s.

## Changes since the previous handoff

| Commit | Owner | Effect |
| --- | --- | --- |
| `8238987` | `enemy_ecl_sincosmul` `0x426260` | Restored `ZUN_ASM_SINCOSMUL`; exact 32/32. The SSE2 C++ stand-in and its private profile are gone. |
| `ade364e` | `ecl_run_over_300` MOVE_VEL cases; `Bullet::run_ex` | moveVel reads args through `full->context.current_context` like the original (case now identical). run_ex uses the force-inline `LaserInfiniteInnerInline` params, so its call counts match. |
| `588d0cc` | `Gui::on_tick_body` | Calls `zun_fabsf` for the boss marker distance (original call count). |
| `6548ab3` | `Gui::on_tick_body`, `Gui::on_draw_2_body` | `(u8)(d * 191.0f / 64.0f) + 0x40` keeps the original `add al, 0x40`; HUD text positions use member-wise immediates where the original does, and graze rebuilds `Float3(620, 226, 0)`. All FP literals in both owners now match. |
| `d206c83` | `EnemyData::ecl_run_over_300` | Checkpointed natural `D3DXVECTOR3` construction for `ET_ON`; later source-shape trials refined its branch lifetimes. |
| `a4e853e` | `EnemyData::ecl_run_over_300` | Recorded an offset-Y/branch-member experiment with target-sized extent; its EH parent failed, so it was superseded. |
| `ef65dfc` | `EnemyData::ecl_run_over_300` | Retained branch-local vector construction; opcode 601 improves to 0.87 sequence ratio and EH/switch mapping pass, while the complete owner remains 16 bytes long. |

None of these checkpoints closes the boss owner. `a4e853e` is retained as a
measured but rejected extent control; `ef65dfc` is the current best branch-local
ET_ON source form.

## Productive scans (ignored helpers in `.analysis/claude-tools/`)

- `constdiff.py [addr...]`: per non-exact owner, multiset of `.rdata` float
  literals used by FP instructions. Differences point at source-level
  arithmetic (sign folding, constructor vs member stores) rather than
  allocation. Remaining hits: `AsciiInf::draw_string` (original keeps
  `mulss [-2.0]; addss` after the shadow; ours folds to `subss`, also in
  isolated probes), `draw_rect`/`draw_rect_outline`, `write_billboard_corners`,
  `run_std` (-0.01), `step_fog` (255), Laser `cancel_as_bomb_rectangle` (-0.0),
  `LaserInfiniteInf::sum_rect_damage`, `ecl_run_over_300` (-999999.0, 15 vs 16).
  `ItemManager::on_tick_body`/`Player::on_tick_body` hits are post-call
  constant rematerialization (allocator), not source.
- `calldiff.py` / `casecalls.py <switch owner>`: call-count gaps overall and
  per switch case. Remaining real gaps: ECL op 307 (ANM_PLAY's run tail is not
  cross-jumped into ANM_PLAY_POS: the original stores rotation before the Z
  store), op 536 (DIFF_F easy store cross-jumps into another case's tail because
  their stack slots coincide), `ecl_run` op 90 (POINT_ROTATE second store
  likewise). These follow from stack packing; the original ECL frame is
  `0x478` vs ours `0x450`.
- `vt.py spec.json`: applies source variants one at a time, builds, audits the
  listed addresses, prints instruction score (and `bscore.sh` switch-case score
  with `"cases": 1`), then restores and rebuilds.
- `p/pv.sh base.cpp BODY '<body>' <symbol regex>` and `p/search.py`:
  sub-second /GL+/LTCG probes (`p/stub.obj` must exist; rebuild it with
  `compile-probe.py p/stub.cpp -o p/stub.obj /GS- /Zi` if missing). Probes
  reproduced `damage_source_on_hit_piercing`, `CSound::Unpause` and the Gui
  alpha expression exactly; verify reproduction before trusting variants.

## Leads and recorded dead ends

- `AnmVm::run` (`0x45f980`) now shares ADD/MUL integer result writeback.
  This recovers ADD's emitted sequence and both handlers' EAX destination /
  ECX result roles. A private angle/radius input pair restores the complete
  14,177-byte owner and reviewed switch mapping, with 583 bound fields.
  The strict local result is mismatch: 14,142 bytes match and 35 differ.
  Remaining sites are MUL's constant reload, random-radius stack/SSE allocation,
  V-address merge, the GameThread freeze branch and FSET_RAND's loop reentry.
  All 138 preceding passes survive in the 164-owner scope; the other 163
  complete bodies remain equivalent. Keep both source changes and see
  [the polar input note](knowledge/interpreter-and-laser-complete-owner-trials.md#retained-polar-random-input-pair).
  Matched baseline observations establish that ADD/MUL prefer EAX but lose
  its needed interval to their short result temporaries. The old 2344/ECX
  pointer belongs to ISET_DIV (118), not MUL; actual MUL is 3276/ECX at
  1078–1091. Pointer/ref/getter/register and shared-pointer aliases are
  neutral and restored; the new shared-writeback priorities are unobserved.
  Matched current-source traces locate reversed min/max StackPack homes and
  an SSE conflict: range (5646) takes XMM0 before radius (5644), blocking its
  required interval. Angle/radial stack homes already match. Current-context
  ordinary-bound/helper controls all fail and are restored. Follow
  [radial input/result coalescing](knowledge/interpreter-and-laser-complete-owner-trials.md#current-radial-sse-allocation)
  before repeating aliases or compiler observations.
  Removing the redundant `result = 0` before the freeze
  `goto finish` fixes the branch sense but makes `result` a constant in esi and
  un-merges the on_tick `return 1` tail; direct returns everywhere are much
  worse. Nested ifs, a bool local, and merging the pending check also fail.
- `CSound::Unpause`: `double now = get_runtime(); m_paused_total += now -
  m_pause_time;` gives the original `addsd xmm0, [mem]` body but adds a
  double local, so the frame realigns instead of the original 4-byte pad.
- Gui boss bar: `Float3 pos = final_pos; pos.x *= 2; pos.y *= 2;` reproduces
  the original body exactly but adds a /GS cookie (12-byte no-pointer struct is
  a GS buffer); by-value/pointer helpers keep the cookie. Not retained.
- WinMain: the original caches `PeekMessageA` in edi in three regions; ours
  never does because `instance_copy` occupies edi. Replacing the copy with
  `instance` changes allocation but does not restore the cache (900 -> 988
  matched bytes with `g_Supervisor.instance`, still mismatched). Worth a probe.
- `get_runtime` (`0x45b130`) remains 330/332 bytes. A read-only StackPack
  link reproduces all 102 runtime/caller owners: its two double temporaries
  share `EBP-8`, and both interfere with `now` at `EBP-0x10`. Fallback and
  counter-sampling helpers reproduce all 102 baseline bodies and are restored.
  Follow `now`'s alias/liveness sets in
  [the runtime note](knowledge/conversion-runtime.md#runtime-stack-interference-2026-12-01).
- `CSound::Unpause` remains 107/103 bytes. A real runtime-result argument
  passed to an inline helper fixes the memory addition but makes a 112-byte
  aligned owner, with the same result under `LTCG_VECTORCALL`. An elapsed-time
  helper reproduces the complete 107-byte baseline. All controls are restored
  and 27 DSUtil passes survive. The old standalone `up2.cpp` probe no longer
  reproduces the full calling context. See
  [the audio follow-up](knowledge/audio-scalar-and-sound-data.md#unpause-time-result-helpers-2026-12-01).
- Register-only tie-breaks that resisted 4-20 source variants each:
  `damage_source_on_hit_piercing`, `AsciiInf::tick`, `copy_screen_to_sprite`,
  `anm_gather_effect_on_copy` (natural indexed loops give identical code to the
  current offset form), `load_from`, `reload_texture` (re-reading
  `d3d->texture` matches the body but flips the frame pad), `draw_circle`,
  `kill_all_no_set_death` (tick add order is context-driven; every tick
  variant is identical in probes), `lzss_decompress`, `bleed_color`
  (pointer-accumulate helper changes nothing), `compute_damage_to_enemy`.
- `create_effect_via_pointer` is still required: making it a direct call
  regresses eleven owners.
- ECL `ecl_run` stack-op tails: moving the shared push label or writing
  natural per-case pushes does not change MSVC's cross-jump direction.

## Other frontiers

See [ROADMAP.md](ROADMAP.md): paired 2D interpolation (747/757 each), Ending
and Stage EH-linked owners, Bullet tick/collision, Pause, Title, GUI notice,
and the ECL dispatch owner (21,424 bytes against 21,408).

Game-over entry remains 425/428 bytes. BGM-state helper and value/reference
capture controls reproduce all 176 baseline owners. Its final global
alignment flag already equals the exact ANM setter's `0x1800`; follow the
native frame/FPO decision in
[the menu observation](knowledge/pause-menu-compiler-context.md#game-over-bgm-capture-and-global-alignment-2026-12-01).

## Storage

Historical trial evidence was permanently deleted on 2026-11-28 (two passes,
~900 MiB). Current ignored evidence includes the source controls, owner dumps,
focused reports and compiler observations cited above; retain it alongside
the tool inputs and incremental build graph. Knowledge notes citing deleted
reports keep their conclusions; regenerate those inputs before rerunning old
comparison scripts. Details: [ARTIFACTS.md](ARTIFACTS.md).
