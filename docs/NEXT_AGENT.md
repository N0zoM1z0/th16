# TH16 next-agent handoff

Updated 2026-11-28 after matching the complete 926-byte `InterpInt3::step`
through memberwise result construction in the shared `Int3::operator+`.
All six linked fields pass. GUI notice remains 888/896 bytes; its global
alignment selection is now observed before native allocation. ECL remains
21,396/21,408 bytes in the ordinary graph. Its existing dirty opcode 601
experiment is preserved unchanged; all new trial edits in Gui, GameThread
and Interp are restored.
Read [AGENTS.md](../AGENTS.md); keep checkpoints local and push `main` only
when asked.

## Current baseline

- **Latest checkpoint**: see `git log -1`; use the user's `gpt-6.1-sol: ...` message format.
- **Incremental build**: `build/reference-candidate/th16.exe` (1,166 annotated
  functions; preserve its object/dependency graph for fast incremental builds).
- **Last full local strict audit** (`.analysis/reference-audit.json` and
  `resources/progress.svg`; not rerun during this focused session):
  - **1,061 / 1,215 functions exact** (**257,831 / 442,168 bytes = 58.31%**)
  - **36 mismatch · 118 incomplete** (90.29% complete extents compared)
- **Factory status**: `not-submitted` (local strict comparisons only; the shared
  Factory accepted snapshot is inventory-only and returns no Oracle results).
- **Latest focused result**:
  `.analysis/title-compiler/int3-memberwise-related-strict.json` compares
  154 complete owners: 135 local passes, 15 incomplete and four mismatches.
  This includes Interp, AnmVmRun, AnmVmEcl, Gui, GameThread, EnemyEcl,
  Globals, Item, Spellcard, ZunMath, the world creator and four ECL argument
  leaves. Only `InterpInt3::step` improves from the restored baseline; all
  preceding passes survive. The score caller keeps 945 bytes, the creator
  keeps 236, and `zun_fabsf` keeps 25. Broad totals above remain historical.
- **Previous tooling controls**: all 26 EH identity controls and six focused switch
  controls pass (original table extents, complete real owner, rejected partial
  extents, target hash, index guard and unsupported dispatch). The full switch
  test file still consumes historical candidate addresses in
  `config/match-units.toml` and fails before many intended mutation checks.
  A private address-rebinding control gets farther but also encounters overlap
  between declared trailing data and the current decoder coverage. It is saved as
  `.analysis/title-compiler/test-switch-live-address-control.py`; the tracked
  switch tests and Oracle rules are unchanged. Refresh these fixtures from
  independently bound current units when working on that tooling, rather than
  running a cold replay to hide stale addresses.

## Working commands

```sh
git status --short --branch
scripts/repo-python scripts/build.py
scripts/repo-python scripts/audit-reference.py --address 0x416f40 --json .analysis/audit_tmp.json
```

Verify the complete affected TU with `audit-reference.py`. Keep focused reports
for routine iterations; refresh the global ledgers and progress graphic at a
broader milestone. Preserve the incremental build graph.

## Current reconstruction frontier

Follow [the remaining-function roadmap](ROADMAP.md) for the next batches and
their affected comparison scopes. The existing dirty opcode 601 vector
assignment in `src/EnemyEcl.cpp` is preserved for review.

- Preserve `InterpInt3::step` (`0x464590`), now a complete 926-byte local pass.
  Read [the integer-vector context](knowledge/integer-interpolator-compiler-context.md).
  Its previous one-byte LEA SIB difference was selected before allocation:
  AddrModes kept initial Y as base and converted delta as index. Naming the
  delta or reversing the interpolation addition did not change that order;
  assigning current in two steps expanded the owner to 948 bytes. Changing
  the shared addition operator from a constructor expression to ordinary
  X/Y/Z result assignments closes the owner with Interp.cpp restored.
  Follow shared aggregate construction and input value definitions when
  tackling similar operand-order questions in the remaining movement owners.

- Investigate GUI notice, score and season-gauge frame selection together;
  read [the GUI compiler context](knowledge/gui-compiler-context.md).
  The guarded observer reproduces all 47 selected ordinary owners and finds
  zero native reference weights in both frame walks. Score's actual caller
  is GameThread tick, already exact. Flag-width, direct-creator and simple
  callback-accessor controls fail to repair the group and are restored.
  Notice's original-only traversal reaches 257 instructions in 866 code
  bytes, followed by two padding bytes and a seven-entry table. Its corrected
  896-byte boundary remains provisional: unchecked-dispatch comparison is
  still unsupported. Recover natural source and caller/provider visibility;
  do not add artificial alignment locals or relax the switch verifier.
  The newer ten-stage global observer reproduces all 67 selected owners:
  score, notice and GameThread tick already acquire their final node flags
  in `CgNewDoubleAlignDecision`. Removing notice's old placeholder loses
  three complete caller passes and is restored. Hiding only VM lookup saves
  the manager on the stack; hiding GameThread's whole definition changes 29
  of 67 owners, including ECL's extent, without repairing score. See the GUI
  note before repeating these visibility or placeholder controls.

