# TH16 reconstruction handoff

Updated 2026-12-14. Start with [AGENTS.md](../AGENTS.md), then this page and
[artifact availability](ARTIFACTS.md). The older 1,030-line handoff is
preserved in Git: `git show 1caca82:docs/NEXT_AGENT.md`. Its measurements
describe historical checkpoints, not the current executable.

## Verified pre-r88 baseline

- Source checkpoint: `e880e19` (comment-only cleanup after `1caca82`).
- Original: Japanese v1.00a, SHA-256
  `c11776019f083978e66027e7394dafb1fb9543afca986f28049a49417e341929`.
- Incremental candidate input SHA-256:
  `ef7b1bb9f23d3882e52ad62563ef659f81046b31bfcdb1a8f8aa699074d66e21`.
- Candidate EXE SHA-256:
  `8c5fc9461c40bc72f85a53f90f2ce898a8925a64f19839bb71d0c17c19b71a56`.
- Live scoped report: `.analysis/handoff-ready-20261214/current-audit.json`.
  **574 owners: 499 local exact, 55 incomplete, 20 mismatch.** (Pre-r88.)
  The current build receipt and all four artifact hashes were verified.
  Every scoped address, extent, verdict and matching-byte count agrees with
  the pre-cleanup r87 report. PE text, data and relocations are unchanged;
  rdata changes. This is not a full-project audit.
- Factory acceptance: not submitted. The shared accepted snapshot is
  inventory-only. The chart, annotation CSVs and earlier full audits are
  historical, not a live acceptance ledger.

## Latest r88 focused checkpoint

- The ECL location and stack source checkpoints are `2edf731`, `2034161`,
  and the subsequent typed local-word commit.
- Latest incremental report: `.analysis/gpt-web-20261214-r88/local-word-address.json`.
  26 owners: 22 local exact, four incomplete. The complete lower ECL owner
  has the target extent, but switch ownership is still unresolved. The two
  direct integer getters are raw-equal, with their typed local reads restored.
- The input SHA-256 is
  `a3dc415efa48ab522a3d97076e639d140c6408ef6790989c0a882c79e68b641d`;
  EXE SHA-256 is
  `4e6d842708ba6bce166534a0325ba57e8a5ac01a92f9567367acc51489ecf580`.
  Do not infer a new 574-owner result or Factory acceptance from this scope.
- See [stack inputs](knowledge/ecl-stack-inputs.md) for the retained lower
  interpreter tradeoffs and rejected source trials.

## Latest r89 focused checkpoint

- Source changes: `8c9d203`, `5da12f5`, and the subsequent float peek
  conversion checkpoint. See [stack inputs](knowledge/ecl-stack-inputs.md).
- Final incremental report: `.analysis/gpt-web-20261214-r89/final.json`.
  88 owners: 75 exact, eight incomplete, five mismatch. Previous results,
  extents and matched-byte counts are unchanged in this scope.
- Lower ECL retains 7,046 bytes, 39/67 primary starts; opcode 90 (POINT_ROTATE)
  again has full normalized instruction alignment across its 175-byte span.
  The upper owner remains at 21,404/21,408 bytes.
- Input SHA-256: `3087c8d9701e203d3a8c32f941d3ec4afd6352de8c59395ddfb0bfb057728e2f`.
  EXE SHA-256: `7178572683ff8885d321c8a2d952f4f7d06cf12c584b88dd54fa041b2ff8455c`.
  No new exact owner or Factory acceptance.

## Latest r90 focused checkpoint

- Source checkpoints: `54afc32` (shared float push payload write),
  `c3e81a2` (shared float pop payload read), and `e2092cc` (readonly STD
  instruction cursor). The two stack changes preserve all 26 scoped raw
  owner bodies; the STD change preserves all 57 scoped raw owner bodies.
- Final incremental Stage/ECL report: `.analysis/gpt-web-20261214-r90/stage-const.json`.
  57 owners: 49 exact, eight incomplete. Input SHA-256:
  `c0565f2c8ff145b79d3f9bb14f0b569b604dc34543d26160f7085c43dd45d992`;
  EXE SHA-256: `2e32ae5e28635253a7176a9f8f64c903a16281206b7029c63961307ba65d2bfd`.
- Upper/lower ECL and Stage remain at 21404/21408, 7046/7046, and
  3200/3204 bytes, respectively. No new exact owner or acceptance.
- Rejected controls: explicit EQF/NEQF tag branches expand the lower owner
  to 7122 bytes (22/67 starts); integer shared raw pushes/pops regress
  comparison arms; float payload-copy conversion loses two exact pops.
  Upper ECL return-ID, EX record, shared laser vector, Stage SDK subtraction
  and timer variants did not improve the complete-owner frontier. See
  `.analysis/gpt-web-20261214-r90/` for trial sources, logs, and case reports.

## Latest r91 focused checkpoint

- Source checkpoints: `4912b72` (typed STD traversal and label lookup),
  `177cfac` (fractional clock input), `cb0d79b` (Player velocity and
  readonly bullet geometry).
- Verified incremental report: `.analysis/gpt-web-20261214-r91/retained.json`.
  109 owners: 90 exact, 14 incomplete, five mismatch. All 104 other rows
  of the original 105-owner Stage/Player/ECL scope retain their prior verdicts,
  extents and matched-byte counts. `run_std` reaches 3204/3204 bytes and
  both jump-table offsets agree; the second table's case starts remain
  two bytes early, and the EH binding is unresolved. See
  `retained-stage-cases.txt` and [Stage linkage](knowledge/ending-initialize-compiler-context.md).
- `Player::move` and `tick_bullets` retain 1228/1676 and 856/861 matched
  bytes. The separate right-turn call trial reaches 343/362 normalized
  instructions but has an insufficient 1669-byte extent, so it is restored.
  The two option-delta/cursor trials and shared option-origin experiment
  regress complete extents. The direct laser-radius traversal remains 109
  bytes and is restored. Trial inputs and reports are in the r91 directory.
- Input SHA-256: `58a27237372a2fed99f6bc86539b8fcfefdaadb2180e740175644e5d9cc06eb8`.
  EXE SHA-256: `1f9bcda34da0f7ec37dc00b3d31508a9efdeca40137b3f944913a11edf3b0d35`.
  No new complete exact owner or Factory acceptance is claimed.

## Latest r92 focused checkpoint

- Source checkpoints: `133ef15` (packed STD fog color operands),
  `d6f2fb5` (typed ANM entry traversal and image-name access), and
  `d732430` (explicit ECL Bezier control vectors, retaining argument
  evaluation order).
- Verified incremental report: `.analysis/gpt-web-20261214-r92/final.json`.
  196 owners: 173 exact, 17 incomplete, six mismatch. Every overlapping
  verdict, extent and matched-byte count agrees with the three retained
  stage, ANM and upper-ECL trial reports. No newly exact owner is claimed.
  Stage remains 3204/3204 bytes, upper ECL 21404/21408, and lower ECL
  7046/7046, with unresolved EH/switch identities. Upper ECL Bezier
  425/426 retains its 442-byte span and 0.8256 normalized alignment;
  the stack homes remain unresolved. The primary starts remain 20/174.
- `AnmLoaded::load_entry` and `AnmManager::setup_entry` remain exact
  (247/247 and 734/734 bytes); `load_next_entry` remains 467/485 matched
  bytes. The wider entry accessor trial lost 21 matched bytes in
  `setup_entry` and was narrowed to entry traversal/image-name access.
  At that checkpoint the 20 changed `.text` bytes were all within 18
  relocation words; `.data` and `.reloc` were unchanged.
- Rejected controls: branch-local STD clock read shrinks the Stage extent
  to 3200; 502/503 do-while traversal degrades normalized case alignment;
  typed call-sub argument value changes the extent to 609 and loses
  aligned instructions; lower ECL EQF/NEQF shared tail expands the owner
  to 7074 with only 22/67 primary starts agreeing. These are restored.
  The trial inputs, build logs and focused reports are in the r92 directory.
- Input SHA-256: `4dd1166797dd25a70445519bc93f0b3f39c6f39f1ebabe5bcb6a0b73ccc888b4`.
  EXE SHA-256: `e187691a0016c8a15b3bfc74cc735d499ae52e13a61416f0e2d1e5caba3235ad`.
  Factory acceptance has not been submitted. No cold replay was run.

## Latest r93 focused checkpoint

- Source commits: `d732430` (completed the incoming dirty Bezier control
  vector reconstruction), `582b30f` (shared typed ECL resource initialization
  and subroutine start), and `93bbb56` (typed ASCII string lifetime traversal).
  The resource-start helper is a natural source hypothesis shared by enemy
  initialization and `call_sub`, not proof of the original helper boundary.
  The constructor retains its 1161-byte exact owner; `call_sub` remains
  611/632 bytes. `AsciiInf::tick` and its callback remain exact at 120/120
  and 21/21 bytes, respectively.
- Final incremental report: `.analysis/gpt-web-20261214-r93/final.json`.
  103 owners: 88 exact, 12 incomplete, three mismatch. All 103 rows retain
  the verdict, extent and matched-byte count of the latest available
  overlapping retained reports. No new complete exact owner is claimed.
  The resource-start scope contains 79 owners (71 exact, seven incomplete,
  one mismatch); the ASCII scope contains 18 (17 exact, one incomplete).
- The upper ECL owner remains 21404/21408, lower ECL 7046/7046, and Stage
  3204/3204, with the existing switch/EH blockers. Bezier 425/426 retains
  its 442-byte span; upper case 711 normalized alignment improves from
  0.6471 to 0.6618 in the incoming Bezier trial. This is diagnostic only.
