# TH16 next-agent handoff

Updated 2026-12-05. Start with [AGENTS.md](../AGENTS.md) and the shared
Factory workflow. Both the ECL integer getter and large dialogue interpreter
are locally exact. The current
`build/reference-candidate/` graph is ready for incremental work.

## Newly closed ECL getter

`EclRunContext::get_int_arg_given_value` (0x473E40) now has complete
175-byte raw equality with the independently bounded target. The
conditional typed member peek, modeled on the analogous TH20 interface,
writes the decoded payload into the incoming value parameter. See
[closure and controls](ECL_INT_ARG_ADDRESSING.md#closed-conditional-typed-peek)
and `.analysis/ecl-argument-input/peek-exact-live/full-unit-audit.json`.
The local scope has 21 exact and three previously incomplete owners.
This is not Factory acceptance.

The dialogue interpreter also closed in the same session. The 107-owner
combined comparison is `.analysis/gui-run-focus/xy-exact-final/audit.json`.

## Verified starting point

The handoff report is `.analysis/handoff-ready-20261203/strict.json`, with
`scope.txt` beside it: **173 exact, 3 mismatch, 22 incomplete** across 198
owners in the Gui, Bullet, Title and Pause scopes. The incremental rebuild
restored raw `.text` and PE relocations to the pre-Gui-trial image. Prior
verdicts in those scopes still hold. In particular:

| Complete local owner | Bytes | Linked fields | Finding and original focused report |
| --- | ---: | ---: | --- |
| `GuiMsgVm::run`, `0x42a1d0` | 4,780 | 255 | [In-place XY scale](knowledge/dialogue-position-array-exact.md#closed-scale-the-existing-xy-view-in-place); `.analysis/gui-run-focus/xy-exact-final/audit.json` |
| `EclRunContext::get_int_arg_given_value`, `0x473e40` | 175 | 0 | [Conditional typed peek](ECL_INT_ARG_ADDRESSING.md#closed-conditional-typed-peek); `.analysis/ecl-argument-input/peek-exact-live/member-audit.json` |
| `Bullet::run_ex`, `0x413860` | 5,436 | 143 | [Explicit ANIM advance](knowledge/bullet-compiler-context.md#keep-the-anim-advance-explicit); `.analysis/bullet-run-ex-focus/anim-final.json` |
| `TitleInf::do_player_data`, `0x452330` | 2,304 | 159 | [Contiguous scancode runs](knowledge/title-menu-compiler-context.md#use-a-run-for-contiguous-scancodes); `.analysis/title-roi/consecutive-map-final.json` |
| `PauseMenu::tick_open`, `0x43f980` | 4,676 | 306 | [Name-copy addressing](knowledge/pause-menu-compiler-context.md#close-the-two-name-copy-addresses-together); `.analysis/pause-roi/final.json` |
| `AnmVm::run`, `0x45f980` | 14,177 | 583 | [Shared writeback and advance](knowledge/interpreter-and-laser-complete-owner-trials.md#share-the-scalar-writeback-and-advance); `.analysis/anm-large-owner/run-exact.json` |

The [README chart](../resources/progress.svg) summarizes a full local audit
of the annotated candidates, not the full target inventory.
`.analysis/current-scan.json`, `.analysis/reference-audit.json` and
`config/reference-functions.csv` are older snapshots.
[Refreshing the chart](REFERENCE_IMPORT.md#refreshing-the-progress-chart)
does not update those files. The shared Factory snapshot is inventory-only.

## Next large-owner lead

Continue the [ECL boss interpreter](knowledge/ecl-boss-eh.md) at
0x41DCB0 until it is exact. Its target extent is 21,408 bytes; the
current source checkpoint emits 21,460 bytes, incomplete. The 174 main
dispatch groups and all 702 remap bytes agree. Positioned ANM opcode 338
now has the original coordinate calculation and 337-byte span. Shot
opcode 601 has the target normalized instruction sequence and a
232-byte span against 231. The four laser origins use ordinary vector
sums and no added volatile reads. Their packed XY stores are still
branch-local. The original line/curve, infinite and beam parameter
records have different overlapping stack bases; the current union
forces one base, while separate locals in the current compiler graph
grow the frame to 0xe54. Follow actual StackPack lifetimes before
altering that storage again. See
`.analysis/ecl-boss-focus/et-on-20261205/all-vector-clean.json` and the
adjacent case diagnostic. The latest receiver-lifetime checkpoint is
`.analysis/ecl-boss-focus/protect-range-20261205/manager-local.json`:
21,460 bytes with a 633.391 normalized case diagnostic, still incomplete.
The four-record StackPack control shows mutual interference among all
four parameter objects, so their independent lifetimes alone cannot
recover the original common ending address. The previously closed
getters and GUI owner remain exact in the focused scope.

Other leads: [title-screen copy and scheduling](knowledge/title-menu-compiler-context.md),
[replay header writes](knowledge/replay-save-inputs.md#separate-pointer-reads-from-the-size-read)
and [line laser inputs](knowledge/line-tick-inputs.md). The [roadmap](ROADMAP.md)
and [knowledge index](knowledge/README.md) cover the other subsystems.
Dated handoffs preserve historical trials and counts.

## Preserve during takeover

- Inspect and preserve existing worktree changes before editing. Resolve
  outstanding source experiments against the focused baseline instead of
  skipping dirty files. Preserve useful rejected source snapshots and the
  archived AnmVm inline experiment.
- Keep private inputs, the current incremental graph and the verified
  evidence bundles listed in [ARTIFACTS.md](ARTIFACTS.md). Restore archived
  native files before rerunning their observer scripts.
- Build and audit serially. Use `nice -n 10` and cap CPU affinity as needed.
  Compare complete affected owners, including linked fields, switch/EH
  ownership and known consumers. Do not add padding, dummy locals or volatile
  reads to steer codegen. Prose edits need only diff review.
- Keep coherent local commits with `gpt-web:`; push only on request.

## 2026-12-07 checkpoint — TH16 ECL boss remains unresolved

Correction: the prior `exact` label in commits `d2c6cb1`/`fedca33` was wrong. The focused incremental audit of the committed source is incomplete: candidate PDB owner **21,396 bytes** versus target **21,408**, frame `0x4d0` versus `0x478`, Fog cleanup pointer `EBP-0x470` versus `EBP-0x420`, and EH handler cookie operand `[edx-0x4dc]` versus `[edx-0x484]`. See `docs/knowledge/ecl-boss-eh.md`, `.analysis/ecl-boss-focus/stack-lifetimes-20261207/restored-head-audit.json`, and `.analysis/ecl-boss-focus/stack-lifetimes-20261207/restored-head-c2/events.jsonl`.

Keep the focus on `EnemyData::ecl_run_over_300` (`0x0041DCB0`). The typed union's C2 base is `EBP-0x414`; original line/curve/infinite/beam views are at `-0x3e8`, `-0x3e8`, `-0x408`, and `-0x3e4`. The current tail views are all 12 bytes too low. The original `FUN_00411860` initializes the 0x378-byte infinite-laser record and sets speed 8.0 at +0x2c. Investigate StackPack lifetimes/declaration order and the Fog temporary; do not replace the union with four address-taken locals (C2 forms a clique and grows the frame to 0xe54). No padding, dummy locals, volatile reads or assembly. Do not move to another owner until this function passes the focused exact audit.

## 2026-12-09 — active ECL boss checkpoint

Keep `EnemyData::ecl_run_over_300` at `0x0041DCB0` as the sole active
function. The latest [ANM return lifetime checkpoint](knowledge/ecl-boss-eh.md#2026-12-09--confirmed-anm-getter-order-and-returned-id-lifetime)
builds a 21376-byte owner (target 21408) with the original 0x478
frame and -0x484 EH handler node. The Fog saved pointer is still
EBP-0x43c, rather than -0x420. Strict owner audit is incomplete.
The positioned/ordinary ANM entry offsets agree, and the ROTATE body
has a matching normalized instruction sequence, not raw equality.
Continue this owner; use the incremental build and focused audit in
`.analysis/ecl-boss-focus/dec09-anm-return-value-lifetime/`.

## 2026-12-09 — ECL laser kind and SPELL traversal follow-up

Keep EnemyData::ecl_run_over_300 (0x0041DCB0) as the sole active
owner. Current candidate extent 21424, target 21408; frame 0x478
and EH handler node -0x484 match, Fog pointer -0x43c still differs
from -0x420. SPELL entry matches; normalized case ratio 0.93617.
The focused strict audit is incomplete. The curve/beam type values
are verified by original ECL callers and initializers. See
docs/knowledge/ecl-boss-eh.md and
.analysis/ecl-boss-focus/dec09-followup-final/ for the retained
build and rejected source experiments. Continue the same owner.

## 2026-12-09 — indexed spell source traversal checkpoint

Keep `EnemyData::ecl_run_over_300` (0x0041DCB0) as the only active
function. Current source commit `e882e8f` builds a 21424-byte owner
with the original 0x478 frame, -0x484 EH handler operand and matching
702-byte remap. The SPELL case now has the original displacement-based
indexed loop generated from ordinary C++ source-pointer traversal.
Fog cleanup still loads EBP-0x43c (target -0x420); scratch base and
SPELL destination are 0x2c bytes above their target positions.
Strict owner audit is incomplete. See
[the measured decoder checkpoint](knowledge/ecl-boss-eh.md#2026-12-09--indexed-spell-output-with-source-pointer-traversal)
and `.analysis/ecl-boss-focus/dec09-followup-checkpoint/`.
The separate and larger spell-buffer controls failed the frame/EH
checks; preserve their evidence, not their speculative source.

## 2026-12-09 — independent SPELL and movement-Z checkpoint

Focus only on EnemyData::ecl_run_over_300 at 0x0041DCB0. Current
source commits 4a73a14 and 0f66646 preserve natural independent SPELL
storage and the retail normalized 150-byte MOVE_POS_3D/REL sequence.
The current owner is 21392 bytes (target 21408), frame 0x478, EH
handler -0x484, Fog cleanup -0x43c (target -0x420), strict incomplete.
The fresh C2 trace and focused reports are in
.analysis/ecl-boss-focus/dec09-scope-z-trace/ and dec09-scope-z-final/.
A non-retained direct-sincosmul + separate 0x80 name experiment reaches
both correct laser scratch and SPELL destination offsets (-0x408/-0x90)
but fails the 0x478 frame and EH constraints. See the new
independent-spell-lifetime section in docs/knowledge/ecl-boss-eh.md.
Do not switch functions, add padding, or treat normalized matches as exact.

## 2026-12-09 — ordinary origin checkpoint

Keep EnemyData::ecl_run_over_300 (0x0041DCB0) as the sole active owner.
Source commits 985dcb4 and 0d98ddf remove five artificial volatile
reads, improve three laser origin sequences, and preserve the full
frame/EH handler pair. The final owner is 21428 bytes, target 21408;
strict incomplete, Fog cleanup -0x43c versus -0x420. The latter two
read removals are byte-preserving. Final focused report:
.analysis/ecl-boss-focus/dec09-ordinary-origin-final/audit.json.
A fresh non-retained direct-score experiment places scratch and name
at -0x408/-0x90 with frame 0x4b0. Its color trace identifies the
remaining low slots (including ten unnamed four-byte colors).
See docs/knowledge/ecl-boss-eh.md, ordinary origin section.
Continue this function; identify those lifetimes rather than forcing
stack offsets. Do not switch owners or weaken strict acceptance.

## 2026-12-11 — alternate ANM receiver checkpoint

Keep EnemyData::ecl_run_over_300 (0x0041DCB0) as the sole active
owner until exact. Retained source commits 13f1f0e and b3a485d improve
opcode 316 from normalized 0.89320 to 0.91262 and resolved matching
entries from 52/702 to 60/702; the second change is byte-preserving.
Extent 21412 versus 21408, frame 0x478 and EH operand -0x484 match,
Fog cleanup -0x43c versus -0x420, strict incomplete. The latest
incremental rebuild and audit are in
.analysis/ecl-boss-focus/dec11-retained-final/. The dirty line-origin
trial was measured, preserved and rejected, not ignored. See the
Dec 11 checkpoint in docs/knowledge/ecl-boss-eh.md for the movement,
return-object and laser experiment tradeoffs. Continue investigating
the actual temporary lifetimes and shared tail; do not switch owners
or weaken acceptance.

## 2026-12-11 — ellipse and position timer checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). The source
commits 8167ce3, 842524a and 0fbe338 restore the ellipse goal-pair
construction and natural linkage of its two directly called timer
resets. Their bodies are unchanged and locally raw exact. ECL opcode
421 has the target 780-byte span and matching normalized sequence;
401 has the target 476-byte span and normalized 0.97980. Fog cleanup
now uses -0x428 (target -0x420); the 0x478 frame and -0x484 handler
operand match. Owner extent remains 21412 against 21408; 54/702
resolved entries agree (previously 60). The focused audit remains
incomplete. See `.analysis/ecl-boss-focus/dec11-ellipse-and-position-final/`
and the corresponding section in `docs/knowledge/ecl-boss-eh.md`.
Do not switch owners until strict exactness is established. Preserve
the measured rejected trials and continue recovering the real stack
lifetimes and remaining case bodies.

## 2026-12-11 — context-reset receiver checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Commit e16438d
restores natural linkage of the directly called context reset; opcode 802
now has its original 140-byte span and normalized instruction sequence.
The original four callers and reset body were checked, with no loss of
local exact controls. Commit a148d77 restores case-local animation
parameters and speed sentinel expressions without changing any of the
21412 owner bytes. Frame 0x478 and handler operand -0x484 match; Fog
remains -0x428 versus -0x420. 54/702 dispatch entries agree. The focused
strict audit remains incomplete. See
`.analysis/ecl-boss-focus/dec11-context-and-scoped-final/` and the latest
section of `docs/knowledge/ecl-boss-eh.md`. The unsuccessful stack and
source trials are retained as ignored evidence, not committed source.

## 2026-12-11 — typed line origin and interpolation mode checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Source
commits 2794a43 and b31788a recover typed line-laser origin construction
and the position-interpolator mode write order. Owner extent 21404
(target 21408), frame 0x478, handler operand -0x484, Fog slot -0x428
(target -0x420). The focused strict audit is incomplete; six directly
related controls remain locally exact. All remap bytes agree, with
54/702 resolved entries and 34/174 distinct entries matching. See
`.analysis/ecl-boss-focus/dec11-line-and-mode-final/` and the latest
section of `docs/knowledge/ecl-boss-eh.md`. The beam vector layout
control reaches 21408 bytes and 77 distinct entries but regresses its
own instruction sequence, so it is preserved only as evidence.
Continue the same owner and its real temporary lifetimes; do not switch
functions or weaken acceptance.

## 2026-12-11 — typed Fog member checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Commits
8643d47 and 4cf4e53 recover Fog pointer and wave-angle member types,
with identical complete ECL owner bytes. The explicit ANM output
pointer experiment regressed two strict controls and the frame; its
source and audit are preserved and the class-return API restored.
Final focused verification: `.analysis/ecl-boss-focus/dec11-typed-fog-final/`.
Six related controls are locally exact, ECL remains incomplete.
21404/21408 bytes, frame 0x478, handler -0x484, Fog -0x428 versus
-0x420, 54/702 matching resolved dispatch entries. No cold replay or
new ASM/padding. Continue the natural temporary-lifetime and positioned
ANM shared-tail investigation in the same owner.

## 2026-12-11 — typed spell life flag checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Commit
1d91914 replaces the SPELL_MODE pointer cast with the real life-word
bitfields; its complete linked ECL owner is byte-identical to 4cf4e53.
The direct bitfield activation and distinct speed-goal variants were
measured and rejected. The final affected-owner audit is
`.analysis/ecl-boss-focus/dec11-life-flags-final/`: eight related
controls locally exact, two owners incomplete. The ECL extent is
21404/21408, frame 0x478, handler -0x484, Fog -0x428 versus -0x420,
54/702 matching resolved dispatch entries. No new binary matching
credit. Keep recovering actual stack lifetimes and shared case tails.

## 2026-12-11 — typed enemy and Spellcard flags checkpoint

The active owner remains `EnemyData::ecl_run_over_300` at 0x0041DCB0.
Commits 7f86a77 and 599035e recover actual member bitfield accesses
with unchanged complete owner bytes. The AnmId copy-assignment and
copy-constructor experiments were rejected and restored; see the latest
section in `docs/knowledge/ecl-boss-eh.md`. Final incremental evidence:
`.analysis/ecl-boss-focus/dec11-typed-enemy-flags-final/`. Fifteen related
controls are locally exact; the active owner is incomplete. 21404/21408
bytes, 0x478 frame, Fog -0x428 versus -0x420, handler -0x484; 54/702
resolved entries and 148/174 normalized case sequences agree. Continue
with the same owner; no exactness credit is claimed for the type cleanup.

## 2026-12-11 — local curve and sky goal checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Commits
d1c6295 and 34cfc0a recover the read-only sky goal and natural local
curve interpolation lifetimes. The latter improves normalized cases
434, 556 and 702; 711 regresses slightly. Retained extent 21420/21408,
frame 0x478, handler -0x484, Fog -0x428 versus -0x420, matching resolved
entries 37/702, 148/174 normalized sequences. See
`.analysis/ecl-boss-focus/dec11-curve-and-sky-final/` and the corresponding
knowledge note. The focused audit is still incomplete. Read-only laser
parameters do not resolve the C2 interference clique. Continue the same
owner and preserve the measured rejected controls.

## 2026-12-11 — typed operands and return-color checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Commits
9f9df87 and 5d82b22 restore typed transform and string operand access;
the complete owner bytes remain unchanged. The current owner-gated
StackPack trace identifies nine independent ANM return slots at
-0x464 through -0x484, versus the target's mostly shared -0x420 slot.
Six other four-byte elements already share -0x428. See the latest
knowledge note and `.analysis/ecl-boss-focus/dec11-current-curve-stackpack/`.
Final focused verification: `dec11-typed-operands-and-stackpack-final/`.
The owner remains incomplete; 21420/21408 bytes, frame 0x478, handler
-0x484, Fog -0x428 versus -0x420. Investigate the interference distinction
between the actual return objects, not arbitrary slot offsets. Do not
switch owners or weaken the strict gate.

## 2026-12-11 — typed difficulty and interpolation checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Commits
4b2f875 and d886c86 recover typed difficulty expressions and mode
locals without changing the linked owner. Final incremental evidence:
`.analysis/ecl-boss-focus/dec11-typed-modes-final/`. The ordinary
PosVel bitfield reset variants regress opcode 427 and were restored.
The owner remains incomplete, 21420/21408 bytes, 0x478 frame, Fog
-0x428 versus -0x420. The nine distinct ANM return colors remain the
main unresolved stack-lifetime issue. Keep the same owner.

## 2026-12-11 — spell capacity and return interference checkpoint

Continue only `EnemyData::ecl_run_over_300` (0x0041DCB0). Commits
131d813 and 45b0218 restore the plausible retail 0x80 spell-name
capacity and direct radial-offset call. The SPELL and all four laser
object bases agree with the original. This intentionally leaves the
extra temporary storage visible: frame 0x4b0 versus 0x478, extent
21452/21408, Fog -0x454 versus -0x420, handler -0x4bc versus -0x484.
37/702 resolved entries and 147/174 normalized sequences agree.
The preceding owner-gated interference trace demonstrates that the
ANM return-object clique forms during ComputeLiveOnDef, not color
selection. See `dec11-return-color-interference/` and
`dec11-buffer-and-return-colors-final/` under the ECL analysis directory.
Keep the same owner, restore the actual lifetimes, and do not weaken
the strict gate. The previous smaller-frame source is preserved in Git.

## 2026-12-11 — common laser origin checkpoint

Continue `EnemyData::ecl_run_over_300` (0x0041DCB0), with the typed laser
records and common infinite-laser position writeback now retained. The
latest focused build is 21440/21408 bytes; frame 0x4b0, Fog -0x454,
handler -0x4bc, 148/174 normalized sequences and 37/702 resolved entries.
All 702 remap bytes match. Fourteen related owners pass the local strict
gate, but the boss owner is incomplete. See the latest ECL knowledge
note and `.analysis/ecl-boss-focus/dec11-web-takeover/infinite-retained-audit.json`.
The main unresolved issue remains ANM return-object interference, not
missing artificial stack storage. Keep the actual buffer capacity and
recovered object bases; use focused incremental comparisons.

## 2026-12-11 — upper and lower ECL source checkpoint

The upper ECL owner remains 21440/21408 bytes with frame 0x4b0,
Fog cleanup -0x454 and handler -0x4bc. All 702 remap bytes, 37 resolved
entries and 148 normalized case sequences agree. The final build keeps
these diagnostics after the lower interpreter and frame-word changes.
The lower `EclRunContext::ecl_run` owner is 6942/7046 bytes; all 94 remap
bytes agree, 13 resolved entries and 28 of 67 normalized case sequences
match. Ordinary float comparisons and named sin/cos results improve the
aggregate diagnostic from 60.57314 to 61.15561, but not the owner extent.
The typed saved-frame word operations at 0x474810 and 0x474860 retain
complete 66- and 37-byte local strict passes. The final incremental
34-owner audit reports 28 exact, five incomplete and one mismatch.
See `.analysis/ecl-boss-focus/dec11-web-round3/final-audit.json`,
`final-lower.json` and `final-boss.json`. No new complete match is claimed.

The prior three source commits restored LaserKind allocation, alternate
ANM handle references and ECL call tags. The location-reference trial
changes the lower interpreter's original displacement addressing
(`[edx-4]` / `[edx]` becomes `[edx]` / `[edx+4]`); restore the prior
cursor interface until the whole loop's real value lifetimes are resolved.
The upper ANM XY/Z split, ET_ON receiver variants, and new PosVel circle
vector controls did not improve their complete diagnostics. Their source
snapshots and measurements are in `dec11-web-round3/`; the retained
PosVel owner remains 696/700 bytes. Keep the upper return interference
and lower interpolation loop as concrete compiler-input questions.

## 2026-12-11 — lower ECL result words and typed fog buffers

The lower ECL interpreter (`0x472030`) now has separate typed floating
result/tag stores for MULF, DIVF and STACK_SIN. The incremental owner is
7010/7046 bytes, with all 94 remap bytes and 33/67 normalized dispatch
spans agreeing (previously 6942 bytes and 28 spans). Thirteen resolved
entries agree; the owner is still incomplete. SET/SETF use the actual
EclStackItem union. The upper ECL owner remains 21440/21408 bytes, frame
0x4b0, with the existing Fog cleanup and return-slot issue. See
`.analysis/ecl-boss-focus/dec11-web-round4/word-retained-audit.json` and
`word-retained-lower.json`. The typed fog buffers and ZunColor channel
view preserve both interpreter diagnostics and all 31 prior exact
results in the focused 37-owner Fog/Stage/ECL scope. Rejected rotation,
loader, arithmetic and upper laser XY experiments remain archived in
that directory. No new exact owner or Factory acceptance is claimed.

## 2026-12-11 — direct float assignment and ANM interpolation types

The lower ECL owner now retains the explicit SETF word read and the selected
interpolator reference. It remains 7010/7046 bytes, with the 94-byte remap
unchanged. Opcode 45 improves from 0.59459 to 0.88889 normalized similarity;
the total case score improves from 61.85190 to 62.15834. One formerly matching
normalized span regresses slightly (53), leaving 32/67 matching spans and
13/94 matching resolved entries. This is a source and instruction-flow
improvement, not a complete strict match. The four ANM interpolation helpers
now receive the actual `InterpMode` type. The 62-owner Enemy/ANM/ECL scope
reports 56 exact, five incomplete and one mismatch; both interpreter case
reports are unchanged by the interface recovery. The upper owner is still
21440/21408 bytes with the 0x4b0 frame and the unresolved EH return slots.
Evidence: `.analysis/ecl-boss-focus/dec11-web-round5/` (`direct-retained-*`,
`interp-mode-*`). Integer tail, interpolation loop and laser-radius controls
are archived there; the latter remains 109/119 bytes. Keep the original
stack and alignment requirements unresolved rather than inventing storage.

## 2026-12-11 — typed call frames and floating comparison result paths

The float argument pop owners (0x474090, 0x474240) now read the typed stack
word and entry tag, preserving both complete 229-byte local passes
(`2f5524c`). The saved frame words and call-record stride in `call_sub`
are typed as well (`f688378`); that owner remains 611/632 bytes.

The lower interpreter now explicitly publishes the integer result word for
floating equality/inequality and the shared integer expression tail. The
retained 7058-byte owner is 12 bytes larger than the 7046-byte target,
compared with the earlier 7010-byte owner. Both opcode 60 and 62 spans
are now 146 bytes (target 146), with the target's conditional-move
comparison sequences instead of conditional branches to a literal-one
store. Each normalized span score improves from 0.77922 to 0.90244.
Resolved matching dispatch entries increase from 13 to 22 of 94; all 94
remap bytes agree. The aggregate span score increases from 62.15834 to
62.23829, while fully matching normalized spans decrease from 32 to 31.
In particular the contiguous cosine span score falls from 0.95455 to
0.69388. This is a partial control-flow and dataflow recovery, not a
complete owner match. The upper interpreter's diagnostics are unchanged.
The focused 31-owner audit has 25 exact and six incomplete results.

Evidence: `.analysis/ecl-boss-focus/dec11-web-round6/common-retained-*`.
Other comparison, rotation, screen-copy, and enemy step-logic hypotheses
are archived in that directory. The last step-logic trial was resumed
after timeout and then reverted (2199 bytes, lower normalized similarity);
its retained owner remains 2195/2207. Keep the source and build receipt
aligned before comparing. No new Factory acceptance is claimed.

## 2026-12-11 — natural point rotation and laser input types

The lower ECL interpreter uses a real `Float2` rotation result instead of
forcing two volatile scalar stores (`e6868e2`). With the typed comparison
stores and saved return positions retained, its complete extent is now
7034/7046 bytes (previously 7058). All 94 remap bytes and 22 resolved entries
remain unchanged. The aggregate normalized span score improves from
62.23829 to 62.38800; 31/67 spans match. Opcode 90 improves from 0.63158 to
0.67532, 62 from 0.90244 to 0.95122, and cosine (80) returns to its original
89-byte span with 0.90909 similarity. Several other spans regress slightly,
so this is not a complete strict match. The 27-owner ECL audit retains 23
exact and four incomplete results. Both ECL case diagnostics survive the
read-only infinite-laser transform reference and unsigned line/curve color
inputs. The focused 11-owner laser audit has six exact and five incomplete
results; `run_ex` is still 188/195 bytes. Gather-copy controls remain
164/146 bytes at the retained baseline: the shorter 150-byte version has
worse normalized similarity and was rejected. The enemy timer controls do
not close `kill_all_no_set_death`. Evidence is in
`.analysis/ecl-boss-focus/dec11-web-round9/`. Preserve the existing call
frame changes; no new exact owner or Factory acceptance is claimed.

## 2026-12-11 — Stage small sway and typed sky interpolation

`StageInner::run_std` now calculates the small-X-sway displacement and
camera tilt as separate real values before the two writes (`57bfc1c`).
The complete candidate extent moves from 3184 to 3200 bytes (target 3204);
the normalized contiguous instruction diagnostic improves from 0.965954
to 0.973913. The three position/facing/up interpolation goal copies and
Bezier stores still differ in scheduling; the stage timer tick's scalar
register choice and the original EH owner review also remain open. The
Stage/EnemyFog/Fog scope and the two ECL interpreters preserve all 31
preceding local exact results. The shared sky interpolation helper now
accepts InterpMode directly, with the two bytecode callers converting at
the input boundary. It remains locally exact at 191/191 bytes. The final
38-owner incremental audit reports 32 exact and six incomplete; both
ECL case reports and the 3200-byte Stage diagnostic are unchanged by
this interface recovery. No new complete exact owner is claimed.

Evidence: `.analysis/ecl-boss-focus/dec11-web-round10/`, including
`stage-rock-retained-*` and `sky-mode-*`. The snapshot discriminator,
PosVel circle and texture-reload controls did not close their respective
owners and have been restored. Retain the natural small-sway result
variables, not the unsuccessful timer or whole-vector copy controls.

## 2026-12-11 — STD argument words and Bezier field order

The two STD Bezier setup arms now store the interpolation method before
publishing the second control vector (`7f7f694`). The complete Stage owner
remains 3200/3204 bytes; its normalized contiguous instruction diagnostic
improves from 0.973913 to 0.977075. Timer register selection, vector copy
scheduling and the unbound EH field are still open. STD argument words now
have integer, float, unsigned and byte views (`cc6ffc2`), eliminating the
old scattered pointer casts. The 141-byte jump-to-label owner remains
locally exact, and the Stage and both ECL diagnostics are unchanged by
this representation change. The integer argument pop leaves now use a
word accessor and the typed stack tag, retaining 171/171 and 179/179 bytes.
The conditional typed peek from `55dffed` already closes the 175-byte
integer getter locally; the older argument-codegen frontier text is historical.
The broader inline push/pop rewrites were rejected after their arithmetic
case regressions. The final 64-owner incremental scope reports 56 exact
and eight incomplete, with unchanged ECL extents (7034 and 21440 bytes).
Evidence: `.analysis/ecl-boss-focus/dec11-web-round11/`, particularly
`bezier-retained-*`, `typed-std-*` and `leaf-retained-*`. The split stack
trial tool call timed out after writing all three results; the final retained
combination was rebuilt and audited independently. No new complete exact
owner or Factory acceptance is claimed.

## 2026-12-11 — camera fog scalar interpolation and bullet pool reset

`InterpCameraSky::step` now explicitly forms a complete delta, converting
its four byte channels before the float differences, and shares each
scaled scalar between the float and byte views (`c88f0db`). The general
path no longer uses the previous packed multiply and duplicate products.
The complete normalized instruction diagnostic improves from 0.848780 to
0.914425, while the extent moves from 1630 to 1635 (target 1623). The
return-buffer lifetime, Bezier multiply order and residual scalar
register choices remain open. The Stage interpreter stays 3200/3204 with
0.977075 similarity. The 64-owner Stage/ECL audit retains all 56 local
exact results. `BulletManager::destroy_all` now names the real bullet
pool base and uses it for clearing, publishing next_free and the sentinel
(`2ea90a8`). The candidate remains 297/300 bytes, but the diagnostic rises
from 0.656934 to 0.905109. The manager and loop-index register roles agree;
its frame, sentinel address base and epilogue scheduling still differ.
The independently rebuilt before/after 57-owner BulletManager/GameThread
scope retains all 47 local exact results. Both ECL interpreter diagnostics
remain unchanged. No new exact owner or Factory acceptance is claimed.

Evidence: `.analysis/ecl-boss-focus/dec11-web-round12/`, particularly
`sky-retained-*` and `bullet-verified-{before,after}-*`. The earlier
`bullet-scope-before-*` report was built with the candidate source still
present and is superseded by the verified committed-source comparison.
Rejected Stage timer, vector goal, sky return and bullet list controls
are retained there; none justifies synthetic stack storage or padding.

## 2026-12-11 — bullet reset and typed stage distortion state

The bullet-pool base recovery is committed in `2ea90a8`. Stage distortion
now stores its actual `ZunAngle` fields and a signed 32-bit mode enum;
`InterpCameraSky::step` uses the existing `InterpMode` constants
(`4580dfe`). This representation change preserves the local owner audit
and the normalized diagnostics of both ECL interpreters and all three
Stage interpolation/distortion functions. The `step_fog` extent remains
2172/2156 bytes (0.927342 normalized similarity). Explicit radius-square,
planar product, color result and wave-position trials did not improve its
complete diagnostic. The sky return-path and difference-helper trials
also fail to improve the retained 1635-byte scalar interpolation owner.
`Stage::on_draw_03` remains 1147/1144 bytes (0.987250); expanding the real
fade allocation and initialization does not recover the original combined
stack cleanup or effect-pointer scheduling. Do not use artificial locals
or padding for these residuals.

The final incremental scope combines Stage, Fog, EnemyFog, ECL,
BulletManager, GameThread and the affected helpers: 119 annotated owners,
104 locally exact and 15 incomplete. All preceding scoped verdicts,
extents and matched counts are preserved; the two ECL case diagnostics
remain unchanged. Evidence: `.analysis/ecl-boss-focus/dec11-web-round13/`,
including `bullet-retained-*`, `fog-types-*` and `final-*`. No new exact
owner or Factory acceptance is claimed.

## 2026-12-11 — ECL rotation input and effect ANM file array

The lower interpreter retains the actual two-component rotation input and
output vectors, with a named popped integer for NEG (`670031b`). Opcode 90
now occupies its original 175 bytes (previously 157); its normalized
similarity rises from 0.67532 to 0.80488. The complete lower owner moves
from 7034 to 7050 bytes against 7046, with 33/67 normalized spans agreeing
instead of 31, all 94 remap bytes unchanged and 22 resolved entries agreeing.
The aggregate diagnostic rises from 62.38800 to 62.68164. Opcode 75 has a
small regression (0.95455 to 0.90909); this is not a complete strict match.
The 64-owner Stage/ECL audit preserves all 56 local exact results and the
upper owner retains its 21440-byte diagnostic. The separate Stage vector
assignment and runtime sample/quotient trials did not close their owners;
`get_runtime` remains 330/332 bytes locally.

The two adjacent effect ANM file pointers are now represented as an actual
array with named indices, consistent with the indexed load in both original
creators and their EffectData table. This removes pointer arithmetic across
independent members. The 213-owner before/after scope covering the modified
consumers and ECL reports 187 exact, 22 incomplete and four mismatch in both
builds; every scoped verdict, extent and matched count is preserved. The
world and UI effect creators still have the callback-copy register residuals
(161/171 and 175/180 bytes respectively); the array is a layout recovery,
not a claim that the original declaration has been proven. Both ECL case
reports remain unchanged by this interface change. Evidence is in
`.analysis/ecl-boss-focus/dec11-web-round14/`, including `rotate-retained-*`,
`effect-array-{before,after}-audit.json` and the rejected source controls.
No new complete exact owner or Factory acceptance is claimed.

## 2026-12-11 — typed ECL stack words and saved instruction locations

The lower interpreter now uses the existing typed stack-word accessor for
its expression operands (`3305712`). Frame entry and return likewise use
that accessor for their saved base (`3ac251d`); both complete local owners
remain exact at 66 and 37 bytes. The interpolation helper takes a real
`EclLocation` instead of indexing backwards from an individual member,
and subroutine return time is read from the typed stack word (`ba32428`).
The final lower diagnostic retains 7050/7046 bytes, all 94 remap bytes,
22 resolved entries and 33/67 agreeing normalized case sequences. Its
aggregate score rises from 62.68164 to 62.73139, with opcode 90 now agreeing
at its original 175-byte span (0.80488 to 1.0). This is not a strict match;
the interpolation tail (case 0) and some addressing encodings regress.

The upper owner retains 21440/21408 bytes and a 0x4b0 frame against 0x478;
its remap, case diagnostics and exception-cleanup residuals are unchanged.
The curve branch's shared XY trial did reach 394/394 bytes and reduce the
upper extent to 21424, but decreased normalized similarity and introduced
regressions in other cases. It was restored, as were the ordinary flag and
spell stores, the call-frame stack-reference trial, and the explicit lower
interpolation iterator and arithmetic stores. Removing the existing
volatile drop stores reduced the 500-byte owner's matched bytes from 497
to 455; that trial was also restored.

The final incremental 93-owner scope (Enemy, EnemyEcl, EnemyManager,
EclRunContext, SptInf) reports 85 exact, seven incomplete and one mismatch.
The final upper and lower case reports reproduce the retained reports
exactly. Evidence and rejected sources are in
`.analysis/ecl-boss-focus/dec11-web-round15/`, including `final-*`,
`location-ref-*`, `curve-shared-xy-*`, `call-upper-drop-*`,
`loop-pointer-*` and `arith-explicit-*`. No newly exact complete owner,
full cold replay, or Factory acceptance is claimed.

## 2026-12-11 — ECL call frame and interpolation local address

The subroutine call's parameter destination and saved frame words now use
`EclStack::word_at` (`6bbfd3b`). This keeps the 611-byte incomplete call
owner and all 36 exact controls in the 40-owner scope unchanged. Removing
the existing volatile stack offset or loading the value directly from
`EclCallArg` changes codegen; the separately archived record-value trial
produces 609 bytes with lower normalized similarity.

The interpolation pointer getter now uses the same real frame-base address
interface as the other pointer getters (`ccbfea5`). The lower interpreter
changes from 7050 to 7042 bytes against the original 7046. Case 0 (the
common advance and interpolation tail) changes from 260 to 252 bytes
against 251, and its normalized instruction similarity increases from
0.67123 to 0.90411. All other case diagnostics are preserved, including
the 175-byte rotation case. The VM and result pointer now occupy ESI in
the relevant regions, as in the target; the saved location cursor and
loop increment scheduling still differ. The 67-case diagnostic sum
increases from 62.73139 to 62.96427. Both interpreters' remap bytes and
resolved entry counts are unchanged.

The two float pop getters use the typed word accessor, keeping their
complete 229-byte passes. The four float value getters also use the existing
local-address interface; all four retain their complete passes (244, 229,
229 and 229 bytes). Applying that same helper to the integer getters
instead produces two extra bytes in each, so those changes are restored.
The direct union-result control for the float pop getters also loses two
complete passes and is restored.

The guarded cursor, separate arithmetic/expression result locals and named
subroutine trials do not improve the retained lower interpreter. The
upper interpreter's ANM reset receiver, protection value, direct virtual
beam call and ordinary beam origin read controls are likewise rejected;
its final 21440-byte case diagnostic is unchanged. The screen-copy global
receiver produces 118/119 bytes and the infinite-laser EX index loop
176/195; neither is retained. All rejected sources and focused reports
are under `.analysis/ecl-boss-focus/dec11-web-round16/`.

The final incremental 93-owner comparison (`final-audit.json`) preserves
all 85 exact, seven incomplete and one mismatch verdicts, with only the
lower interpreter extent changed. The final case reports reproduce the
retained measurements. No new complete exact owner or Factory acceptance
is claimed.

## 2026-12-11 — typed expression helpers and planar damage callbacks

The expression stack's inlined push/pop helpers now use its typed word and
entry accessors (`f9827df`). The lower interpreter's complete extent is
7046 bytes, equal to the independently bounded target, and 51 of 94
resolved dispatch entries agree (previously 22). The common advance and
interpolation span is now 251/251 bytes. The normalized case count rises
from 33/67 to 34/67, while the aggregate normalized score falls from
62.96427 to 62.19794. In particular, opcode 90 regresses from 175 bytes
and ratio 1.0 to 173 bytes and 0.83951. This is a deliberate source and
layout checkpoint, not a monotonic improvement in every case. Keep the
preceding `54ede41` source and case report as a control. The raw-only,
push-only and typed-except-int-pop trials do not recover the dispatch
layout. Moving the integer arithmetic label to the first case does not
alter the result. The separate float arithmetic/negation paths and the
full union float pop trial regress the overall layout; they are restored.

All callers of `Player::compute_damage_to_enemy` supply a planar rectangle
size, or null for a circle. The size is now `Float2 *` instead of an
artificial `Float3 *` (`81b497c`), including the laser-hit implementation.
The shot and damage-source callback tables now pass the real position and
size pointers (`2edeb8d`); the player no longer converts those pointers to
integer arguments. The 131-owner before/after reports preserve every
verdict, extent and matched count, including the 285-byte
`ecl_ext_damage_anm_hurtbox` pass and the existing incomplete damage
queries. The mangled names are source-derived; historical ledger rows
are not acceptance records and are not rewritten to imply a new pass.

The upper ECL infinite-laser planar copy trial grows opcode 703 to 512
bytes against 480 and lowers its normalized ratio to 0.60606. The
retained upper owner remains 21440/21408 with the 0x4b0 frame, unchanged
case diagnostics and unresolved EH cleanup. The score-status pointer
cursor trial remains 181/183 bytes and does not recover the original
cached EnterCriticalSection address; it is restored. These sources and
measurements remain under `.analysis/ecl-boss-focus/dec11-web-round17/`.
The final incremental 146-owner scope contains Enemy, EnemyEcl,
EnemyManager, EclRunContext, SptInf, Player and PlayerShot: 129 exact,
14 incomplete and three mismatch. All 93 overlapping prior verdicts
survive, with only the lower interpreter extent changed; both final case
reports reproduce their retained checkpoints. No new complete exact
owner or Factory acceptance is claimed. Continue with actual operand
lifetimes, especially the arithmetic common tails and rotation inputs,
without adding synthetic storage or weakening the comparison.

## 2026-12-11 — typed animation entry pointers and cancellation arguments

`AnmLoaded::anm_file` and `AnmLoadedD3D::entry` hold actual `AnmRawEntry *`
values (`4cb8fdb`). Remove the casts in texture loading, device reset, and
entry traversal. The 48-owner before/after comparison preserves all 40 exact,
seven incomplete and one mismatch results. The first incremental compilation
of the changed header timed out; the next invocation completed using the
existing object cache. No clean build was performed.

`LaserManager::cancel_in_rectangle` forwards its real mode and protection
arguments instead of hardcoding the values at the virtual call (`6bf8bd8`).
The original caller's constant arguments still fold under LTCG. The complete
142-byte candidate retains 66 matched bytes and its frame residual. All 150
scoped Laser/Bomb/Player/ECL verdicts, extents and matched counts agree with
the freshly rebuilt preceding checkpoint (123 exact, 22 incomplete, five
mismatch). The radius owner remains 109/119 bytes.

Independent integer arithmetic stores increase the lower ECL owner to 7106
bytes, and relocating its existing arithmetic label is neutral. The SETF
raw-pop trial reaches the target's rotation sequence but reduces the owner to
7010 bytes and regresses other dispatch spans. Both are restored. The planar
hitbox rotation trial changes EnemyData::step_logic to 2198/2207 and lowers
its instruction diagnostic; the original scalar source is restored. The ANM
loader's unsigned count and saved-owner input experiment emits 423/430 bytes
but loses normalized similarity and the correct frame. It is not retained.
The inherited float-getter bit-copy experiment preserves both interpreter
case diagnostics but loses the two 229-byte getter passes (202 and 203 bytes
matched), so it is also restored after an independent build and audit.

The final 285-owner incremental audit at the typed ECL resource checkpoint
`f398963` reports 244 exact, 33 incomplete and eight mismatch. All 146 owners
in the preceding ECL/Player/Enemy scope retain their verdicts, extents and
matched counts. The 7046-byte lower and 21440-byte upper interpreter case
reports reproduce the preceding checkpoint exactly. Retain the focused
measurements under `.analysis/ecl-boss-focus/dec11-web-round18b/`, including
`anm-{before,after}-audit.json`, `rectangle-{before,retained}-audit.json`,
`restored-final-*` and the rejected trial sources. This checkpoint restores
source types and genuine parameter use; it does not close a new exact owner
or claim Factory acceptance.

## 2026-12-11 — include records and speed interpolation layout

`EclResourceInf::load_includes` now reads the ANIM/ECLI header through an
actual magic/count/name record (`f38da53`). The observed +0/+4/+8 layout
replaces word subscripts; the complete 351-byte owner and all 85 exact
controls in its 93-owner audit are retained.

The lower rotation uses scalar components read from its planar point
(`f54ac5a`). The 7046-byte interpreter and all 51 resolved matching
entries survive, including the original rotation case diagnostic. Opcode
56 improves from 0.72727 to 0.75758 at its original 147-byte extent;
no other normalized case ratio or span changes. The diagnostic sum is
62.22825, up from 62.19794.

`moveSpeedTime` handles the missing-speed sentinel once before selecting
its mode-dependent fallback (`5f36018`). This is a natural, semantically
equivalent source checkpoint: the upper owner shrinks from 21440 to 21424
bytes against 21408, the table and remap move 16 bytes closer to their
original offsets, and the matching resolved entries rise from 37 to 52
of 702 without losing a previously matching entry. All 702 remap bytes
and 148 normalized case sequences remain equal. There is a tradeoff:
opcode 445 shrinks from 272 to 252 bytes against 283 and its normalized
ratio falls from 0.93333 to 0.86207; opcode 502 gains four alignment bytes.
The aggregate score falls from 171.52875 to 171.45749. The 0x4b0 frame
and Fog EH cleanup still differ. Keep both checkpoints as controls.

The upper animation-ID range-for, lower explicit boolean expressions,
paired ring endpoints, mode-first speed branch and typed piercing-bullet
pointer trials are rejected or neutral. The piercing pointer yields 37/39
bytes rather than the retained 34/39 matched-byte result. Moving the
surface initialization later and reacquiring the texture at conversion
produces a 95-byte reload owner against 101 (baseline 99); it is restored.
The final 180-owner incremental scope reports 159 exact, 17 incomplete
and four mismatch; all 169 overlapping preceding owner verdicts, extents
and matched counts are preserved. Both retained case diagnostics reproduce
on the final build. Trial source, measurements and audit are in
`.analysis/ecl-boss-focus/dec11-web-round19/`. No new complete exact owner
or Factory acceptance is claimed.

## 2026-12-11 — typed stack reads and enemy death condition

Snapshot allocation forms the packed ID using unsigned discriminator shifts
(`aafbbf6`). Its complete 235-byte owner still matches 227 bytes; the
next-discriminator helper experiment produces 232 bytes and is restored.
`EclStack::peek` uses the actual word and entry views (`3f3460b`), rather
than repeating the raw byte offset and tag casts. Its 136-owner comparison
keeps all 126 exact controls; the two ECL interpreters keep their diagnostics.

`EnemyData::step_logic` uses the actual `no_death` bitfield while retaining
the non-short-circuit conjunction (`b67f2b8`). At the preceding 2195-byte
extent, the normalized diagnostic improves from 0.902256 to 0.911654.
The condition now assigns the flags and comparison to ECX and EAX in the
target's order, then shifts ECX, compares life, complements ECX, sets AL
and tests EAX against ECX. The life load and other owner residuals remain.
The same commit names the season item index with `ITEM_SEASON`; the extra
drop owner stays at 497/500 locally matched bytes.

The grouped float difficulty labels reach 21408 bytes but do not recover
the original table offset and lower the case diagnostic. Grouping both
integer and float labels shrinks the upper owner to 21390. Neither is
retained. The player-relative angle delta, speed goal temporary, shared
angle sentinel, shooter reference and planar absolute-origin construction
trials also regress case diagnostics and are restored. The simplified
integer pop loses 40 matching lower dispatch entries. Separate NEGF
writeback improves the negation and rotation sequences but loses 29
matching dispatch entries, including in combination with SETF's raw pop.
Restore the preceding expression helpers and keep these variants as
controls rather than count the smaller owners as matches.

The final local 189-owner audit (`final-audit.json`) reports 170 exact,
14 incomplete and five mismatch. All 146 overlapping preceding owner
verdicts, extents and matched counts survive. The upper and lower case
reports reproduce the retained 21424/21408 and 7046/7046 checkpoints with
52/702 and 51/94 correct resolved entries. Sources and reports reside in
`.analysis/ecl-boss-focus/dec11-web-round20/`. No new complete local exact
owner or Factory acceptance is claimed.

## 2026-12-11 — bomb damage query types and life flags

The Bomb virtual damage query accepts the actual 3D position and planar
size pointers from `Player::compute_damage_to_enemy` (`1116a50`). All ten
virtual implementations retain their complete five-byte local passes; the
225-owner Bomb/Player/Enemy/ECL before/after comparisons agree in every
verdict, extent and matched count. These unused parameters' source types
follow the sole caller, not independent original debug symbols.

Enemy logic uses the invincible and pending-kill fields of its existing
flag views, and ECL drop instructions use the season item enumeration
(`358ebe5`). The first enum trial required the actual Item.h declaration;
the rebuilt source preserves both interpreter diagnostics and the
2195-byte step_logic diagnostic of 0.911654.

The life reference scoped to the damage path produces 2192 bytes and
0.881801; reusing the damage variable after the statistics block produces
2199 bytes and 0.886385. Both are restored. A common collision result in
Player::compute_damage_to_enemy produces 759/774 bytes but lowers its
linear instruction diagnostic from 0.359813 to 0.301624. Naming the enemy
ID is neutral. The ANM reset store order, ring radius span, boss-life
marker reference and fan texture index trials do not improve their
respective owners and are restored.

The current scalar `get_int_arg_given_value` owner at 0x473e40 already
passes all 175 bytes, as does its 518-byte enemy creation caller. Older
incomplete reports describe historical inputs. Changing the peek output
to a named EclStackItem union shrinks the getter to 165 bytes and loses
its pass. Restore the existing scalar argument home and generic peek
output; the final independent build verifies both complete passes.

Final 241-owner local audit: 218 exact, 15 incomplete and eight mismatch.
All 225 preceding Bomb/Player/Enemy/ECL results survive. Both ECL case
reports retain 52/702 and 51/94 matching destinations, with no case
metric change. All experiments and final reports are under
`.analysis/ecl-boss-focus/dec11-web-round21/`. No newly exact complete
owner or Factory acceptance is claimed.

## 2026-12-11 — shared instruction and cancellation traversal

`advance_instruction` expresses the byte displacement shared by sequential
ECL instruction traversal and jumps (`ad43b0a`). The lower interpreter's
7046-byte extent, 51 matching dispatch entries and case diagnostics are
unchanged. The upper ET_EX reference control instead grows to 21472 bytes
and regresses opcode 609; it is restored.

The laser radius wrapper and inlined callers now share the actual list
traversal and cancellation sum (`b94711a`). Unused sums disappear at the
inline callers. The full 318-owner before/after local comparison retains all
281 exact, 30 incomplete and seven mismatch results, including extents and
matched counts. The radius owner still has its 109/119-byte frame and loop
alignment residual. Do not manufacture a local to fill the frame.

The independent infinite-laser type snapshot is neutral at 188/195 bytes.
The upper infinite parameter simplification, life marker value, and lower
rotation constructor trials regress case diagnostics. Distinct raw/filtered
enemy damage and explicit branch result yield 2199 bytes and 0.886385;
the life pointer at the receive/death boundary yields 2211 and 0.882849.
The flag trials and explicit dialogue guard are neutral or worse. The two
PosVel circle addition controls yield 752 and 732 bytes against 700.
All these controls are restored. Fresh leaf measurements confirm that the
historically incomplete ASCII tick, pause tick and player-data menu owners
already pass locally; do not count them as new closures.

The final 322-owner incremental audit reports 284 exact, 30 incomplete and
eight mismatch. All 318 overlapping verdicts, extents and matched counts
survive. The upper/lower interpreter reports and step_logic diagnostic
reproduce the preceding checkpoint. All trial sources and reports are in
`.analysis/ecl-boss-focus/dec11-web-round22/`. This round removes duplicated
source operations; it does not improve the retained native matching scores
or close a new owner. Factory acceptance remains unsubmitted.

## 2026-12-11 — gather-effect segment lifetimes and disc radius

The disc fog branch computes its real squared radius once per point
(`d501811`). The 2172-byte `StageInner::step_fog` candidate against the
2156-byte target retains its normalized diagnostic of 0.927342. Moving
the square before both loops instead lowers the diagnostic to 0.743786;
that source is restored.

`anm_gather_effect_on_copy` uses typed source/destination array indices
instead of computing a byte difference between separate allocations
(`b3688e9`). The owner remains 164/146 bytes and 0.803279 normalized
similarity; the restore-loop memory operand exchanges its equivalent
base/index encoding. A const source pointer expresses the read-only
source. Explicit result initialization, reused helper result and end
pointer trials shrink the owner but lower its instruction diagnostic;
none is retained.

The main gather callback now reuses the actual Bezier segment endpoint
and tangent objects across its two flight phases (`a6f4d5f`). The
complete candidate shrinks from 1993 to 1978 bytes against 1973, and
its frame shrinks from 0xa8 to the target's 0x90. Its normalized score
rises from 0.747826 to 0.771739. Reuse of the random tangent across both
phases (`9d7c391`) further raises that diagnostic to 0.780435 with the
same extent and frame. The target still differs in endpoint and scalar
stack homes, initial center additions, callback result lifetimes and
some register assignments. Center-addition reversal lowers the score;
separating speed scalars and naming the frame count are neutral. Those
trials are restored.

The final incremental 146-owner audit reports 131 exact, 12 incomplete
and three mismatch. All 132 overlapping baseline verdicts survive;
only the gather tick extent changes. Both ECL interpreter case reports
remain unchanged. Sources, build logs, diagnostics and complete scoped
reports are in `.analysis/ecl-boss-focus/dec11-web-round23/`. No new
complete exact owner or Factory acceptance is claimed.

## 2026-12-11 — gather endpoint and particle color lifetime

`e263172` reuses the initial position vector for the outbound curve
start, preserving the 1978-byte extent and target-sized 0x90 frame while
raising the normalized instruction diagnostic from 0.780435 to 0.784783.
`4782f9c` keeps a separate complementary color for the fourth particle,
raising it to 0.798265. `d328b67` names the three observed particle states
and shares the fixed child array capacity across the update, destruction,
copy and serialization callbacks without changing the measured outcomes.

The separate direction vector reduces the frame to 0x74 and regresses
matching. Direct center initialization, a single creation-result object,
child ID pointer, curve references, alternate complementary-color forms,
normalization return assignment and tangent multiplication forms are
neutral or regress; the curve reference experiment reaches 1973 bytes
but lowers the diagnostic to 0.763043. All those trials are restored.
The copy callback remains 164/146 bytes and 0.803279. Its reference helper,
shared/reverse counter, direct array indexing, separate cursor traversal,
switch dispatch and early return trials do not improve the result.
The source offset/counter register allocation and stack spill remain open.

Final 146-owner local audit (`state-types-audit.json`): 131 exact, 12
incomplete and three mismatch. Every baseline verdict, extent and matched
count is preserved. The ECL upper and lower case reports remain unchanged.
All trial sources, build logs and diagnostics reside in
`.analysis/ecl-boss-focus/dec11-web-round24/`. No new complete exact owner
or Factory acceptance is claimed.

## 2026-12-11 — shared gather polar sampling and snapshot lookup

`c84c411` factors the four planar random-offset samples into an inline
helper that draws angle then radius and clears Z. The gather tick owner
remains 1978/1973 bytes and retains the target 0x90 frame; its normalized
instruction diagnostic rises from 0.798265 to 0.832972. The helper is a
real common operation, with the same RNG calls, bounds and order. The
state-reference, shared angle, center addition and color controls fail to
improve the preceding checkpoint. A tangent scaling helper and separate
radius local regress the retained polar checkpoint; they are restored.

`b2f9ed7` shares the snapshot lookup body with the existing inline caller.
The first ordinary-inline variant produces a nine-byte wrapper and loses
the 102-byte pass. Using the existing forceinline convention for that
common lookup reproduces the complete 102-byte strict local pass and
all other outcomes, including the gather serializer. The header-dependent
incremental build completes despite the tool invocation timing out; its
build log and complete audit are present. No compiler profile changes.

The copy callback's typed array references, shared result and branch-local
arrays are neutral or worse. Screen-copy named sprite indices and explicit
lookup are neutral; capturing the rectangle arguments grows its owner to
130 bytes. Player option paired delta calculation improves the diagnostic
but grows its owner to 494/480 bytes; it and the other option controls
are restored. ECL file loader count capture is neutral. Keep these source
controls instead of repeating them as new discoveries.

The final 201-owner local audit (`lookup-forceinline-audit.json`) reports
176 exact, 20 incomplete and five mismatch. It preserves all outcomes,
extents and matched counts of `polar-retained-audit.json` and all 146
previously compared owners. Both ECL interpreters reproduce the preceding
case metrics; the gather tick and copy reproduce their retained diagnostics.
Evidence is under `.analysis/ecl-boss-focus/dec11-web-round25/`. No new
complete exact owner or Factory acceptance is claimed.

## 2026-12-11 — gather color channels and split timer writeback

Starting checkpoint `e590cb8` retains the common polar displacement and
snapshot lookup changes from the preceding round. The gather tick is
1978/1973 bytes with a normalized instruction diagnostic of 0.832972.
Updating the complementary color's own channels (`170065b`) gives
1974 bytes and 0.878525, retaining the target-sized 0x90 frame. The
existing split timer implementation (`82a7b95`) recovers the target
scaled-step addition and separate fractional stores. It brings the extent
back to 1978 bytes but raises the normalized diagnostic to 0.889371.
Keep the 1974-byte color checkpoint as a control for the remaining layout.

The color-reference, tangent addition and saved midpoint trials do not
improve the retained checkpoint. The drop owner still matches 497/500
bytes; combining the X expression or naming the X product is neutral,
and removing its existing volatile distance read loses 42 matching bytes.
The typed snapshot allocator output regresses its two exact callers from
216 and 286 bytes to 232 and 298. The scalar assignment-expression control
produces a 233-byte allocator instead of the target's 235 and is rejected.
Both long header-dependent builds completed despite tool timeouts; their
saved audit reports verify the regressions. All trial changes are restored.

The final 186-owner incremental audit retains 171 exact, 11 incomplete
and four mismatch, with every baseline verdict, extent and matched count
unchanged. The final gather diagnostic improves at the same complete
extent; both ECL interpreter diagnostics remain unchanged. Evidence is
under `.analysis/ecl-boss-focus/dec11-web-round26/`. No new complete exact
owner or Factory acceptance is claimed.

## 2026-12-11 — gather lookup and special strip controls

`aea9eda` uses the existing ID reference lookup in the gather child setup;
`a26cf14` names the actual 3D strip segment divisor shared by the angle and
texture-coordinate steps. Both preserve the affected strict owner outcomes.
The gather tick retains 1978/1973 bytes, frame 0x90 and diagnostic 0.889371.
The special-vertices owner retains 2097/2101 bytes and diagnostic 0.553520;
its normalized stream is not claimed identical. Combining the divisor with
shared radius inputs or the two screen-space divisors lowers that diagnostic
and is restored. Shared case locals, cursor, radius and color controls do
not recover the original frame or complete body.

Circle drawing remains 570/588 matching bytes: the initial angle load
precedes rather than follows the two bound constant loads. The guarded
countdown, explicit normalization, scalar bounds and angle-step controls
are neutral or worse. Entry-loader shared index and cached VM receiver
regress the complete extent; explicit timer reset is neutral. Direct
text rectangle field assignments lose the right and centered text owners'
complete local passes and are restored. Gather color, center, curve and
scalar lifetime trials do not improve the retained 0.889371 checkpoint.
Keep these rejected source snapshots and reports in
`.analysis/ecl-boss-focus/dec11-web-round27/`.

Final incremental audit covers 364 owners: 315 exact, 38 incomplete and
11 mismatch; all overlapping earlier results and extents survive. Neither
retained source change closes a new owner or raises its matching diagnostic.
The shared Factory acceptance remains unsubmitted.

## 2026-12-11 — typed laser rectangle damage and planar sampling

The rectangle-damage virtual interface accepts the actual position and size
pointers, floating angle, invulnerability filter and boss-hit output
(`8bccf86`). The unused fourth word remains an integer. This removes the
integer/pointer and integer/float reinterpretations without changing virtual
slot order. The size pointer follows the existing rectangle interface;
its unused Z component does not independently establish the original type.
The base and beam leaves retain their complete five-byte local passes.
The 344-owner before/after audit preserves all verdicts, extents and counts.

`37b38d7` recovers the common finite-laser length calculation and the width
contribution shared by line, infinite and curve samples. The infinite
owner at 0x436010 retains 1615 bytes against the target's 1623 and improves
its normalized diagnostic from 0.548765 to 0.574772. The other two owners
retain their extents and diagnostics. `593f04c` represents the actual local
rectangle coordinates as a Float2. The infinite owner retains the target
0x168 frame and improves the diagnostic to 0.645752, at the cost of
shrinking its extent to 1589 bytes. Keep 37b38d7 as the closer-extent
control; neither source is a complete match. Using both local and world
coordinate pairs produces 1567 bytes and a lower diagnostic, and the
world-only control yields 1583 bytes and 0.598425. These are restored.

The gather tick's lookup, saved goal, complementary color scope, tangent
scope, random offset return and setup input trials are neutral or regress.
The circle angle argument, preheader and segment count controls do not
recover the initial angle-load schedule. The two helper trials need their
annotation placement corrected before interpreting owner audit results;
the sources are restored. Preload slot reference and pointer forms leave
145/147 bytes; the alternate shutdown loop grows to 148. No artificial
frame storage is retained.

Final incremental 468-owner audit: 407 exact, 46 incomplete and 15 mismatch.
Every verdict and all existing matched counts in both starting scopes
survive; only the infinite rectangle-damage extent changes. The gather tick
and circle diagnostics reproduce 0.889371 and 0.993902. The latter retains
570/588 matching bytes. Both ECL case reports are unchanged. Evidence is in
`.analysis/ecl-boss-focus/dec11-web-round28/`. No newly exact complete owner
or Factory acceptance is claimed.

## 2026-12-11 — straight laser planar sampling and rectangle traversal

`0859962` represents the line laser's local rectangle cursor as a real
Float2, consistent with the infinite laser's earlier reconstruction.
The owner at 0x434010 remains 1803/1815 bytes and its normalized
instruction diagnostic rises from 0.568421 to 0.577778. The complete
344-owner comparison preserves every prior strict result and extent.
`156f3e8` shares the rectangle cancellation traversal between the wrapper
and Marisa's inlined bomb call, including the accumulated cancellation
count. This preserves the 142-byte wrapper's existing 66 matched bytes
and all other scoped outcomes; its frame/allocation residual remains.

Capturing boss collision inputs separately regresses infinite laser damage.
Sharing the boss traversal gives 1597 bytes and 0.644823 instead of 1589
and 0.645752; retain the previous implementation. The common standalone
circle/rectangle body improves the curve owner to 1392/1410 bytes and
0.760646, but regresses the line and infinite diagnostics, so it is
restored. Its offset, half-product, final-return and corner-vector controls
are neutral or have cross-owner tradeoffs. The independent curve cursor,
size and segment reference trials do not improve the retained source.
The rotation and coordinate initialization controls are neutral or worse.
Fan device-accessor and texture-reference trials preserve 309/313 bytes
but do not recover the device/vtable register assignment. All rejected
source variants are restored.

The final incremental comparison covers 360 owners: 318 exact, 32
incomplete and ten mismatch. All 360 overlapping previous verdicts,
extents and matched counts survive. The three rectangle damage owners
retain their current diagnostics (line 0.577778, infinite 0.645752,
curve 0.709010); both ECL interpreter case reports are unchanged.
Evidence is under `.analysis/ecl-boss-focus/dec11-web-round29/`.
No newly exact complete owner or Factory acceptance is claimed.

## 2026-12-11 — indexed laser samples and typed death callback

`be86979` uses the actual hit-array index in the infinite rectangle damage
loop. Its 1589/1623-byte extent is unchanged and its normalized diagnostic
rises from 0.645752 to 0.650980. `f48188b` recovers the corresponding straight
laser sample index at 1803/1815 bytes, raising 0.577778 to 0.580117. Both
retain the previous scoped strict owner outcomes. A bool hit array and
reordered count declaration are neutral controls and are restored.

`bba6fc6` declares the enemy death callback with the function pointer type
inferred from its observed fastcall invocation, rather than a void pointer
and cast at the call. It also names the remaining season drop indices using
ITEM_SEASON. The complete 467-byte EnemyInf::die pass and every one of the
375 overlapping prior results survive the header-dependent incremental
build. The 434-owner post-change audit extends the scope to the directly
related GUI, fog and spellcard implementations; no independent original
callback declaration is claimed.

Sharing the standalone circle/rectangle body with the curve damage path
improves the curve candidate to 1392/1410 bytes and 0.760646, but the forced
inline wrapper shrinks the previously exact 400-byte standalone query to
398 bytes. The ordinary inline wrapper shrinks it to 73 bytes. Neither is
retained. The curve's manager lookup variants, separate dimensions and
relative vector do not improve the retained 1383-byte owner. The three
kill_all_no_set_death controls are neutral at 305/301 bytes. Keep the actual
standalone query intact and avoid new artificial stack storage.

Final incremental 453-owner audit: 400 exact, 44 incomplete and nine
mismatch. All 375 starting scoped verdicts, extents and matched counts
and all 434 post-death-type scoped results survive. The standalone collision
query retains 400/400 and the enemy death function retains 467/467. Both
ECL case reports remain unchanged. Evidence and restored trial sources are
under `.analysis/ecl-boss-focus/dec11-web-round30/`. No new complete exact
owner or Factory acceptance is claimed.

## 2026-12-12 — restore bullet volley receiver and active spawn index

`1d3f82b` captures the global BulletManager once before the volley loop
and calls shoot_one through that receiver, instead of using the incoming
this. The original loads the global and preserves the receiver across the
loop. Reloading the global on every iteration is a failed 261-byte control.
The captured receiver restores the complete 279-byte local pass for
shoot_bullets (0x414da0), from 263 bytes, and the LTCG caller
LaserCurveInf::run_ex (0x438cb0) restores its complete 1548-byte local pass
from 1556. LaserLineInf::run_ex shrinks from 1596 to 1592 against 1588; its
remaining ordinary loop/return placement is not closed. The 365-owner
comparison loses no prior pass, and both ECL interpreter case diagnostics
remain unchanged. This is ordinary source compilation, not the diagnostic
compiler interventions documented in line-run-ex-compiler-trace.md.

`3082a53` reads the newly initialized bullet's active transform index for
the spawn-animation check, matching its subsequent argument accesses. The
shoot_one compound owner shrinks from 3024 to 3020 bytes against 2984.
The instruction diagnostic through the last decoded code return improves
from 0.932163 to 0.933759; the older linear whole-extent diagnostic also
improves from 0.875749 to 0.877246. Neither diagnostic compares the complete
owned dispatch tables, so neither establishes an exact compound owner.
The local index capture and copied-transform variants regress, as do the
shared ring-angle tails, displacement vector and protection delta controls.
The copied-transform control also loses a recovered pass. The separate
angle-normalization and ring-layer value controls are neutral. All rejected
variants are restored. The collision goal-lifetime controls are neutral or
regress the 449/448-byte owner; the shared HIT/state-5 movement and spawning
coordinate construction controls regress the main bullet tick diagnostic.

Final incremental 453-owner audit: 402 exact, 42 incomplete, nine mismatch.
Compared with the same starting scope, only four owners change: the two restored passes and the
straight-laser and shoot_one extent changes; all other verdicts and matched counts survive. Both
ECL case reports remain unchanged (upper 21424/21408 and 52 matching
dispatch entries; lower 7046/7046 and 51). The complete local reports and
trial sources reside in `.analysis/ecl-boss-focus/dec12-web-round31/`.
No Factory acceptance is claimed or full cold replay submitted.

## 2026-12-12 — infinite laser tick scaling, lookup and displacement

`e769676` separates the infinite laser VM's width and height conversion into
inline per-axis operations, recovering the target's separate sprite reads
and retained laser/VM receivers. The complete tick moves from 780 to 788
bytes against 800, with the normalized linear diagnostic improving from
0.798054 to 0.910843. `05b2ff0` restores a pointer-returning boss lookup
before the second get_boss call, giving 796 bytes and 0.9375. The direct
loop control does not recover the same result lifetime.

`7bd39ca` uses the existing EnemyRef::get interface for that lookup and
constructs the actual scaled velocity vector in one expression. This
removes the duplicate lookup helper from the intermediate checkpoint.
The final ordinary owner at 0x4352f0 is 792/800 bytes, with a whole-extent
normalized linear diagnostic of 0.963855. Through the final code return,
200 candidate instructions against 202 target instructions give 0.995025
normalized similarity. The remaining normalized code differences are the
null initialization and loop alignment in the boss lookup; internal branch
and dispatch-table positions still differ. The 796-byte checkpoint remains
available if pursuing the closer extent. This is not an exact owner.

The coordinate-order, explicit vector addition and step-helper controls
are inferior or neutral; several alternate boss-loop forms shorten the
owner without improving its normalized stream. All are restored. The
Player option cursor, percent capture and preferred-position reference
controls do not improve the 485-byte owner. The world/UI effect creator
trials using a callback-return helper, AnmId member lookup and table
references do not close either owner; the original implementations are
restored, retaining the world creator's 161/171 matched bytes and the UI
creator's 175/180-byte extent.

Final incremental 507-owner audit: 452 exact, 43 incomplete, 12 mismatch.
All 453 overlapping previous verdicts and matched counts survive; only the
infinite tick's extent changes from 780 to 792. The previously restored
279-byte shoot_bullets and 1548-byte curve run_ex passes remain exact in the
local audit. Both ECL case reports are unchanged. Complete trial sources,
build logs and reports are in `.analysis/ecl-boss-focus/dec12-web-round32/`.
No new complete exact owner or Factory acceptance is claimed.

## 2026-12-12 — upper ECL dispatch and lifetime follow-up

Focus on `EnemyData::ecl_run_over_300` (`0x0041DCB0`).
[The new tail comparison](knowledge/ecl-boss-eh.md#2026-12-12--shared-tail-across-upper-ecl-opcodes)
traces the short `diffF` arm to a writeback block shared with
`angleToPlayer`; the target keeps these blocks separate. The call-site
ECX after the integer getter is not the run context. Reuse the retained
[ECL baseline evidence](ARTIFACTS.md) before trying another receiver or
return-object form. The typed flag change `483b974` keeps the preceding
21424-byte owner, frame, Fog slot and dispatch diagnostics. The 13-owner
audit in `.analysis/ecl-boss-focus/dec12-sol-upper/` preserves ten exact
and three incomplete results. Continue with the shared tails and the
Fog/ANM lifetimes, not small unrelated owners.

The [EH comparison now uses the original displacements](knowledge/ecl-boss-eh.md#2026-12-12--stack-slots-and-the-original-eh-comparison).
Shared ANM placement served as a frame experiment, not retained source.
The current incremental build reproduces the prior raw code and relocations.
That comparison is retained in
`.analysis/ecl-boss-focus/dec12-sol-eh-layout/restored-audit.json`.

The [front-list VM checkpoint](knowledge/ecl-boss-eh.md#2026-12-12--front-list-vm-completion-and-dispatcher-layout)
at `0c7369f` restored the 21408-byte
PDB extent and both table offsets. The frame and Fog cleanup still
differ, and 75/702 resolved entries now agree. The 24-owner comparison
is in `.analysis/ecl-boss-focus/dec12-sol-laservectors/final-audit.json`.
Keep the focus on this owner; recover the
shared ANM tail and real stack lifetimes rather than counting the
equal extent as exact.

The [planar scratch checkpoint](knowledge/ecl-boss-eh.md#2026-12-12--planar-scratch-recovered-from-the-c2-frame)
at `6cf26b3` introduced the shared 2D rectangle and radial slot. It
reduces the frame to `0x4a8` while preserving the 21408-byte
extent, both table offsets and 75 resolved matches. The Fog slot is
`-0x458` against `-0x420`. The 35-owner baseline is in
`.analysis/ecl-boss-focus/dec12-sol-stacktrace/final-audit.json`.
The tested larger vector union is not retained.

The [packed sky checkpoint](knowledge/ecl-boss-eh.md#2026-12-12--packed-sky-moves-below-the-anm-temporaries)
at `64901c1` supersedes the two baselines above. The 21,408-byte owner
still has a `0x4a8` frame and matching table offsets, with 83/702
resolved entries. The packed sky now lies below the ANM temporaries at
`EBP-0x4b4` (target `-0x484`), and the Fog cleanup has moved to `-0x43c`
(target `-0x420`). The next test is to reduce the ANM result interference
above the sky without losing the exact ANM leaf or the matching laser and
spell bases. The focused comparison is
`.analysis/ecl-boss-focus/dec12-sol-front-out/sky-typed-final-audit.json`,
with `sky-scope.txt` beside it. The interpreter remains incomplete.

The [shared positioned ANM tail](knowledge/ecl-boss-eh.md#2026-12-12--explicit-insert-result-and-shared-positioned-anm-tail)
at `c3832cb` is the current baseline. Both arms of 307 now enter the
same Z store in 338 as the target. The exact 21,408-byte extent and table
positions survive, and 562/702 resolved entries now agree. The frame
is `0x49c` versus `0x478`; the Fog cleanup reads `EBP-0x440` instead of
`EBP-0x420`. The ID output API preserves all affected exact ANM owners.
Use `.analysis/ecl-boss-focus/dec12-sol-insert-out/restored-audit.json`
and `scope.txt` in that directory. Continue recovering the remaining
ANM lifetimes and the Fog slot; neither the outer-output nor placement
controls justified retention. The [current coloring trace](knowledge/ecl-boss-eh.md#2026-12-12--color-map-after-recovering-the-positioned-tail)
identifies five separate result slots at `EBP-0x47c` through `-0x48c`.
The rotate-order control matches the normalized 315 sequence but
changes the short/near branch at 560 and is not retained. Use
`.analysis/ecl-boss-focus/dec12-sol-current-colors/frame-slots.txt` and
`.analysis/ecl-boss-focus/dec12-sol-slot-map/final-audit.json` for that checkpoint.

The latest upper-interpreter checkpoint is `7f0d53a`. The real linked
candidate still passes the [one-state EH graph review](knowledge/ecl-boss-eh.md#2026-12-12--complete-eh-graph-and-the-dispatch-frontier)
from `9697470`: `0x478` frame, Fog pointer at `EBP-0x420`, matching
58-byte code aggregate and 44-byte unwind metadata, including their
bindings and relocations. The strict result for `0x0041DCB0` remains
incomplete at switch ownership. Use `speed-final.json`,
`speed-final-audit.json` and `scope.txt` in
`.analysis/ecl-boss-focus/dec12-sol-diff-tail/`.

The [dispatch checkpoint](knowledge/ecl-boss-eh.md#2026-12-12--positioned-play-speed-flow-and-the-common-return)
recovers both jumps from 307 to 338's receiver setup, the timed speed
flow in 445, the spans of 703 and 711, and 560's near jump. The 21,408-byte
extent, table locations and remap are unchanged. 63 distinct starts
and 559 of 702 resolved entries agree, including the common return.
`7f0d53a` also recovers the speed branches in 405; the unretained
explicit-angle control matches its 773-byte span but loses the near
return. A direct `return 0` in 623 reverses the direction of the shared
writeback with 536 instead of separating it. See the
[velocity and tail controls](knowledge/ecl-boss-eh.md#2026-12-12--velocity-goals-and-writeback-ownership)
before changing those arms or the allocator again.

`3dd1a93` closes [the 2,984-byte `BulletManager::shoot_one` owner](knowledge/compound-owner-scopes.md#2026-12-12--complete-shoot_one-replay)
in the ECL firing chain. Both dispatches, all 78 linked fields and every
normalized byte pass the strict linked replay. The other 97 scoped rows
are unchanged. Use `.analysis/ecl-boss-focus/dec12-sol-shoot-one/exact-audit.json`
and `exact-upper.json` for the current linked checkpoint. Preserve the
exact volley and bullet-transform owners while continuing the upper
interpreter and its remaining laser helpers.

`cd81409` closes `LaserInfiniteInf::run_ex` at `0x436FD0`: binding the
current transform's `a` argument before dispatch gives the target's
cursor and opcode registers and passes all 195 bytes. The other 101
rows in `.analysis/ecl-boss-focus/dec12-sol-infinite-follow/command-final-audit.json`
stay unchanged, including `shoot_one`, the curve interpreter and the
upper ECL verdict. `LaserInfiniteInf::on_tick` is still 792/800 bytes:
its inlined lookup bypasses the target's shared null check on an empty
list and omits the nine-byte loop alignment.

The latest two-interpreter experiments were restored. For upper 434, the
remaining [continuation difference](knowledge/ecl-boss-eh.md#position-and-curve-continuation)
is the boundary between the member-offset reload and the shared position
copy. In lower ECL, [separate float result words](knowledge/remapped-owner-scopes.md#2026-12-12--lower-ecl-result-tails)
recover the ADD/SUB instruction sequence apart from stack operands and
linkage, but merge it with MUL/DIV. Continue with distinct result lifetimes,
not another equivalent store spelling or lexical label move.
The rebuilt checkpoint is `restored-audit.json` in
`.analysis/ecl-boss-focus/dec12-sol-lower-cases/`; all 102 verdicts and byte
counts reproduce the previous audit.

The [laser creator trials](knowledge/ecl-boss-eh.md#laser-creator-input-and-writeback-schedule)
separate 703's pre-copy comparison, common Y read, and XY/Z writeback
from its later parameter stores. Restored evidence is in
`.analysis/ecl-boss-focus/dec12-sol-laser-origin-pack/`: the upper case
report is unchanged, all 106 overlapping audit rows agree, and both
additional constructors pass. Direct boss walks in
`dec12-sol-boss-layout/` shorten `LaserInfiniteInf::on_tick` to 788 bytes
by losing the post-walk null test itself, not just the empty-list edge.

`b6137b1` and `01e73a5` advance the 3,964-byte title-screen dispatcher
(`0x44b5f0`) from 3,899 to 3,960 matching bytes. The confirmation order,
loop-counter spills and VM receiver spills now agree. The only remaining
bytes are four swapped return-slot displacements; the reviewed switch
mappings and all linked fields agree. See the [title storage checkpoint](knowledge/title-menu-compiler-context.md#2026-12-12--confirmation-order-and-root-return-storage)
and `.analysis/title-sol-dec12/retained-root-audit.json`. The other 84
scoped owners, including both ECL interpreters and `shoot_one`, are
unchanged. The follow-up trace shows why the shared background result
fails: C2 colors it before the VM spills. Its source controls are restored;
`.analysis/title-sol-dec12-return/restored-audit.json` reproduces all 196
scoped owner results, including the 1,425/1,428-byte sound-thread caller.

`a45b923` and `1967488` advance the 4,540-byte
[`Player::on_tick_body`](knowledge/player-tick-geometry.md) at `0x442560`.
All five state-entry offsets agree. The non-invincible afterimage clear
emits the target memory operation, and the scaled hurtbox maximum matches
its complete 99-byte span. `aacf5a3` and `de7aa4c` recover the stage clock's
27-byte ordinary-speed arm and the 120-byte shot clock, restoring the
full extent and reviewed switch. `9ba6812` recovers the scaled collect box
and both adjacent boundaries, giving a 445-byte linked span at `+0x8f5`.
`340d936` recovers the stage clock's scaled writeback. Both the stage
and shot clocks now match all 239 bytes at a one-byte offset, with five
independent bindings. The full comparison matches 2,980/4,540 bytes with
122 linked fields. The other 63 scoped rows are unchanged in
`.analysis/player-dec12-writeback/replayed-audit.json`. The follow-up
isolates the state store merge at C2 RVA `0xe22ff`, after register
assignment and final lowering: the state stores share a source register,
but the stage's scaled store uses a different one. The new source
controls are restored. Continue with the initial hurtbox loads, focused
box and the state clock's scaled register lifetime.