- Continue the menu frame and copy questions from
  [the compiler-context finding](knowledge/pause-menu-compiler-context.md).
  Keep the snapshot surface-copy exits. Its remaining stack gap is one extra
  color: the created AnmId return area does not share the later source-surface
  slot. The validated `snapshot-lifetime` trace finds that return object in
  later loaded-anm and flush_sprites alias sets. A single opaque creator
  allows sharing but changes other ABI/frame choices. Scalar-copy and scoped
  handle controls do not repair the ordinary source. Follow alias-summary
  provenance rather than repeating declarations.
  Keep `tick_open`'s const name-reading receiver. Its copy SIB remains 0x0e
  versus target 0x31 at +0xb28. The validated `copy-provenance` trace has
  separate cursors at PreLower and source plus delta by Lower. Freed operands
  can be reused by another copy; follow source provenance. The smaller
  `trace-copy-address-routines.py` observer is prepared but unexecuted.

- Preserve the shared cancellation exit in `TitleInf::do_difficulty_select`
  (`0x44fe20`, complete 1,180-byte local pass). Read
  [the title menu context](knowledge/title-menu-compiler-context.md).
  One source pop call is duplicated between Lower and PreEncode; by then
  the final reload uses the title base separately from the pop address.
  This restores the three-byte instruction and one-byte alignment NOP with
  the independent switch record unchanged. A const receiver and opaque pop
  provider had not repaired it. The title-screen compiler trace reproduces
  all 89 menu owners: 27 objects use three colors, while the target uses four
  distinct slots. Both liveness walks finish at 1,601 tuples; the first four
  returned handles do not retain the snapshot's later aliases. Read the title
  context for rejected value/reference, reset, helper and shared-confirmation
  controls. The world-creator initialization control regresses its exact
  236-byte owner; the provider is restored and its 395-owner related scope is
  checked. The newer menu call-graph observation reproduces all 89 owners.
  Reusing the creation member in the tick caller removes its weight-2 direct
  edge and restores that caller's prologue, but regresses the key-config
  cursor and leaves the practice selector short. The one-helper trace records
  zero native reference weights in both frame-decision walks of those owners.
  All controls are restored; one correct prologue does not close this group.
  The replay-save phase trace also reproduces all 89 owners and completes all
  eight linear walks. The verified SSA observation locates the late offset
  fold in `PpSsaAddImmed` (C2 RVA 0x8223a, write at 0x82a6b).
  The loop-address observer also reproduces 89 complete menu owners. Its five
  `LoptBuildAddressModes` entry/return pairs retain the field addition before
  the source subtraction. A further verified observer isolates regrouping in
  `OptFuncExpr` (0xd7600) immediately after GlobalOptimize; follow its inner
  expression boundaries by source location 0xa9. The newer observations place
  the expansion in OptPureExpr: OptBuildTree substitutes the field definition,
  FactCanonSort orders a three-term ADD, and OptFinalPeeps rebuilds the SUB
  before the field addition. Both observers exit normally and reproduce their
  ordinary scopes (100 and 89 owners). The paired
  compilation-unit controls retain the copy/BOMB differences
  and tick/practice frame sizes. Keep the independent switch record unchanged;
  read the title context before repeating the restored source controls.
  GameThread's BGM store remains 622/623 bytes. Its validated AddrModes entry
  receives g_Scorefile before music (keys 0x104e0 and 0x10040). Same-TU and
  cross-TU BGM sharing retain that order. The pilot's FinishBreakpoints at
  unprologued entries observe enclosing returns: use entry facts only. The
  explicit return-PC/ESP observer `trace-stage-address-returns.py` is prepared
  with verified cleanup sizes, but is unexecuted.