- Rejected and restored trials: sharing floating equality and arithmetic
  result payload pushes regresses integer comparison cases or expands the
  lower owner to 7074 bytes; explicit ANM VM byte offsets reduce
  `load_next_entry` matching from 467 to 453 of 485 bytes; direct STD vector
  construction grows the owner to 3256 bytes, and the scaled-first clock
  branch shrinks it to 3200. ECL resource count/guard variants do not improve
  the 522-byte loader; in-place EnemyDrop scaling loses matched bytes; the
  direct screen ID member lookup shrinks the screen-copy owner to 108 bytes.
  Trial sources, build logs and reports are in the r93 directory.
- Input SHA-256: `c2cdcb558a9430d49da8df81a37c1eaeccb53a196adf4a54339416153246402c`.
  EXE SHA-256: `b70a722dbfe3de452ae46bf5c474d83dc65c61f01c85e61472b2eaffdb37935d`.
  Factory acceptance is not submitted; no full-project cold replay was run.

## Latest r94 focused checkpoint

- Source commits: `6898ffc` (typed Player death drops and readonly option
  inputs), `265ca92` (typed intrusive list initialization in ANM snapshot
  saving), `01b6489` (BulletManager list head initialization and reset tail).
- The Player scope retains all 113 verdicts, extents and matched counts;
  `on_tick_body` remains 2980/4540 matched bytes and `move` 1228/1676.
  The snapshot scope retains all 92 results, including the complete
  361-byte `save_vm_tree` owner. Neither type recovery grants new exact credit.
- Initializing only the two BulletManager list heads through `ZunList::init`
  recovers the original store/pop ordering at owner offsets 0xea through
  0x108. `destroy_all` rises from 62 to 64 aligned original instructions
  out of 71 (normalized diagnostic against a fresh baseline), but remains
  297/300 bytes, with the original frame and sentinel addressing still open.
  `initialize` remains 315/315 bytes and all 119 scoped results are preserved.
  See `bullet-fresh-baseline.asm`, `bullet-reset-heads.asm` and
  `bullet-retained.json` in `.analysis/gpt-web-20261214-r94/`.
- Rejected source controls: the life-state reference, separate selected
  damage and interrupt lifetimes, and planar collision offset do not improve
  the complete `EnemyData::step_logic` frontier (2195/2207). A single Player
  speed shrinks `move` to 1636 bytes; boolean-indexed option offsets grow
  `repopulate_options` to 2277. Direct ECL beam virtual dispatch and paired
  rank-count inputs regress other cases, even when the latter restores
  21408 bytes. ANM timer-copy calls and typed snapshot-return IDs lose
  existing owner boundaries. Reinitializing every BulletManager list node
  loses 16 matching bytes in `initialize`; only the two head operations
  are retained. All rejected source trials are restored.
- Final incremental report: `.analysis/gpt-web-20261214-r94/final.json`.
  221 owners: 201 local exact, 13 incomplete and seven mismatch; all 220
  overlapping previous verdicts, extents and matched counts are unchanged.
  `ZunTimer::set_from` (68 bytes) is an additional checked owner, not a new
  reconstruction pass. All four build artifact hashes were verified.
- Input SHA-256: `4847794fd3ff695e9a6ef7841e0642ac532c96a202045ee1c9bd9eed3d461307`.
  EXE SHA-256: `21b73eb25f040be8a0c220a7d4321a22383bf14f73e78c93fbc2d2ac098c4a79`.
  No full-project cold replay or Factory acceptance submission.

## Latest r95/r96 focused checkpoint

- Incoming r95 source commits: `6fea489` (typed transformed vertex
  position and RHW writes), `07d67f8` (typed ANM script table and traversal).
  Their local reports are `typed-vertices.json` and `anm-script-retained.json`
  in `.analysis/gpt-web-20261214-r95/`. The pending ECL return-location
  aggregate and absolute-origin reference controls are restored: the former
  loses three correct primary starts and the latter shrinks the upper owner
  to 21380 bytes. Preserve their archived sources and case reports.
- r96 commits: `5eeb7a5` (readonly ECL argument and resource decoding),
  `c1a2ae4` (typed ANM UV corner projection), and `ef1a0b6` (special vertex
  color selection and segment inputs). The ECL readonly checkpoint preserves
  79 scoped results; the UV projection takes the actual 3D corners and reads
  X/Y, removing eight unsafe planar pointer casts. Both the 62-byte projection
  and 14177-byte `AnmVm::run` retain complete local exact comparisons.
- `update_special_vertices` now selects the inner color from the already read
  outer color unless a second color is active; the 3D path reads the segment
  count before wrapping its angle. This retains 2097/2101 bytes and advances
  the per-case normalized instruction alignment (excluding table data) from
  283 to 292 of 501 original instructions. The four primary case offsets
  change from [67, 770, 1532, 2053] to [67, 764, 1516, 2053]; the target is
  [67, 765, 1514, 2059]. Three main case spans move closer to target lengths.
  Switch ownership and the complete extent remain unresolved. Count-first
  alone produces 2113 bytes; color selection alone produces 2081. Preserve
  the combined source, not the individual trial forms. The initial UV header
  dependency rebuild was interrupted at the command limit; the resumed
  incremental build completed and all artifact hashes were verified.
- Final report: `.analysis/gpt-web-20261214-r96/special-retained.json`.
  239 owners: 201 exact, 26 incomplete, 12 mismatch. Every verdict, extent
  and matched count agrees with the preceding `uv-scope.json`, which agrees
  with the latest available overlapping retained reports. Upper ECL remains
  21404/21408 with 20/174 correct starts; lower remains 7046/7046 with 39/67.
  Input SHA-256: `57d243e9e0e72de476d16d1e5378e0c1d66c5323d6a64bff8e12e5adb8d23b5b`.
  EXE SHA-256: `3278a9e080867299cdce38369036a97ecea72ffff2519c16476912da2b316d08`.
  No new complete exact owner, Factory acceptance or full cold replay.

## Latest r97/r98 focused checkpoint

- Source checkpoints: `02f679e` (readonly ANM sprite records and image
  name decoding), `37af7b1` (transformed vertex position/RHW fields in fan
  and renderer setup), `a2e9df6` (shared floating segment denominators),
  and `4d3f8f9` (explicit position and rotation argument evaluation order).
  The retail position-time and rotation-time handlers resolve Z, Y, X in
  that order. Variable reads may consume RNG; the explicit source order
  retains the complete 14177-byte interpreter. `setup_entry` retains
  734/734, `anm_fan_init` 641/641, and the ANM manager constructor 5071/5071.
- The final incremental report `.analysis/gpt-web-20261214-r97/final.json`
  covers 239 owners: 201 local exact, 26 incomplete, 12 mismatch. All
  verdicts, extents and matched counts agree with the previous r96 scope.
  All build artifact hashes were checked. Input SHA-256:
  `c808ca94bf0bdfd32be2a4e0a6e304e72e8b8fe1f0419e4151e88781394eb598`;
  EXE SHA-256:
  `cc3235ce07bac5b7b11bda5c984d662a0d67c0989f08f9f3e0233a4d58902cd3`.
- Rejected trials in r97: Arc color choice and cursor variants reduce case
  alignment; cylinder position construction and countdown variants move
  the reviewed special-vertex boundaries away from target. The common
  floating denominators are retained without changing the r96 case report.
  The ECL call payload-record access reduces the 611-byte candidate to
  609 bytes and loses aligned instructions; the spell-life helper shrinks
  the upper owner to 21396. The gather-copy conditional return, branch
  writes and switch variants fail its 146-byte boundary; gather tick's
  split frame, color mutation, shared direction, SDK center addition and
  child lookup do not improve the retained 1978-byte owner. Explicit RECT
  field conversion loses the two existing right/center text owner passes.
  These failed trials were restored; see the trial source snapshots,
  incremental logs and focused reports in r97. No new complete exact owner,
  full cold replay or Factory acceptance is claimed.

## r98 final focused comparison

- The segment and ordered argument checkpoints above were completed from
  pending r97 source. `20bc1d3` and `c5588de` additionally give text rendering
  and screen copying readonly sprite inputs. The exact right/center text
  owners retain 362 and 353 bytes; the left owner remains 255/281 matched.
  Screen-copy queue initialization retains 100/100, with its copy caller
  still 121/119 bytes.
- Restored source controls in `.analysis/gpt-web-20261214-r98/`: an independent
  integer ADD writeback expands lower ECL from 7046 to 7106 and reduces
  agreeing primary starts from 39 to 22. A destination-stack reference in
  `call_sub` reaches 626/632 bytes but reduces normalized alignment from
  136/177 to 116/177 instructions. Typed texture-ID extraction in text loses
  both exact right/center owners; direct left RECT field writes shrink that
  owner to 279 bytes. Range-for screen-copy traversal loses the 100-byte
  queue pass. Capturing arc width and count before wrapping the initial
  angle expands the special-vertex owner to 2113 bytes. These are rejected
  source hypotheses; the retained versions preserve the earlier diagnostics.
- Final incremental report: `.analysis/gpt-web-20261214-r98/final.json`.
  364 owners: 317 local exact, 34 incomplete and 13 mismatch. All 364
  verdicts, extents and matched counts agree with corresponding retained
  reports. Both ECL case reports and the special-vertex dispatch offsets
  are unchanged. All four artifact hashes verified. Input SHA-256:
  `182e32052efe778b1ed6e136569ba994fabfc01dbf67284b83ba3f3d22607040`;
  EXE SHA-256: `2486e6926073f8739884f5445bb13aa8c3dbbb518f3d593e3ac1b0dd762ea908`.
  No new complete exact owner, full cold replay or Factory acceptance.