- Continue `Bullet::on_tick` (`0x411e70`, 1,568/1,592 bytes) together with
  `check_player_collision` (`0x4124b0`, 449/448 bytes). Read
  [the compiler-context finding](knowledge/bullet-compiler-context.md).
  Controlled C2 links reproduce all 40 ordinary owners. Timer operand sorting
  occurs before lowering: a promoted speed value outranks the frame read.
  A named speed value restores the timer's XMM0 add but changes later movement
  sharing and does not close tick. A shared physics vector gets the full-step
  X/Y/Z registers right while its Y/Z position adds still use the wrong memory
  operands at PreEncode. Do not tune only the final scheduler.
  The collision goal also has a four-byte stack-slot displacement difference;
  naming its animation ID delays the VM lookup and is rejected. Keep its
  temporary-handle call chain. StackPack shows goal and scaled size sharing
  EBP-0x0c, while the ID reuses the parameter home at EBP+8. Directly passing a
  temporary goal does not change packing. Investigate the vector/box lifetimes
  and call summaries before more declaration-order controls.
  Every source control is restored; private snapshots and focused reports use
  `tick-` and `collision-` prefixes under `.analysis/bullet-compiler/`.
  Preserve `step_ex_17`: the retained `BulletExState` has a vector at `+0x28`
  and a move-specific saved-speed scalar at `+0x14`, rather than accessing both
  through an eight-float array. This closes the completed-movement branch
  without changing its timer tail.

- `0x41dcb0` (`EnemyData::ecl_run_over_300`): target and candidate complete
  extents are 21,408/21,396 bytes (target/candidate). The owner remains
  **incomplete** on extent;
  its earlier reviewed switch-mapping gap also remains open. Its EH3 cleanup
  graph now validates with candidate Fog pointer/cookie/state at EBP-`0x418`/`0x45c`/`4`
  (target: EBP-`0x420`/`0x484`/`4`). The four argument leaves remain strict
  exact: `get_int_arg` (18/18), `get_int_arg_ptr` (14/14), `get_float_arg`
  (18/18), and `get_float_arg_ptr` (18/18).
  The private opcode 601 control reproduces all 147 ordinary owners. Its
  scalar baseline changes only ECL, restoring 21,408 bytes and Fog at
  EBP-`0x40c`. This also changes code generation in other cases: opcode 416
  is 150 bytes in the dirty context and target, versus 154 in the scalar
  baseline. Reading Z through the existing volatile pointer grows that case
  to 157 bytes and is restored. Read [the ECL note](knowledge/ecl-boss-eh.md).
  The following older opcode measurements belong to the preceding
  21,408-byte context; remeasure a selected case before editing it.

  - `moveEllipseTime` (421/423): 780/780 bytes, 169/168 instructions
    (target/candidate). The source now models radial and ellipse initial/goal
    values as four `Float2` locals instead of eight scalar locals. This
    restores the target case extent while preserving argument and fallback
    order; the emitted EH cookie moves from EBP-`0x46c` to EBP-`0x45c`.
  - `moveAngleTime`: 537/531 bytes, 115/114 instructions. One effective angle
    local and explicit volatile self-stores remain on mirrored, unmirrored,
    and missing-angle paths.
  - `moveSpeedTime` (445/447): 283/272 bytes, 61/59 instructions. Rewriting
    the fallback ternaries as explicit `if` branches produced identical code;
    the remaining difference includes the compare direction and one extra
    stack self-store. Do not count a size-only adjustment as reconstruction.
  - Opcode 315 (`anmPlayRotate`) now matches at 70/70 bytes and instructions
    after inlining the positioned VM setup in natural C++.
  - Opcode 702 is 439/441 bytes and opcode 711 is 401/394. `diffF` is
    structurally accounted for: target and candidate each have the same
    26-byte / 6-instruction out-of-line Easy block; the apparent contiguous
    difference is block placement, not missing logic.
  The preceding context's whole-owner instruction alignment was 0.943756
  (diagnostic only, not an exactness receipt). Continue from the disassembly and full table mapping;
  do not update switch ownership to excuse candidate offsets.
- `0x44b5f0` (`TitleInf::do_title_screen`): 3,899/3,964 bytes after using a
  `MenuHelper *` alias in substate 2, sharing the Quit exit path, and storing
  `g_Globals.difficulty` before `set_state`. The remaining differences are
  mostly stack-slot offsets and argument scheduling; do not add dummy locals.
- `0x43f980` (`PauseMenu::tick_open`): 4,675/4,676 bytes. The retained name
  reader fixes the scan; only the replay-name copy SIB remains. See the active
  frontier above.

## Key compiler findings from this session

1. **Historical stack-alignment observation — do not use as a new tactic**:
   In MSVC v141 `/O2 /GL`, a 0-stack-parameter function that aligns its stack
   only for a callee can emit the 24-byte `push ebx; mov ebx, esp; sub esp, 8;
   and esp, -8; add esp, 4; push ebp; ...` prologue with `[ebp-N]` locals.
   Existing `DECOMP_DEAD_DOUBLE_3;` experiments showed that dead floating-point
   arithmetic changes LTCG's alignment weight and can flip that prologue to
   `push ebp; mov ebp, esp; and esp, -8` with `[esp+N]` locals. Although this
   helped older matches (`do_options`, 836 B; `do_spell_practice_difficulty`,
   812 B; `do_spell_practice_subseason`, 776 B), it is artificial dead code,
   not reconstructed game logic. Do not add it to new functions or count it as
   natural-source progress; recover real locals and lifetimes instead.
2. **`HARNESS_CALLED` (`__declspec(noinline)`) blocks LTCG inlining**:
   When a target inlined a `HARNESS_CALLED` helper, adding a `static __forceinline`
   copy restores exact codegen (e.g., `Spellcard::on_tick_body`, 650 B, matched
   100% by inlining `EnemyManager::find_enemy_by_id`).
3. **LICM preheader ordering**:
   Moving loop-invariant initialization inside a `for` loop causes MSVC LICM to
   hoist the stores after loop-counter initialization (e.g., moving `pos = 0`
   inside the comment-line loop matched `TitleInf::do_music_room`, 3,136 B).
4. **Tail-merge direction in large switches**:
   Moving `return;` vs `break;` (fallthrough) between two identical tails flips
   which `case` hosts the shared tail (`PauseMenu::tick_open` improved from
   `incomplete` to 4,674 / 4,676 bytes at that checkpoint). The later const
   name-reader binding recovers one of the two SIB bytes.

## Highest-value next targets

### 1. Large remaining source owners

The active Bullet leaf follows the completed manager and wrap update. The C2 investigation
explains why caller/callee alignment must be handled together; the larger
owners below remain queued in [ROADMAP.md](ROADMAP.md).

- `0x41dcb0` (`EnemyData::ecl_run_over_300`, `src/EnemyEcl.cpp`, 21,408 B):
  continue from the verified EH graph and compare the complete dispatch body,
  frame layout, all three switch tables and the 702-byte opcode map. Do not
  promote the candidate's shorter PDB contribution.
- `0x450ef0` (`TitleInf::do_practice_stage_select`, `src/MainMenuStates.cpp`,
  1,232 B): the current candidate has a different complete extent and stack
  prologue. Recover its original source lifetime and call shape naturally.
- `0x452330` (`TitleInf::do_player_data`, `src/MainMenuStates.cpp`, 2,304 B):
  the current candidate owner is shorter. Do not add `DECOMP_DEAD_DOUBLE_3` or
  other dead arithmetic to manufacture stack alignment.

### 2. Other incomplete functions missing `and esp, -8`

- `0x4532f0` (`TitleInf::do_score_name_entry`, `src/MainMenuStates.cpp`, ~1,444 B)
- `0x446260` (`sht_on_tick_laser`, `src/PlayerShot.cpp`, ~1,522 B)
- `0x40fe80` (`BombMarisaAInf::cancel_bullets`, `src/BombMain.cpp`, ~595 B)

### 3. Near-exact large mismatches & preserved compiler traces

- `0x44b5f0` (`TitleInf::do_title_screen`, `src/MainMenu.cpp`, 3,964 B —
  3,899 / 3,964 after the control-flow changes above; the remaining 65 bytes
  are mainly stack-slot offsets and argument-load scheduling)
- `0x43f980` (`PauseMenu::tick_open`, `src/PauseMenu.cpp`, 4,676 B — currently
  4,675 / 4,676; one replay-name copy SIB byte remains)
- `0x431fe0` (`LaserLineInf::run_ex`, `src/Laser.cpp`, 1,588 B) — full compiler
  trace and restore checkpoints remain in
  [docs/knowledge/line-run-ex-compiler-trace.md](knowledge/line-run-ex-compiler-trace.md)
  and `.analysis/line-run-ex-compiler/`.

## Storage and preserved evidence

Obsolete `.analysis/*-work` directories, detached historical git worktrees, and
13,740 loose trial files were removed on 2026-11-26 (`.analysis/` is now ~467
MiB). Active compiler evidence (`*-compiler/`), `claude-tools/`, `archives/`,
Factory registration/validation files, and `build/reference-candidate/` remain
intact. See [ARTIFACTS.md](ARTIFACTS.md) before cleaning further.