## Latest r99 focused checkpoint

- Source commits: `cd9913b` (explicit Y/X operand evaluation in the primary
  ANM scale interpolation), `6e5ba9a` (shared angle wrapping in infinite
  laser update), `e99ad32` (shared wrapping in the two math entry points).
  The primary scale instruction resolves Y before X, which matters for
  RNG-backed variables. `AnmVm::run` retains its full 14177-byte local exact
  owner. Applying the same source form to all three scale interpolation
  cases loses eight matched bytes in the camera-follow tail; the two-scale
  control loses two. Only the primary scale case is retained.
- `LaserInfiniteInf::on_tick` now uses the same bounded angle-normalization
  operation as the math entry points. It retains 792/800 bytes and 200/210
  normalized original instructions; the unresolved boss lookup still
  differs in NULL initialization and loop alignment. The direct boss loop
  and helper controls yield 788 and 792 bytes, respectively, with worse
  instruction alignment. `add_normalize_angle` and `normalize_angle`
  retain complete local exact comparisons of 82 and 71 bytes. The angle
  subtraction and motion guards remain 142/142 and 696/700 matched.
- Other rejected controls: packed STD fog goal shrinks `run_std` to 3172;
  shared vector interpolation helper outlines to 3012, or expands to 3428
  when inlined. Explicit Player option VM position writes leave the
  485-byte owner unchanged, and shared bullet damage-source lookup loses
  the 861-byte owner boundary. Typed fast snapshot ID construction grows
  allocation to 243 bytes. All these trials were restored. Preserve the
  source snapshots and reports in `.analysis/gpt-web-20261214-r99/`.
- Final incremental report: `.analysis/gpt-web-20261214-r99/final.json`.
  402 owners: 343 local exact, 42 incomplete, 17 mismatch. All 401 overlapping
  verdicts, extents and matched counts agree with their retained reports;
  `InterpFloat3::reset_timer` is an additional checked 63-byte exact owner,
  not a new reconstruction pass. All four artifact hashes verified.
  Upper and lower ECL retain 21404/21408 and 7046/7046 bytes and 20/174,
  39/67 matching primary starts. Stage retains 3204/3204 with unresolved EH.
- Input SHA-256: `0f96a42bcd40e0abc3ccd476d868e9a400bd81161cd0eeac27eeb523f18d9625`.
  EXE SHA-256: `30482d997a649f893be72794588ba737bfc1fa03a4b57cadb3c46144e7085b12`.
  No new complete exact owner, Factory acceptance or full-project cold replay.

## Latest r100 focused checkpoint

- Source commits: `4ab2eeb` (readonly effect descriptors and explicit
  initialization callback capture), `aa0d576` (curve motion wrapping and
  named wait flags), `d90a04f` (transformed billboard XYZ and fog RHW fields).
  The effect scope preserves 98 results, the Laser scope 164, and the
  drawing scope 139. These are source-level recoveries, not new exact
  owner passes.
- `LaserLineInf::on_tick` retains 1435/1473 matched bytes. Capturing old Y
  before the explicit movement stores gives 654/1473; the two origin-X
  bound controls give 1476 bytes; the displacement constructor gives
  1432/1473. None improves the retained complete owner. The curve's shared
  angle wrapping preserves `get_state` at 962/1164. Sharing its polar step
  between the acceleration modes shrinks it to 1153. Reusing the same
  wrapper in the line/infinite draw paths loses 17 matched bytes in each
  formerly exact owner. Only the curve-state wrapper and named wait-bit
  tests are retained.
- Both effect creators retain the callback-copy allocation residual:
  161/171 matched for world and 175/180 bytes for UI. Named outer color
  in `draw_circle` retains 570/588. Replacing transformed-vertex aliases
  throughout `render_sprite_2d` changes 1936 to 1944 bytes; the culling-only
  control gives 1940. Retain typed XYZ/RHW fields only in the independently
  checked billboard and fog paths. Failed source trials are restored.
- Final incremental report: `.analysis/gpt-web-20261214-r100/final.json`.
  299 owners: 255 local exact, 35 incomplete and nine mismatch. All 299
  verdicts, extents and matched counts agree with the preceding applicable
  reports. Both ECL switch diagnostics retain their r99 results. All four
  artifact hashes verified. Input SHA-256:
  `f50665accfd03dc5d467e05797d67621fa6eb6527538c073418d619ea27f80c9`;
  EXE SHA-256: `b6443a8ae7d989d72eabc124b229c2a11a851ec3b73e97f0ee7709d6a1c2e9e5`.
  No new complete exact owner, full cold replay or Factory acceptance.

## Latest r101 focused checkpoint

- `53ea0b9` explicitly resolves normal setNext operands in time, life,
  index order, preserving stack-consuming argument evaluation. Upper ECL
  retains 21404/21408 bytes, 20/174 primary starts and mean drift 7.57.
  Its normalized case scores improve for 601 (0.7727 to 0.8182) and 702
  (0.7733 to 0.8000); every other case score, start and span is unchanged.
  These are incidental compiler scheduling improvements, not new strict
  matches. The normal 514 span remains 286 bytes. The explicit practice
  branch argument control loses the previously aligned 427 sequence, and
  the explicit shake arguments expand 517 from 50 to 62 bytes despite
  reducing mean drift to 6.92. Both controls are restored.
- `e091a58` uses the existing clearing VM lookup in the Fog constructor
  and a readonly source cursor for the mesh-to-strip vertex copies.
  Fog construction, set_rect, update_vms and draw callback retain the
  complete local exact results (382, 326, 149, 14 bytes respectively).
- Rejected controls in `.analysis/gpt-web-20261214-r101/`: moving the snapshot
  payload cursor after allocation or before the header copy gives 639 and
  647 bytes instead of the 650-byte owner (647 matched). Disc fog component
  assignments give 2140/2156 bytes and 369/522 normalized aligned instructions,
  down from 486/522. Enemy kill-without-death timer split and explicit scaled
  step give 305 and 307 bytes against 301. Restore all four source areas;
  do not repeat these cursor or expression forms as new hypotheses.
- Final incremental report `.analysis/gpt-web-20261214-r101/final.json`:
  182 owners, 160 local exact, 19 incomplete, three mismatch. All 178
  overlapping previous verdicts, extents and matched counts agree; four
  additional checked Fog owners are already exact, not newly closed.
  Both ECL case reports are retained; lower remains 7046 bytes and 39/67
  correct starts. All four build artifact hashes verified. Input SHA-256:
  `fbb8985ac070d44a95d24dc85ef6a08826b668babd0dac705c3c3d105e4a6caa`;
  EXE SHA-256: `2252e96b7460c98cb53fee6afa428dd5a2460f75ad98f57dce5d742ede32d4f3`.
  No newly closed complete owner, full-project cold replay or Factory acceptance.

## Latest r102 focused checkpoint

- `3aa1ace` explicitly resolves the ANM Bezier goal in Z/Y/X order and
  the polar interpolation distance before direction. These reads may
  consume RNG-backed operands; the complete 14177-byte interpreter remains
  locally exact. Applying the same explicit coordinate form to both
  immediate-position branches expands the owner to 14181 and is restored.
- `5fc592c` names the infinite laser WAIT condition and uses readonly sprite
  geometry for the two independent scale conversions. The infinite tick
  retains 792/800 bytes and 200/210 normalized aligned instructions; the
  circle query and EX dispatcher retain 219 and 195 byte local passes.
- Rejected title controls: sharing the banner return with the recreation
  object drops 3963/3964 to 3930; naming the two field references or copying
  the scalar banner ID leaves the residual at +0xa8. Replacing the special
  recreation object with an ordinary AnmId fixes that slot but drops to
  3911/3964, moving many other slots. Keep the retained title source.
- Upper ECL trials: indexed shot offsets produce 21396 bytes and mean drift
  9.93; the named position value reaches 21408 but drift 8.30; rank speed
  pairs retain the extent but lose 427 alignment. Separate line origin
  components shrink to 21372 bytes and drift 15.89. The retained r101
  21404-byte case report is unchanged. The Bullet spawning coordinate
  snapshot expands the 1568-byte candidate to 1672, losing aligned
  instructions. Reload texture named image inputs reduce 100 to 95 bytes;
  screen-copy named destination dimensions expand 121 to 130. Restore all
  rejected source variants; trial snapshots and reports are in
  `.analysis/gpt-web-20261214-r102/`.
- Final incremental report `.analysis/gpt-web-20261214-r102/final.json`:
  381 owners, 322 local exact, 41 incomplete and 18 mismatch. All 381
  overlapping verdicts, extents and matched counts agree with prior reports.
  Both ECL case reports reproduce the r101 diagnostics; all four artifact
  hashes verified. Input SHA-256:
  `a037127152c2e00dab06425f4de4857a6c8fd484dda9ead08503083cc6fe3e3d`;
  EXE SHA-256: `a671a1f279405504768478da571fb137a82ed06954db2b9e6cca5314b9bc52c0`.
  No newly closed complete owner, full-project cold replay or Factory acceptance.

## Latest r103 focused checkpoint

- `992105f` captures the gather spawn frame once, separates the new-frame
  and spawn-limit checks, and reuses the clearing child-handle lookup.
  `anm_gather_effect_on_tick` retains 1978/1973 bytes and 410/460
  normalized aligned instructions. This source recovery does not close
  the remaining color, timer and stack-home differences. The 92-owner
  callback and snapshot scope preserves every earlier result.
- `a82f933` recovers typed entry-relative sprite and instruction payload
  decoding. The common texture-payload control changes `setup_entry`
  from 734/734 to 713/734 matched bytes, so that expression is restored.
  Sprite and script payload decoding together retain the complete 734-byte
  owner, with all 39 scoped results unchanged.
- Restored source controls under `.analysis/gpt-web-20261214-r103/`: gather
  copy default-result, separate branch-writeback and selected-result forms
  yield 151, 164 and 165 bytes against 146. The frame-only and simple
  clearing-lookup controls give 1974 bytes but lose five aligned instructions;
  the in-place complement controls also give 1974 with lower alignment.
  Naming the random radius expands gather tick to 2018. The visible-corner
  predicate leaves player bullet tick at 856/861. Referencing the float
  interpolation records shrinks lower ECL to 6930 and reduces agreeing starts
  to 34/67. Unsigned loader counts plus saved head reload give 446 bytes
  with 79/133 aligned instructions (baseline 461 and 111/133). Restore these
  controls rather than accepting extent-only improvements.
- Final incremental report `.analysis/gpt-web-20261214-r103/final.json`:
  168 owners, 147 local exact, 14 incomplete and seven mismatch. All 168
  verdicts, extents and matched counts agree with their corresponding
  baselines. Both ECL dispatch diagnostics are unchanged. All four artifact
  hashes verified. Input SHA-256:
  `cbbcfbd4c9b818d25a2794b1bdd69c53f1385c62f8870f0d84639279bfb6fb23`;
  EXE SHA-256: `5c56d02122b138108f95039bbe2057b007cfc3dbef8feb70417a961cf8b03906`.
  No newly closed complete owner, full-project cold replay or Factory acceptance.

## Latest r104 focused checkpoint

- `1a134bc` recovers the Item pool bounds from its actual array, the named
  season-item dispatch, readonly offscreen input and common free-list node
  initialization. The Item tick retains 3112/3100 bytes and 575/641
  normalized aligned instructions. The 259-byte `destroy_all`, 329-byte
  draw body and power pickups remain locally exact. The 151-owner scope
  preserves all corresponding earlier results.
- `cf24830` captures the replay chunk before the frame input and samples
  falling before rising, as in the original. Record tick retains 288/337
  bytes and improves normalized alignment from 48/87 to 49/87 instructions.
  The original still needs its aligned frame and saved receiver lifetime.
  All 43 related outcomes are preserved. Using typed end-pointer comparison
  together with separate edge scalars instead shrinks the owner to 271
  bytes and loses alignment; that control is restored.
- Restored controls in `.analysis/gpt-web-20261214-r104/`: popup draw input
  snapshots reach 1086 bytes but align only 130/243 instructions (baseline
  1087 and 140/243); active-only spacing and an early cursor are neutral.
  InterpStrange1 mode cursor expands 1232 to 1256 bytes despite improved
  normalized alignment (257/313 versus 201/313). Named axis mode and
  component return expand to 1245 and 1250 bytes with worse alignment.
  Item rising coordinate snapshots reach 3104 bytes but reduce alignment
  to 554/641. Naming the second spawn ANM receiver is neutral at 805/812.
  None of these extent-only or allocation controls is retained.
- Final incremental report `.analysis/gpt-web-20261214-r104/final.json`:
  202 owners, 177 local exact, 19 incomplete and six mismatch. All 202
  verdicts, extents and matched counts agree with corresponding baselines
  and retained reports. The upper ECL case report is unchanged. All four
  artifact hashes verified. Input SHA-256:
  `0539dc12054df01a0b8c4cf1d52655a1148559445821bdc85807ad7ae95209ae`;
  EXE SHA-256: `8a2804063d7c6b5f33922bd1ef29bef73a374350fb0d1fe08b3edd2bf9010246`.
  No newly closed complete owner, full-project cold replay or Factory acceptance.

## Latest r105 focused checkpoint

- `3a64d59` recovers the variable-length STD quad cursor shared by drawing,
  prototype creation and VM updates, distinguishes object and placement
  flags and names the existing ANM render mode/depth-write tests.
  `draw_layer` retains its 883-byte local pass, with the 246-byte start
  and 154-byte update owners unchanged. The 77-owner scope preserves all
  earlier verdicts. Expanding the stage fade allocation in place leaves
  `on_draw_03` at 1147/1144 bytes and 271/274 aligned instructions; the
  explicit allocation does not repair the stack cleanup and is restored.
- `5930d0d` recovers HUD bonus-digit handle traversal. `show_notice`
  remains 888/896 bytes with 229/266 normalized aligned instructions.
  Named handles and a separate created-result assignment do not improve
  the residual manager/counter allocation; the bool visibility control
  reduces alignment to 227/266. All 117 scoped results remain unchanged
  against corresponding earlier reports, including the checked power and
  extend-notice callers. Keep the retained cursor and word visibility state.
- `acfd74f` explicitly resolves primary color interpolation operands in
  B/G/R order. Applying this source form to both RGB interpolation cases
  expands `AnmVm::run` to 14181 bytes. The primary-only form retains its
  complete 14177-byte local pass and all 239 scoped verdicts.
- Other restored controls in `.analysis/gpt-web-20261214-r105/`: snapshot
  heap handle bit operations and reordered fields retain 227/235 matched
  bytes; they do not repair the discriminator copy. Pause snapshot slot
  capture before the entry expands 463 to 467 bytes, with alignment
  falling from 121/125 to 112/125. Sequencing the season-drop RNG arguments
  expands extra drops to 509 bytes and boss step to 2210 bytes; the latter
  aligns only 463/534 versus 489/534 for the retained 2195-byte owner.
  Keep the original source for these rejected controls.
- Final incremental report `.analysis/gpt-web-20261214-r105/final.json`:
  449 owners, 391 local exact, 43 incomplete and 15 mismatch. All 449
  verdicts, extents and matched counts agree with corresponding earlier
  and retained reports. Both ECL dispatch diagnostics are unchanged.
  All four artifact hashes verified. Input SHA-256:
  `6721a47458744778c6b60d27d84f18685084ebca178d35acd8ee44d688a98f89`;
  EXE SHA-256: `45a6fb7d7f3d9526eedb166dc4bacc917778a8b497e9c7009f1d32f2fb6f77f0`.
  No newly closed complete owner, full-project cold replay or Factory acceptance.

## Latest r106 focused checkpoint

- `0db885c` recovers the typed rectangle geometry test for curve-laser
  segments and the actual `LaserCurveInner` split-allocation input. The
  rectangle owner retains 1395/1411 bytes and 307/367 normalized aligned
  instructions. The explicit short-head cleanup return loses five aligned
  instructions at the same extent and is restored. All 147 scoped outcomes
  agree with the preceding reports where available; the circle cancellation
  and tick owners retain their complete 812- and 1305-byte local passes.
- `6bf9da1` records the fan's 31 outer points and 33 stored vertices,
  common radial-growth region and typed draw buffer. The 641-byte fan
  initialization and 23-byte draw callback remain locally exact; the tick
  remains 583/639 matched bytes. All 170 related outcomes are preserved.
- Restored controls in `.analysis/gpt-web-20261214-r106/`: manual BGM name
  copying reduces sound-thread matching from 1425/1428 to 1416/1428;
  an ID cursor expands it to 1448, and the pan accessor is neutral. A named
  preload-name slot gives 471/472 bytes but lowers normalized alignment
  from 121/147 to 107/147. Seen spell-page digit indexing is neutral;
  unseen indexing gives 1012 bytes with 242/268 aligned instructions
  versus 245/268 at 1016; the seen character-base pointer gives 1033 bytes.
  Typed strip/fan texture accessors reduce matches to 311/339 and 281/313.
  Explicit fan center components give 580/639, center U expansion gives
  635 bytes, loop V expansion is neutral, and a named origin accumulator
  expands to 652. These controls are not retained.
- Final incremental report `.analysis/gpt-web-20261214-r106/final.json`:
  237 owners, 189 local exact, 35 incomplete and 13 mismatch. All 237
  verdicts, extents and matched counts agree with applicable baselines
  and retained reports. Upper ECL dispatch diagnostics are unchanged.
  All four artifact hashes verified. Input SHA-256:
  `70f41bedbb6e0432d6b5e2ce0290a61312f9d2771cab362344bc093a773ce8fa`;
  EXE SHA-256: `4bf9f663a894ab3b2a002064bb75d67d05cd05c79ab1dccacf150efc13d50b87`.
  No newly closed complete owner, full-project cold replay or Factory acceptance.

## Latest r107 focused checkpoint

- `94ef3b1` replaces the scalar acceleration copy in `InterpStrange1::step`
  with a natural floating-point assignment and ordinary axis index.
  The 1232-byte baseline matched 1113 bytes, with 201/313 normalized aligned
  instructions. The retained 1231-byte candidate aligns 310/313, including
  the original ESI receiver and EDI per-axis cursor. This is a substantial
  instruction-level improvement, not a complete strict match: the extent
  is still one byte short. Remaining differences are the acceleration path
  at original +0x3d2 (target loads the updated initial word through EAX
  after computing velocity; candidate stores it early through XMM0) and
  the return sequence at +0x4b9 (Z load and XY load exchanged).
  All other outcomes in the 147-owner interpolation scope are preserved.
- `4ac733c` recovers readonly typed initialization parameters, including
  assignment through the common infinite-parameter base instead of an
  untyped memcpy. All four initialization bodies retain complete local
  passes (1132, 671, 1726 and 916 bytes). The 147-owner curve/caller scope
  is unchanged from r106. The first expanded audit request did not run;
  the existing affected-scope audit completed successfully instead.
- Restored controls in `.analysis/gpt-web-20261214-r107/`: the axis countdown
  retains 1232 bytes but drops to 1061 matched; naming both motion values
  gives 1231 bytes and 306/313 aligned instructions, while reference-based
  motion gives 1230 and 197/313. A vector rectangle form in curve damage
  shrinks 1397 to 1391 bytes but reduces alignment from 261/341 to 248/341.
  The sound-thread diagnostic remains 1425/1428 matched; its copy SIB and
  count/pan loop comparison remain unresolved. No sound source was changed.
- Final incremental report `.analysis/gpt-web-20261214-r107/final.json`:
  298 owners, 258 local exact, 30 incomplete and ten mismatch. All 298
  verdicts, extents and matched counts agree with the corresponding
  retained reports, including the intentionally improved interpolation
  owner. Both ECL dispatch reports are unchanged. All four artifact hashes
  verified. Input SHA-256:
  `632c0c709ccab71ab496dd892cc0c36e99f0e9df4ee1150b493bca38748878e6`;
  EXE SHA-256: `f49f22aecf073eea359eb95316de3da35b6d384a9bc5bfd654c99e028932b811`.
  No newly closed complete owner, full-project cold replay or Factory acceptance.

## Latest r108 focused checkpoint

- `998822a` closes `InterpStrange1::step` (0x4258b0) at all 1232 original
  bytes. Separating the whole-vector return from the per-axis loop first
  recovers the Z-before-XY return load (311/313 normalized instructions,
  extent 1231). Copying the updated scalar position word with `memcpy`
  before the next velocity store in that control recovers the original
  integer copy without exchanging the receiver and axis cursor registers.
  Both changes together give 313/313 aligned instructions and a complete
  strict local exact result. The other 146 interpolation-scope outcomes
  are unchanged. The r106 1113/1232-byte match and r107 one-byte-short
  candidate are superseded by this result. Do not remerge the return paths
  or reintroduce the old register-allocation workaround.
- `92b3025` recovers the shared Y delta in each segment equation and
  readonly orientation products. All 159 collision and caller outcomes
  are retained, including the 661-byte points predicate and the 400-byte
  circle predicate. Passing endpoints as four vector values instead
  gives 837/860 and 2275/2168-byte candidate extents and worsens alignment;
  that control is restored.
- `eba52e0` recovers readonly neighboring texels and typed row addressing
  for texture color bleed. `convert_texture` retains 2014/2014 bytes;
  all 26 loader and texture outcomes are unchanged. The typed template
  replacement for the whole macro expands the owner to 2230 bytes and
  changes reload_texture to 98 bytes, so it is restored.
- Remaining restored interpolation trials: velocity-before-position
  and position-before-velocity forms align 200 and 307 of 313 instructions;
  compound position assignment aligns 201. Separate returns with the
  velocity member written first align 310/313 and remain one byte short.
  One interrupted incremental build was resumed before comparison. The
  successful word-copy and return-path combination is retained instead.
  Supervisor setup was rechecked at 682/693 matched; no source change.
  All trial snapshots and logs are under `.analysis/gpt-web-20261214-r108/`.
- Final incremental report `.analysis/gpt-web-20261214-r108/final.json`:
  328 owners, 278 local exact, 34 incomplete and 16 mismatch. Among 327
  overlapping baseline results, only 0x4258b0 changes, from incomplete
  to exact. The additionally checked 982-byte line-intersection owner
  is exact but not a new reconstruction pass. Both ECL dispatch reports
  remain unchanged. All four artifact hashes verified. Input SHA-256:
  `702b49f23858ad407e55788ad2b588106bbd8883ec992e74b424a37c9a8ab64f`;
  EXE SHA-256: `0291c00814d37d2e61994f0d3553b5ed2ab43bca83158081759424b77d83af0c`.
  One newly closed local exact owner; no full cold replay or Factory acceptance.

## Latest r109 focused checkpoint

- `7f4048f` closes `SptResourceInf::load_ecl_data` (0x474530) at 523/523
  bytes and 182/182 normalized aligned instructions. Allocate the table
  independently in the first-load and merge branches, capturing the old
  table in the merge branch before replacing it. LTCG folds the allocation
  calls into the original common sequence and retains the post-copy null
  guard. The named new-table value with a shared allocation remains
  522 bytes and 106/182 aligned instructions. Keep the successful natural
  branch structure instead of introducing forced pointer accesses.
  All other results in the 137-owner ECL/Stage/Enemy scope are preserved.
- `4a508e1` removes the legacy register declarations and redundant start
  index alias in call_sub, retaining immutable decoded length and old
  stack-top inputs. The call owner stays 611/632 bytes with 136/177
  normalized aligned instructions. Binding the call-name record grows it
  to 626 bytes and reduces alignment to 120/177. Separate initial/ordinary
  local-frame branches give 620 bytes and 129/177. Both are restored.
- Other restored controls in `.analysis/gpt-web-20261214-r109/`: elapsed
  counter sampling and shared seconds result retain get_runtime at 330/332;
  fallback-first control retains 332 bytes but matches only 83. The initial
  sampling-helper compile used a nonexistent i64 typedef; the corrected
  LONGLONG trial compiled before comparison. The named bullet visibility
  test is neutral at 856/861. Upper ECL flag range traversal gives 21420
  bytes and 37/174 agreeing starts but worsens the 427, 502 and 503 sequences;
  the bounce rectangle aggregate retains 21404 bytes but reduces agreeing
  starts to 17/174, with mean drift 10.65. Neither is retained.
- Final incremental report `.analysis/gpt-web-20261214-r109/final.json`:
  172 owners, 152 local exact, 15 incomplete and five mismatch. All 172
  overlap the earlier reports; only 0x474530 changes, from incomplete to
  exact. `InterpStrange1::step` remains 1232/1232. Both ECL dispatch reports
  are unchanged. All four artifact hashes verified. Input SHA-256:
  `5c09b1178ab6c76a4c9638b79210905db3730a53a3a9f2ffc51e75d9cd2ee0a5`;
  EXE SHA-256: `445889e60466fac0306ee51cba0222be9ae5d7c935ae0ef8fd2cf5f1f184c7a5`.
  One newly closed local exact owner; no full cold replay or Factory acceptance.

## Latest r110 focused checkpoint

- `763d91b` closes `EnemyManager::kill_all_in_group` (0x41da30) at
  305/305 bytes and 72/72 normalized aligned instructions. Use ordinary
  list and next-link pointers and skip protected entries before testing
  group membership. This combination recovers the original EDI cursor
  and entry lifetime, EBX group value, next-link spill, and register
  restoration order. It removes the old volatile pointer and register
  declarations. The earlier 301-byte candidate aligned 60/72 instructions.
  All other results in the 137-owner ECL/Enemy/Stage scope are unchanged.
- `87e3ab9` shares the readonly protection predicate between all three
  enemy cleanup paths. The ordinary and grouped owners retain their
  complete local passes (298 and 305 bytes); the no-death-script owner
  remains 305 bytes against 301. All 137 scoped outcomes survive.
- Restored controls in `.analysis/gpt-web-20261214-r110/`: reversing the
  circle X addition is neutral at 696/700 matched; separating the circle
  return expands the owner to 732 bytes. Passing the loaded ANM and sprite
  records to the snapshot helper gives 466 bytes and 107/125 aligned
  instructions, versus the retained 463 and 121/125. The scoped raw boss
  damage calculation produces 2199 bytes and 476/534 aligned instructions;
  the branch-local life pointer produces 2208 and 475/534, both below the
  retained 2195-byte owner's 489/534. The no-death-script early filter is
  neutral, and explicit timer value updates expand it to 307 bytes with
  63/72 aligned instructions. Explicit alpha interpolation operands expand
  the ANM interpreter to 14237 bytes; either individual goal snapshot
  retains its extent but loses two matched bytes. Restore these controls.
- Final incremental report `.analysis/gpt-web-20261214-r110/final.json`:
  188 owners, 171 local exact, 15 incomplete and two mismatch. All 188
  overlap prior reports; only 0x41da30 changes, from incomplete to exact.
  The r108 and r109 complete passes (1232 and 523 bytes) and the 14177-byte
  ANM interpreter remain exact. Both ECL dispatch diagnostics agree after
  excluding relocated candidate addresses. All four build artifact hashes
  verified. Input SHA-256:
  `5fc4ed436dd6aa5911eef20f4aaee6c3ada11e1d59c65d31ca253e48108e48c0`;
  EXE SHA-256: `2e59118176034064f99f7619c5c441bba62a38096f52eaa50f52e0bb6d7a7f87`.
  One newly closed local exact owner; no full cold replay or Factory acceptance.

## Latest r111–r112 focused checkpoint

- `3e4aa92` recovers the stage timer update in `kill_all_no_set_death`
  (0x41db70). Sampling the speed once in the non-null branch and preserving
  the integer/fractional writeback recovers the complete 301-byte extent
  (previously 305) and 298/301 strict matched bytes. Only the whole-frame
  SSE register differs: target XMM0, candidate XMM1 at offsets 0x10d,
  0x116 and 0x124. The scaled branch and all other instructions agree.
  The incoming fraction-first trial was measured and restored; it gives
  305 bytes. The separate writeback, scaled-return, shared-integer and
  frame-result controls under r111/r112 give 312, 307, 312 and 301 bytes
  respectively. The frame-result and shared whole-frame entry controls
  retain 298/301; neither closes the last three bytes.
- `9375ed3` replaces legacy register declarations on moveRand/moveRandRel
  boundary inputs with readonly scalar values. All 137 scoped outcomes
  and every relative upper ECL case diagnostic survive. The earlier
  random-motion input trial gives 21396 bytes and mean drift 10.33;
  the retained bounds-only form retains 21404 and drift 7.57.
- The paired 2D interpolation natural-addition controls in r112 do not
  replace the existing volatile workaround: ordinary scalar addition
  gives 590/757 for each owner, explicit position copy 743/757, and a
  separate acceleration return 769-byte extents. Restore both complete
  757-byte local passes. The first baseline audit contained an incorrect
  unannotated address, corrected before the actual trials.
- Additional r111 controls remain in `.analysis/gpt-web-20261214-r111/`:
  sound queue/copy shapes, texture ID reads, text blur format test, sky
  interpolation, curve stepping, laser radius cancellation, and bomb
  vector writes. These do not replace the retained source. In particular
  the 1428-byte sound thread retains 1425 matched bytes and the 1164-byte
  curve state retains 962. The laser-radius filter reaches 119 bytes but
  matches only 59. Preserve the earlier code rather than counting extent
  alone as a complete pass.
- Final incremental report `.analysis/gpt-web-20261214-r112/final.json`:
  157 owners, 130 local exact, 16 incomplete and 11 mismatch. All 157
  overlap earlier reports; the sole changed verdict is 0x41db70,
  incomplete to mismatch (301 bytes, 298 matched). All four build
  artifact hashes verified. Both ECL dispatch reports retain their
  relative diagnostics. Input SHA-256:
  `7ea079f1a7804d5f22f22274cad065eb96d692c8a5cdbc25dcf5aa6caf5e384a`;
  EXE SHA-256: `c72441556825adfbdb693afac024f431423de5b86bddf6cee2b886b3184ca176`.
  No new full local exact owner, full cold replay or Factory acceptance.

## Latest r113 focused checkpoint

- `b84d438` recovers readonly sprite geometry inputs in the two independent
  straight-laser scale calculations, consistent with the infinite-laser
  inputs. The line tick retains 1435/1473 matched bytes; all 282 scoped
  outcomes agree with their baselines. Copying the entire old position before
  movement instead expands the tick to 1506 bytes (307/356 aligned
  instructions); using the SDK addition on the copied position gives 1493
  (332/356). Neither is retained.
- `7777835` names the readonly ANM entry header in `AnmLoaded::load_entry`,
  preserving the complete 247-byte owner and all 39 scoped outcomes. Binding
  the writable texture record at the same time shrinks the owner to 227
  bytes; the separate typed-record control is restored. The preload slot
  snapshot and explicit wait loop gives 148 bytes against 147.
- Restored controls in `.analysis/gpt-web-20261214-r113/`: timer null-first
  form retains 301 bytes but matches 224; sampled fraction, scaled local
  and whole-frame fraction forms retain the earlier 298/301. Spell page
  character reference gives 1030 bytes and 235/268 aligned instructions
  (baseline 1016 and 245/268); the seen-only digit index is neutral and
  unseen-only gives 1012 and 242/268. The season-item early filter expands
  extra drops to 506 bytes with poor alignment. The sound name copy cursor
  retains 1425/1428; counted pan loop shrinks to 1420 and aligns 354/379.
  The boss hit-damage initialization gives 2183 bytes and 469/534 aligned
  instructions; the shared subroutine restart gives 2199 and 476/534,
  versus retained 2195 and 489/534. Direct position/interpolator pointer
  selection in upper ECL moves mean case drift from 7.57 to 78.09; restore
  the existing source and pointer-to-member selection. None of these
  controls improves a complete strict result.
- Final incremental report `.analysis/gpt-web-20261214-r113/final.json`:
  326 owners, 281 local exact, 35 incomplete and ten mismatch. All 326
  overlap preceding reports with no verdict, extent or matched-count
  change. Both ECL relative case reports agree. All four build artifact
  hashes verified. Input SHA-256:
  `f2f19b071c549c6db0c54643528b95e0c9546e00e2f94a0f831cb9ab715c97b0`;
  EXE SHA-256: `a8ee5f2e8f139d0d6e7a3e45e0519595573769c65d5e6d91bdf264553a92b9dd`.
  No new full local exact owner, full cold replay or Factory acceptance.

## Latest r114 focused checkpoint

- `56e54a9` removes the legacy register declaration in moveVelTime and
  recovers readonly interpolation mode, initial speed and duration inputs.
  The 137-owner ECL scope is unchanged. The complete upper dispatch retains
  21404 bytes, 20/174 agreeing primary starts and mean drift 7.57.
  The hide-only ANM cursor control retains the owner extent but reduces
  case 502 alignment from 0.9655 to 0.6429 and changes the case 503 span.
  Keep the indexed traversal rather than that cursor.
- `c13e648` uses readonly typed character and status section payloads after
  the existing section validation. The full 374-byte scorefile loader and
  all 55 related outcomes remain unchanged. Capturing the compressed data
  pointer before decryption in the combined control gives 373 bytes;
  restore the original cursor lifetime while retaining the record types.
- Restored controls in `.analysis/gpt-web-20261214-r114/`: the timer
  null-first branch yields 224/301; the sampled fraction, scoped scaled
  value and compound fraction controls retain 298/301. The snapshot heap
  discriminator bitfield update expands 235 to 251 bytes. The callback-local
  count gives 643/650 and early exits give 603/650; keep the 647/650
  snapshot read. ANM count-loop guard with saved owner fields gives 433
  bytes, but only 77/133 aligned instructions (retained 461 and 111/133).
  The shared texture downscale predicate, with either inline form, loses
  the two existing 572- and 459-byte texture-loader passes. Restore it.
  Player damage target-ID capture is neutral at 767 bytes; common boolean
  and integer intersection results give 751 and 744 bytes with worse
  alignment. Runtime clock-sample union retains 323/332, not 330/332.
  The guarded direct laser radius traversal retains 109 bytes against 119.
  These trials do not improve a complete strict result.
- Final incremental report `.analysis/gpt-web-20261214-r114/final.json`:
  225 owners, 193 local exact, 23 incomplete and nine mismatch. All 225
  agree with corresponding earlier or newly measured pre-edit baselines.
  Both ECL relative case reports agree. All four build artifact hashes
  verified. Input SHA-256:
  `ba4f0985dade7f63b341fce279c62b5dd80ffd88dc2a9a223318d42bfdaf23cf`;
  EXE SHA-256: `7ad215bf1d4460f3826ee6a238acae020032259cf5a76ff9036a9e969ff3fc66`.
  No new full local exact owner, full cold replay or Factory acceptance.

## Latest r115 focused checkpoint

- `93d4162` recovers the two planar hit-distance offsets in
  `collision_line_rect` (0x404600). The complete 947-byte owner improves
  from 707 to 723 strict matched bytes, with 205/223 normalized aligned
  instructions. The distance comparison and remaining return path now
  agree with the target instruction sequence. The 159-owner collision
  and caller scope preserves every other verdict, extent and matched
  count. Remaining differences lie in the position-pointer lifetime
  and endpoint construction schedule before the intersection loop.
- `034ef17` sets the split curve continuation's sound, source nodes and
  source time before its segment count. This recovers two more normalized
  aligned instructions in 0x4397d0 (307 to 309 of 367), retaining its
  1395-byte candidate against 1411. The 147-owner curve scope has no
  strict-result changes. This is a local instruction improvement, not
  an exact owner or a measured strict-byte gain for that function.
- Restored controls in `.analysis/gpt-web-20261214-r115/`: sound preload
  name cursor and memory branch yield 471 and 474 bytes with 107 and 113
  aligned instructions out of 147 (baseline 473, 121/147). Anchoring the
  integer arithmetic label at ADD is neutral. Ring aggregate initialization
  gives 7050 bytes and only 14/67 agreeing starts; shared NOTF output gives
  7042 and 22/67. Restore the 7046-byte, 39-start lower interpreter.
  Segment equation input capture gives 862 bytes and 121/216 aligned
  instructions, below the 863-byte baseline's 126. Typed line endpoints
  and direction vector both shrink the line owner to 940 bytes; the
  rectangle center offset gives 2142 bytes and 325/479 aligned instructions
  versus 2148 and 330/479. Restore those controls while preserving the
  successful line-hit offset and curve continuation changes.
- Final incremental report `.analysis/gpt-web-20261214-r115/final.json`:
  223 owners, 184 local exact, 26 incomplete and 13 mismatch. All 223
  overlap earlier reports; only 0x404600 gains matched bytes (707 to 723).
  Both ECL relative case reports agree. All four artifact hashes verified.
  Input SHA-256:
  `a306fdf410a0fcd51270b1cc468ede38a2c022dfe56ab41ca421d936d28ca527`;
  EXE SHA-256: `d53aabb22b80e4ece6d4d5cdabe5b101fdcbd4ccd9db7cd1e2d3ca8a4ee65ad2`.
  No new full local exact owner, full cold replay or Factory acceptance.

## Latest r116 focused checkpoint

- `b438e2f` captures the packed texture index after flushing sprites in
  `AnmManager::render_sprite_2d` (0x465280), then decodes both parts from
  the captured word. The 1936-byte candidate against 1937 retains its
  extent and improves normalized instruction alignment from 328 to
  333 of 420. The 238-owner drawing and caller scope preserves every
  strict outcome. Explicit UV origin/span/scroll inputs improve alignment
  further (342/420; combined with the packed index, 347/420), but expand
  the owner to 1944 bytes. Preserve those experiments for a future UV
  layout recovery rather than retaining the increased boundary difference.
  Wide color channels shrink the owner to 1892 bytes and align only
  301/420. The UV scalar helper is 1936 bytes and 326/420. A typed cached
  texture record alone retains 1936 and 328/420. Restore these controls.
- `2b6efc6` recovers readonly neighbor pointers in both text color bleed
  formats and a readonly source sample cursor in alpha blur; the combined
  transparency/column guard preserves the original short circuit. The
  933-byte bleed and 389-byte blur candidates retain 187/331 and 85/124
  normalized aligned instructions respectively. The row-byte-offset
  control gives 391 bytes and 80/124, so that expression is restored.
  The 129-owner text scope has 124 unchanged overlapping results and
  five additional measured local passes, not new reconstruction passes.
- Other restored controls in `.analysis/gpt-web-20261214-r116/`: the line
  endpoint center-component and direction-order variants retain 723 and
  722 of 947 matched bytes, with 201/223 aligned instructions (retained
  205/223). Capturing the curve continuation time separately retains
  1395 bytes and 309/367. The direct typed piercing index gives 41 bytes
  against 39; copying the six effect callbacks as a block gives 141 and
  136 bytes against 171 and 180, respectively. Keep the existing field
  updates. None of these controls improves a strict owner result.
- Final incremental report `.analysis/gpt-web-20261214-r116/final.json`:
  368 owners, 305 local exact, 47 incomplete and 16 mismatch. All 362
  overlapping prior outcomes retain verdict, extent and matched count.
  Six additional measured owners are already exact, not new closures.
  The r115 line and curve improvements survive. Both ECL relative case
  reports agree. All four artifact hashes verified. Input SHA-256:
  `e99cbe72f6eebd341ec803e0f38a3111de675efe26920599a31808ccb186c104`;
  EXE SHA-256: `d43da15e4f231505af6bf6cfb5d75410c12754f6281cf71b8994af73dabc09bc`.
  No new full local exact owner, full cold replay or Factory acceptance.

## Latest r117 focused checkpoint

- `7369137` isolates the horizontal UV origin, extent and scroll inputs in
  `AnmManager::render_sprite_2d` (0x465280). Both horizontal scaled-edge
  instruction sequences now follow the original operand roles. Normalized
  alignment improves from 333 to 347 of 420 instructions. The candidate
  expands from 1936 to 1944 bytes against the 1937-byte target. This is an
  intentional partial-source checkpoint with an extent tradeoff, not a
  strict-byte gain or an exact closure. The other 237 scoped drawing
  outcomes are unchanged. The vertical-only form is neutral; the last-X
  control gives 1940 bytes and 339/420. Wide RGB inputs give 1908 bytes
  and 312/420, while the four vector-corner outputs give 1996 and 298/420.
  Preserve the horizontal sequence while investigating the remaining
  vertical UV and inherited-color stack lifetimes.
- `376fc51` removes legacy register declarations from the line laser
  circle-cancellation center and EX instruction index. The ordinary
  readonly inputs preserve all 147 outcomes in the affected laser scope.
- Rejected controls under `.analysis/gpt-web-20261214-r117/`: the Marisa
  beam world-position early return shrinks 595 to 580 bytes and reduces
  alignment from 99/150 to 93/150. The local vector form is neutral.
  Branch-local laser allocation remains 248/252 bytes. Curve-state sum
  inputs, SDK step, displacement, straight components and initial-step
  variants give 1167, 1160, 1166, 1158 and 1174 bytes respectively;
  reversed translation retains 962/1164. Preserve the 1164-byte extent.
  Supervisor filter return is neutral at 682/693; camera-first return
  shrinks to 689 bytes. Using the common tick/free-node initializer alone
  reduces BulletManager::initialize to 299/315 and 300/315 matched bytes;
  both controls are restored to the earlier complete 315-byte pass.
- Final incremental report `.analysis/gpt-web-20261214-r117/final.json`:
  291 owners, 242 local exact, 34 incomplete and 15 mismatch. All overlap
  earlier results; only 0x465280 changes extent (1936 to 1944), with its
  incomplete verdict unchanged. No other extent, matched count or verdict
  changes. Both ECL relative case reports agree; all four artifact hashes
  verified. Input SHA-256:
  `5b34ee1eb206d28aa4c0893d0d3080755e23f61148b04cb6220b8bc685154601`;
  EXE SHA-256: `f49fa54eff14a079d687c7331b5f62e58304cdb636f884fc90c430170e74b822`.
  No newly closed local exact owner, full cold replay or Factory acceptance.

## Latest r118 focused checkpoint

- `5e76610` uses the actual `RpyFrameInput` array for stage frame counts,
  input byte lengths, and replay serialization. The 2058-byte save owner
  retains 559/570 normalized aligned instructions against 2061 bytes.
  The other 79 scoped replay and I/O results are unchanged. Reading the
  stored header length for `user_offset` gives 2069 bytes and 501/570;
  an advancing output pointer gives 2074 bytes and 493/570. A scoped
  snapshot and frame count is neutral. The complete frame assignment in
  `on_tick_record` retains 288 bytes but drops alignment to 43/87.
  Preserve the typed counts and original separate frame stores.
- `ae80fdb` recovers the guarded circle segment countdown traversal.
  The 588-byte owner retains 570 matched bytes and 163/164 aligned
  instructions. All 208 scoped outcomes are unchanged. Explicit angle
  limits and computing the next angle immediately after the polar call
  are neutral; neither changes the three initial loads at +0x96..+0xaa.
  Retain the existing wrap helper and countdown.
- `TitleInf::do_title_screen` still matches 3963/3964 bytes, with only
  +0xa8 different. Naming either initial creation result fails the
  reviewed switch mapping at the same extent; a banner creation helper
  reproduces the one-byte residual. All these controls are restored.
  Assigning the actual performance-counter delta into `now.QuadPart`
  expands get_runtime to 338 bytes and is restored. The incoming r117
  curve initialization and vertical UV trials were measured and restored
  without overwriting the retained horizontal UV and laser input commits.
- Final incremental report `.analysis/gpt-web-20261214-r118/final.json`:
  373 owners, 309 local exact, 47 incomplete and 17 mismatch. All 373
  overlap corresponding baselines with no strict-result change. The
  r117 renderer retains 1944 bytes and 347/420 aligned instructions;
  both ECL relative case reports agree. All four artifact hashes verified.
  Input SHA-256:
  `0f588a5704e50a9eb0da0db58a9ba09fe330dd47c35087409cd3a2ec06a0b02c`;
  EXE SHA-256: `3dec2629ec79cfee1ca3767c6352d2c1733edae17fe0bdcc6bc74befe23d9669`.
  No new full local exact owner, full cold replay or Factory acceptance.

## Latest r119 focused checkpoint

- `88d8f28` recovers the wave amplitude input and horizontal displacement
  operand order in `StageInner::step_fog` (0x40c4a0). The 2172-byte
  candidate against 2156 improves normalized alignment from 486 to 490
  of 522 instructions. All 77 scoped stage and caller results are unchanged.
  Moving the disc radius squared outside the inner loop retains 2172
  bytes but drops alignment to 394/522. Named color channel differences
  expand the owner to 2185 bytes and align 408/522. Both are restored.
- `7ea0eaa` names the packed texture slot and entry and selects the actual
  readonly image record in the vertex strip and fan draws. They retain
  316/339 and 309/313 matched bytes respectively. The complete typed
  handle-copy control gives 311/339 and 281/313 and is restored. The
  device/vtable register pair remains exchanged. All 192 scoped drawing
  outcomes are unchanged. The screen-copy slot/index control is neutral
  at 121 bytes and 27/42 aligned instructions; restored. One initial
  focused audit used an unannotated address and was corrected before
  measurement. The bullet cleanup baseline remains 297/300 bytes.
- Final incremental report `.analysis/gpt-web-20261214-r119/final.json`:
  218 owners, 175 local exact, 33 incomplete and ten mismatch. All 218
  agree with their corresponding baselines. Both ECL relative case reports
  agree. All four build artifact hashes verified. Input SHA-256:
  `a2696649803d244f7283574f078dc1074a07406cf25e136cfb81fa7428bd7873`;
  EXE SHA-256: `effbd66f3c626b588e7feec9d7e68f34506663e3bb9f136d6e1ca48884ee9683`.
  No newly closed local exact owner, full cold replay or Factory acceptance.

## How to resume

Use repository ID `th16` and analysis provider `th16-ghidra`. The existing
Wine prefix, reference checkout, Ghidra project and incremental object graph
are intact. Inspect `git status --short --branch` before editing. Preserve
and understand any dirty work rather than resetting it. Keep changes in
ordinary C/C++; do not introduce ASM, padding, forced stores, dead locals,
or Oracle exceptions to improve a score. Existing compiler-context
workarounds are legacy dependencies, not a pattern to extend.

Build incrementally, then compare complete owners in the edited units and
known affected callers. For example:

```sh
scripts/repo-python scripts/build.py
scripts/repo-python scripts/audit-reference.py \
    --address 0x43ef20 --address 0x43f0f0 --address 0x44a700 \
    --json .analysis/pause-followup.json
```

The full *handoff scope*, not a full-project cold replay, is available as:

```sh
scripts/repo-python scripts/audit-reference.py \
    $(cat .analysis/handoff-ready-20261214/addresses.txt) \
    --json .analysis/handoff-followup.json
```

Use smaller affected scopes for routine trials. Include complete switch
ownership, EH, linked fields and affected exact callers. Compare each new
report to the relevant input-matched baseline; do not use stale candidate
addresses. Rebuild after restoring rejected source. Use coherent local
checkpoints named `gpt-web: ...`; save substantive improvements promptly and
make several meaningful checkpoints per working session. Push only when
requested. Never commit private game binaries, reports, toolchain or build
artifacts.

## Active large owners

In this table, “extent” means candidate/target length, not matching bytes.
“Matched” means strict local matched bytes within a complete owner.
Normalized instruction alignment is diagnostic only.

| Target address / owner | Current frontier | Next useful question |
| --- | --- | --- |
| 0x41dcb0 `EnemyData::ecl_run_over_300` | extent 21404/21408; primary table +19972 vs +19976; 702 remap bytes unchanged; 20/174 primary starts agree, mean absolute drift 7.57 | Preserve the SDK vector add for MOVE_RESET (427, 292 bytes, all normalized instructions align) and the restored 150-byte 416/417 span. Recover the 502 loop alignment and 560 near exit without undoing those paths. Stack homes in 619/622 and 425/426, and the 441/443 angle result, remain open. [Upper ECL](knowledge/ecl-boss-eh.md) |
| 0x472030 `EclRunContext::ecl_run` | extent 7046/7046; 39/67 primary starts agree, mean drift 12.15; switch mapping incomplete | Integer shared tails: ADD and EQ should own their pushes, NOT joins EQ's SETE, SUB and BIT_AND branch widths. Restore the EQF/NEQF regressions; POINT_ROTATE is recovered in r89. Retain the typed shared stack operations and recovered extent. [Lower ECL](knowledge/remapped-owner-scopes.md) |
| 0x441cf0 `Player::move` | matched 1228/1676 (not the older 1036) | Preserve focus effect creation, right-turn/right-idle shared tail and named velocity conversions. Focus scaling merges two adds; turn-path experiments with 346/362 aligned instructions still fail the boundary. [Player geometry](knowledge/player-tick-geometry.md) |
| 0x442560 `Player::on_tick_body` | matched 2980/4540 | Preserve geometry span +0x8f5 and clock span target +0xf00, candidate +0xf01. Recover real clock and box value lifetimes. [Player geometry](knowledge/player-tick-geometry.md) |
| 0x44b5f0 `TitleInf::do_title_screen` | matched 3963/3964 | Only first-show banner's return storage at +0xa8 differs (candidate 24, target 28). Do not waive the older ratchet. [Title context](knowledge/title-menu-compiler-context.md#share-only-the-recreation-return-slot) |
| 0x40b3b0 `StageInner::run_std` | extent 3204/3204, unresolved EH linkage; second table starts two bytes early | Preserve the captured fractional clock input and typed instruction traversal. Recover the remaining timer schedule, vector stores and EH graph. [Stage linkage](knowledge/ending-initialize-compiler-context.md) |
| 0x41c330 `EnemyData::step_logic` | extent 2195/2207; target raw/selected/scaled damage in ESI/EBX/ECX, candidate in EBX/ESI | Observe selected-damage allocation through the statistics branch; early-life, recorded-alias, bonus-temporary and function-scope controls are restored. [Boss damage](knowledge/camera-sky-and-boss-query-trials.md) |
| 0x410550 / 0x410de0 Reimu orb update / bomb tick | matched 959/1148 and 937/1145 | Orb receiver EDI vs ESI, orbit center copy and timer write order; update caller context. Avoid repeating the center-value and pointer-scope controls. |

## Leaf and medium-size leads

| Target address / owner | Current frontier | Evidence |
| --- | --- | --- |
| 0x43ef20 `PauseMenu::take_snapshot` | extent 463/464; 121/125 normalized instructions vs 103/125 before r85 | Original 0x30 frame, both rectangles, VM/surface and handle/source slots recovered. Remaining texture entry/source register scheduling around +0x144. [Snapshot context](knowledge/pause-menu-compiler-context.md) |
| 0x41d700 `EnemyDrop::eject_extra_drops` | matched 497/500 | Origin X vs scaled X register selection. Ordinary vector copies and earlier volatile removal fail; inspect real value lifetimes. [Drop inputs](knowledge/enemy-drop-offsets.md) |
| 0x403110 `PosVel::step` | matched 696/700 | Circle X operand order. Adding even a mode bitfield to PosVel loses the 1692-byte exact `EnemyData::step_interpolators`; r87 restores it. [Motion context](knowledge/bullet-compiler-context.md#common-motion-arithmetic-controls) |
| 0x46f720 `AnmManager::allocate_snapshot_vm` | matched 227/235 | Heap discriminator copy before member store. Packed/local/bitfield assignment variants fail. [Discriminator](knowledge/anm-snapshot-discriminator.md) |
| 0x46ffb0 `AnmVm::load_from` | matched 647/650 | Coupled stack homes for the reader and callback pointer. [Snapshot read](knowledge/anm-snapshot-read-inputs.md) |
| 0x4456d0 `Player::tick_bullets` | matched 856/861 | Stack colors for the VM and age counter. [Player bullet age](knowledge/player-bullet-age-compiler.md) |
| 0x474530 `SptResourceInf::load_ecl_data` | closed locally in r109, 523/523 | Separate first-load and merge allocation branches recover the original null guard and register allocation. [ECL loader](knowledge/ecl-resource-loader.md) |
| 0x46c8b0 `AnmManager::reload_texture` | extent 100/101 | Reload the current texture after Release; receiver and input allocation remain open. [ANM loader](knowledge/anm-loader-compiler-inputs.md) |

Other remaining owners are in the live scoped report and [roadmap](ROADMAP.md).
A small byte gap does not guarantee an easy fix; avoid spending every session
on the same register tie. Balance a substantial owner with an independent
leaf. Read the existing failed controls before changing source.

## Recent recovered source and guard owners

The recent checkpoints are searchable by commit subject. In particular,
`d5cdc09` and `8a52fdf` recover Player movement and the shared animation restart;
`3262998` closes the 129-byte title child interrupt/run helper; `ad88663`
and `27f3a81` recover STD command and camera operands; `28a37b0` recovers
snapshot storage reuse; `09edd4f` restores MOVE_RESET vector addition.
The latter has an explicit whole-owner extent tradeoff (21408 to 21404).
`bddda91`, `7c8cd47`, and `1caca82` recover ECL variable-length operands
and shared raw pops without adding matching bytes. Do not describe all of
these as new exact owners.

Keep these verified local passes when changing shared code:

| Guard | Complete bytes |
| --- | ---: |
| `AnmVm::run` 0x45f980 | 14177 |
| `TitleInf::interrupt_child_and_run` 0x44a700 | 129 |
| `TitleInf::update_options_cursor` 0x44c8c0 | 5034 |
| `PauseMenu::tick_open` 0x43f980 | 4676 |
| `AnmLoaded::copy_vm_and_run` 0x40d460 | 48 |
| `AnmVm::world_pos` 0x40e490 | 297 |
| `AnmManager::store_snapshot_of_vm` 0x46f810 | 216 |
| `EnemyData::step_interpolators` 0x41bb50 | 1692 |
| ECL float getters 0x473d40 / 0x473ef0 | 244 / 229 |
| ECL given integer getter 0x473e40 | 175 |
| ECL typed pops 0x473fe0 / 0x474090 / 0x474180 / 0x474240 | 171 / 229 / 179 / 229 |

The r87 union conversion of float stack payloads loses two exact pop owners;
the SETF shared pop changes the SETF schedule even though extent is stable.
Only the ADDF/SUBF/NEGF shared raw-word helper is retained. Source
reconstruction and code matching are distinct measures.

## Evidence locations

The latest r84–r87 retained reports and images, all source trial snapshots,
case listings and diagnostic scripts remain live. Older bulky reports and
images were archived losslessly; see [ARTIFACTS.md](ARTIFACTS.md) for the
verified archive and its manifest. In particular the reusable scripts are
`.analysis/gpt-web-20261214-r48/owner-score.py` and
`.analysis/gpt-web-20261214-r65/{case-report,lower-cases}.py`.
Use original and candidate image/JSON pairs from the same checkpoint.
Older pre-December-14 private archives listed in historical docs are not
present here; do not assume their raw payload can be restored.

## 2026-12-15 session checkpoint

Two source/analysis checkpoints were committed on `main`: `ace6b7e`
makes the ANM reload image input read-only (`const void *`); `b07badd`
records the focused upper-ECL, boss-damage and motion-leaf experiments.
The reload type correction builds but does not change the 100/101-byte
owner. No cold replay was run.

Current large-owner frontiers remain:

- `EnemyData::ecl_run_over_300` (`0x41dcb0`): 21,404/21,408 bytes;
  20/174 primary case starts agree. A memberwise Bezier-vector trial
  restores total extent and the 560 case span but worsens dispatch
  mapping; it is restored. The MOVE_RESET body is 292 bytes and
  instruction-aligned. Keep the 702-byte remap and prior exact owners.
- `EnemyData::step_logic` (`0x41c330`): 2,195/2,207 bytes. Moving
  `life_damage` to block or function scope does not change the raw vs.
  selected damage register roles.

Current leaf frontiers remain:

- `PosVel::step` (`0x403110`): 696/700; target loads polar offset X
  before velocity X, candidate reverses those register roles.
- `EnemyDrop::eject_extra_drops` (`0x41d700`): 497/500; reversing
  the source addition operands does not alter origin/scaled-X allocation.
- `AnmManager::reload_texture` (`0x46c8b0`): 100/101; read-only input
  typing is committed, but the target EBX/EDI/ESI schedule remains open.
- `AnmManager::allocate_snapshot_vm` (`0x46f720`): 227/235; target
  copies EAX to ECX before publishing the discriminator, candidate
  does so after. Do not repeat the scalar-local or `AnmId *` trials.
- `PauseMenu::take_snapshot` (`0x43ef20`): 463/464; frame, rectangles
  and handle/source storage are retained; texture-entry register
  scheduling remains unresolved.

The detailed negative and positive observations are in
`knowledge/ecl-boss-eh.md`, `knowledge/bullet-compiler-context.md`,
`knowledge/anm-loader-compiler-inputs.md` and
`knowledge/anm-snapshot-discriminator.md`. Continue with new source
lifetime hypotheses and focused owner/caller audits; do not retain
the rejected trials as if they were progress.
