# Complete sound data and bounded audio source trials

The current local strict report is 881 exact, 65 mismatch and 269 incomplete
among 1,215 annotated candidates, covering 167,359 primary exact bytes and
946 complete units. Two sound-queue entries now pass their complete owners:

| Original entry | Function | Complete bytes |
| --- | --- | ---: |
| 0x0045E150 | SoundManager::play_sound_centered | 145 |
| 0x0045E1F0 | SoundManager::play_sound_at_position | 168 |

An independently reviewed complete data contribution resolves their table
fields. Its 1,656 auxiliary bytes grant no primary exact credit. Two preceding
natural audio source trials fail and are restored byte for byte; the retained
game source is unchanged. Source-origin review remains open and Factory
acceptance is not submitted. No repository content is published or pushed.

## Complete sound-table and anchor contribution

The candidate g_sound_effect_table starts at 0x0049D6A0. Its same-start PDB
contribution owns 1,656 bytes, comprising three adjacent typed globals:

| Object | Offset | Complete typed size | Original address |
| --- | ---: | ---: | --- |
| g_sound_effect_table | 0 | 1,560 | 0x004A2A30 |
| g_anchor_corners_x | 1,560 | 48 | 0x004A3048 |
| g_anchor_corners_y | 1,608 | 48 | 0x004A3078 |

The producer is probes/reference-support/SoundData.cpp, compiled without /GL
in the existing support graph. It supplies initialized data, never primary game
code credit. The full PDB contribution, module, source object, all three public
names, all three typed extents, section permissions and every owned byte are
required. No internal name, duplicate contribution, overlapping owner or
foreign producer is admitted. Both full ranges are writable initialized raw
data with no pointer relocations, including crossing relocations. No literal
or immutability claim is made for this mutable storage.

Both original queue functions independently identify the first object's role.
Their complete 145/168-byte closed graphs have 43/51 reachable instructions.
The LEA at 0x0045E157/0x0045E20A computes five times the sound ID; the following
MOVSX at 0x0045E15A/0x0045E20D reads a signed word using scale four and displacement
0x004A2A3A. Together these establish a twenty-byte row and field offset ten.
Complete original hashes and independent boundaries anchor both instruction
starts. Candidate labels, sizes and matching outcomes do not choose the
original address.

All seventy-eight complete scalar rows are checked: IDs form a permutation of
0-77, file indices lie in 0-66, signed volumes and queue metadata retain their
reviewed ranges, and the two flag words are zero/one. The complete adjacent
anchor arrays retain all twenty-four fixed float values. Full byte comparison
then requires the entire 1,656-byte candidate contribution to equal the
original, including both anchor arrays. The 1,560-byte typed sound table is
not misrepresented as a standalone PDB contribution, and the anchors are not
omitted as padding.

The explicit sound-data-aggregate-v1 linkage profile exports only
?g_sound_effect_table@@3PAUSoundEffectData@@A. Ordinary primary fields must be
DIR32 points within its 1,560-byte typed table; local aliases, alternate field
types, one-past limits and addresses in the adjacent anchors are refused.
Neither anchor name receives a binding from this review. The verifier module
scripts/sound_data_identity.py is part of the Oracle fingerprint. No generic
aggregate or mutable-data admission is added.

The full canonical comparison also changes two incomplete records explicitly:
TitleInf::do_replay_save at 0x00453C10 loses its table field but still fails
complete extent equality; SoundManager::initialize at 0x0045D510 loses three
table fields and retains its private EH entry and the anchor-x-plus-four loop
limit. The latter is not an ordinary in-table address. Do not bind the adjacent
array or enlarge the typed table to make that limit pass without a separate
complete cursor/ownership review.

## Rejected natural scalar source contexts

CSound::SetVolume at 0x004711F0 owns 114 original bytes and 36 reachable
instructions, followed by fourteen INT3 bytes before the next entry. Its
baseline candidate owns 116 bytes. The original performs the COM call within
each branch, pushes -10000 directly on the zero-volume branch, and loads the
buffer earlier on the scaled branch.

The first trial preserves a used buffer pointer within the scaled branch and
returns each branch's actual COM result. It produces a complete 115-byte
candidate. The compiler hoists the shared buffer-array load above the branch
and reads the BGM setting through a compare plus a later memory MOVD. That
whole owner still differs from the independent 114-byte original and is
rejected. No one-byte prefix or equivalent register encoding receives credit.

The second trial adds a used BGM-setting snapshot for both the guard and float
conversion, with conversion before the used buffer snapshot. It produces
exactly the same complete 115-byte candidate, including the setting reload and
hoisted buffer load. It is also rejected. Do not repeat these snapshots or
force volatile accesses, registers, compiler barriers or an extra fake local.

CSound::Unpause at 0x00471380 owns 103 original bytes and 35 reachable
instructions, followed by nine INT3 bytes. The original subtracts pause time
from the returned runtime in XMM0, then adds the accumulated pause total directly
from memory. The 107-byte candidate instead loads the total into XMM1 and uses
a register addition. A natural compound assignment,
m_paused_total += get_runtime() - m_pause_time, produces exactly the baseline
107-byte machine code. It is rejected and restored. Earlier addend reversal
and a named pause-duration trial also remain excluded; see the earlier repair
log. Used BGM snapshots and compound accumulation do not recover the missing
source/type/calling context.

Five calls to SetVolume are independently covered by existing complete exact
Play/fade callers. The complete original sound worker at 0x0045E330 adds the
sixth SetVolume call at 0x0045E3B0 and Unpause's call at 0x0045E626. Its existing
bounded switch record covers 1,428 bytes: 1,390 code bytes, two alignment bytes
and nine target slots. All 368 instructions are reached through the reviewed
normal edges and case entries. This establishes original call-site identity;
it gives no exact credit to the worker's unequal 1,420-byte candidate.

## Restoration, regression and controls

Only DSUtil.cpp is compiled for each trial and the final restoration, followed
by the normal incremental LTCG link. All sources are restored byte for byte.
All 1,719 complete linked function records, including addresses, sizes,
producer metadata and full payload hashes, are identical to the initial
checkpoint. All 192 dependency stamps validate. Source input remains
`356af008e8064e7f8080f6c112145362eea142d1955f371a989e5b65034aca5f`.
PDB age changes from 121 to 124 and EXE/MAP/PDB fingerprints refresh; these
metadata changes are retained rather than replacing fresh outputs with old
artifacts. The function-list hash remains identical.

All preceding 879 exact results, 65 complete mismatches and 944 unit definitions
are retained. Earlier complete comparison details differ only in image hash
and PDB age. Every other incomplete record is identical apart from the two
explicit table-field deltas above. The two new primary owners add exactly
313 bytes; the auxiliary aggregate adds none. The canonical report and all
946 unit hashes validate against the restored current build.

One hundred thirty-five controls pass across seven relevant suites: sound data
(18), reviewed linkages (43), strict Oracle (14), focused audit (3), stage/time
identities (20), ISA storage (16) and aligned audio EH (21). New controls mutate
every candidate aggregate byte, require all original witnesses and all complete
PDB/typed owners, reject wrong storage/relocations/aliases, enforce the narrow
primary field gate and replay both complete primary owners. An unrelated queue
body mutation leaves its data proof intact but still fails primary comparison.

Retained evidence includes:

- `.analysis/audio-scalar-baseline/`: original sources, compiler artifacts,
  receipt, complete linked records, canonical report, bindings and units.
- `.analysis/inspect-audio-scalar.py`,
  `.analysis/audio-scalar-original-scopes.json`: both complete original and
  baseline candidate scalar scopes and existing exact caller fields.
- `.analysis/audio-scalar-context-artifacts/` and
  `.analysis/audio-scalar-setting-snapshot-artifacts/`: both complete trial
  source/output sets; their focused reports use the same filename stems.
- `.analysis/audio-scalar-trial-records.json`: whole-owner refusals and exact
  equality of the two trial outputs and baseline Unpause.
- `.analysis/review-audio-scalar-parent.py`,
  `.analysis/audio-scalar-parent-witnesses.json`: full original worker graph
  and both direct calls, with zero primary credit.
- `.analysis/audio-sound-data-original-witnesses.json`: complete original queue
  owners, instruction starts, signed field reads and full hashes.
- `.analysis/review-audio-sound-data.py`,
  `.analysis/audio-sound-data-graph-proof.json`: the final full contribution,
  typed members, witness identities and both full primary comparisons.
- `.analysis/check-audio-scalar-artifacts.py`,
  `.analysis/audio-scalar-artifact-check.json`: byte-for-byte restoration and
  all complete owner/dependency checks.
- `.analysis/audio-sound-data-<suite>-controls.log`,
  `.analysis/audio-sound-data-controls.log` and
  `.analysis/audio-sound-data-controls-summary.json`: all 135 controls.
- `.analysis/check-audio-sound-data-regression.py`,
  `.analysis/audio-sound-data-regression-check.json`: complete unit/report
  retention and both explicit incomplete deltas.
- `.analysis/audio-sound-data-next-inventory.json`: remaining audio scopes,
  extents, fields and reasons, with missing ownership left explicit.

Focused reproduction:

```sh
scripts/repo-python scripts/audit-reference.py --address 0x45e150 --address 0x45e1f0 --json .analysis/audio-sound-data-focused.json
scripts/repo-python scripts/test-sound-data-identities.py
scripts/repo-python scripts/progress.py
```

Do not run ledger readers/tests concurrently with audit-reference.py --write-units.

## Unpause time-result helpers (2026-12-01)

The current DSUtil source unit has 27 local strict passes and one incomplete
owner, `CSound::Unpause`: 107 bytes against the original 103. Passing the real
runtime result to an inline `resumed_pause_total(CSound &, double now)` helper
recovers the original memory add into XMM0. It also introduces an EBP frame
with `and esp, -8`, producing 112 bytes. Giving that helper the existing
`LTCG_VECTORCALL` convention produces the same complete 112-byte body after
binding both external calls. The argument's register convention alone does
not recover the original padded frame.

A smaller inline `elapsed_pause_time(const CSound &)` helper returns
`get_runtime() - m_pause_time`, which the caller adds to its accumulated total.
It reproduces the complete baseline 107-byte body, including the undesired
XMM1 load/add. The result needs both the original memory addition and its
four-byte frame pad; neither helper satisfies both. All three controls are
restored and all 27 earlier passes survive.

Evidence is `.analysis/unpause-runtime-input/`: complete source/native
snapshots and strict reports, `helper-controls.json` for the two paired
complete-body comparisons, and `restored.json` for the final build. The old
`up2.cpp` standalone probe no longer reproduces the ordinary caller: its known
stand-in callees allow extra calling-convention optimization and remove the
frame pad and saved registers. Its result is excluded; these controls use the
normal incremental game build and complete PDB owners.

## Sound-thread queue inputs

Before the count accessor below, `SoundManager::update_sound_thread`
(`0x45e330`) has a complete 1,428-byte owner matching 1,418 bytes. Three sites remain in the baseline:

| Site | Target | Candidate |
| --- | --- | --- |
| Copy store `+0x3c5`, SIB at `+0x3c7` | EDX base, ESI index | ESI base, EDX index |
| Queue consumption `+0x4a1` | Read count, then clear ID | Clear ID, then read count |
| Queue-loop end `+0x53d` | Compare count cursor in ESI | Compare pan cursor in ECX |

The target retains the loaded count in EDI through summation and division.
A source snapshot used only for the stop/play decision recovers the read
before the ID clear, but gives 1,424 bytes: ID moves to EDI and the play path
reloads count for the loop and divisor. Making count a private loop input
also changes reduction optimization. These inputs need to agree together.
Complete ordinary diagnostic listings are `sound-thread-target.asm`,
`sound-thread-baseline.asm` and `sound-queue-guard.asm` under `.analysis/`.

The following controls are restored. Each compares all 111 owners in
SoundManager and its direct caller units, Supervisor, GameThread and PauseMenu.
The first additionally covers all 33 restored Player owners. Every other
verdict, extent and matched-byte count survives.

| Source control | Complete owner | Observation |
| --- | ---: | --- |
| Count snapshot for the branch only | 1,424 bytes | Count reloads in play path |
| Cached count and pointer/countdown summation | 1,516 bytes | Different extent |
| Explicit count-field cursor, original inner loop | 1,460 bytes | Different extent |
| Read-only BGM name pointer | 1,428 bytes | Same 1,418-byte match |
| Explicit branches selecting the BGM name | 1,428 bytes | Complete raw baseline reproduced |
| Cached count and guarded do/while summation | 1,424 bytes | Rising inner index; second positive-count test removed |
| `std::accumulate` over the pan range | 1,424 bytes | Separate reduction call remains |
| Forced-inline pointer/count sum helper | 1,684 bytes | Different extent |

Sources, incremental logs and strict reports use `sound-queue-guard`,
`sound-pan-countdown`, `sound-count-cursor`, `sound-name-const`,
`sound-name-branches`, `sound-pan-guarded`, `sound-pan-accumulate` and
`sound-pan-helper` prefixes. `sound-name-branches-control.json` checks the
raw equality. The guarded and standard-library reductions retain complete
native snapshots. Earlier all-local-count and duplicated-clear controls are
recorded in [the handoff](../HANDOFF_20261202.md#earlier-candidate-leads).

The pre-accessor restored source and 144 related owners are checked in
`.analysis/queue-bullet-restored.json`. The compiler observation and retained
count-read change follow below.

## Queue order through the compiler

The pre-accessor read-only `.analysis/sound-queue-phases/` link reproduces
complete ordinary text and relocations, rdata outside debug identity, and all 144
selected PDB owners. All eight tuple walks terminate (428–706 tuples), and
the link exits normally. Its source input is the 1,418/1,428-byte baseline.

ID clear tuple `0x3d36d44` precedes the count comparison at PreLower entry.
PreLower creates a separate cached-count load, `0x3d532a4`, after that clear.
Their order then remains unchanged through Lower, NColor and PreEncode.
PreEncode return has the clear at row 359, count load at 360 and test at 361.
The target's opposite read/store order therefore needs an earlier input;
these observed native phases do not exchange the pair.

The outer comparison (`0x3d4bef4`) also changes inside PreLower. It starts
as `i < 12` at row 678 and returns as a comparison using the pan induction
variable at row 557. That variable advances by 512 at `0x3d7d03c`. NColor
later places it in ECX, matching the retained candidate's wrong end test.

The copy store (`0x3d1e91c`) returns from PreLower with the destination-minus-
source delta as base and the source cursor as index. Its definitions are
rows 371 and 370, with ordinals 877 and 216. Those roles survive allocation;
ESI holds the delta and EDX the cursor. PreEncode only changes displacement
zero to minus one while advancing the cursor. The target uses the cursor
as base and delta as index. `queue-order-summary.json` records the three
boundaries and their tuple identities; `control.json` binds the observations
to the ordinary complete code.

The count-read accessor changes this early input successfully. A small forced-
inline `queued_sound_count(const SoundManager &, i32)` supplies every count
read in the play path, while stores remain direct field writes. Capture its
stop predicate before clearing the ID. The complete owner then has 1,425 of
1,428 bytes matching, with the target count load, ID clear, countdown sum and
division. Only the copy SIB and outer-loop end comparison remain. The other
110 related owner results, extents and matched-byte counts are unchanged in
`sound-count-accessor.json`; `sound-count-accessor-native/` retains its native
image, map, PDB and receipt. This is a source candidate, not a complete closure.

These preceding controls also preserve the other 110 related owners:

| Source control | Complete extent | Observation |
| --- | ---: | --- |
| Stop predicate captured before clearing ID | 1,424 bytes | Direct count reads still reload on play path |
| Clear ID after stop/play action | 1,432 bytes | Clear remains after the action calls |
| Cached count, one-based summation index | 1,672 bytes | Different extent |
| Forced-inline BGM-stream accessor | 1,428 bytes | Only 1,217 bytes match |
| Reference to count field | 1,672 bytes | Different extent |
| Consume count field while summing | 1,432 bytes | Writes count on each iteration |

Sources and reports use `sound-stop-bool`, `sound-id-after-action`,
`sound-pan-one-based`, `sound-stream-view`, `sound-count-reference` and
`sound-consume-count` prefixes. Retain the successful count accessor while
following the copy address and the loop induction choice.

Two follow-up controls retain the accessor. Using a separate count pointer
as the outer-loop end expands the owner to 1,468 bytes (`sound-count-end`).
A forced-inline name-copy helper taking the manager and source name leaves
all three differing bytes unchanged (`sound-name-copy-helper`). Both preserve
the other 110 related owners; both are restored.

Passing the count array instead of the manager into the read accessor also
loses the result: the complete owner becomes 1,424 bytes, with the other 110
owners unchanged (`sound-count-array-accessor`). It is restored.

The read-only `.analysis/sound-loop-choices/` link observes the retained
1,425/1,428-byte candidate. It reproduces complete text, relocations, rdata
outside debug identity and all 111 affected PDB owners. The eight full phase
walks and sixty loop-pass walks terminate; loop-pass operands are expanded
only for the final 190 tuples. The queue comparison is `0x3d3c064` in this
observation. It still compares `_i < 12` at `28-combine-return`, row 725, but
already uses the pan induction symbol `0x3d90e48` at `29-eliminate-entry`,
row 730. Neither of those observed invocations performs the replacement.
`outer-comparison-history.json` records the complete sequence.

Read-only Ghidra output `lftr.c` places `LoptLinearFunctionTestReplace`
(RVA `0x86b07`) between those two calls. Its `LoptLFTRCmp` (`0x86dcc`) asks
`LoptFindBestIV` (`0x87246`) for replacement inductions; `LoptFindNextIV`
(`0x87de2`) examines dependent inductions and their derivation depth. The
observations below resolve that selection. The copy SIB remains a separate
address-formation question.

The final ordinary incremental build and `sound-count-accessor-final.json`
retain 103 exact, three incomplete and five mismatch owners in the affected
111-owner scope. Sound-thread offsets `0x3c7`, `0x53e` and `0x540` alone
remain different; all other owner results, extents and matched-byte counts
survive. Complete raw text equals the retained accessor candidate, and the
three protected dirty files are unchanged.

## Equal-depth queue candidates

The read-only `.analysis/sound-lftr-choices/` link reproduces complete ordinary
text, relocations, rdata outside debug identity and all 111 affected owners.
All six phase walks terminate. At the selected queue comparison, `_i` is
symbol `0x3d07380`. Its dependency list starts with the pan-scaled induction
`0x3d9000c`, then the count/ID-scaled induction `0x3d8ff44`.

The actual recursive `LoptDerivationDepth` returns two for both branches.
The pan cursor `0x3d90e48` and count cursor `0x3d90d80` each provide depth two;
another dependent cursor, `0x3d90f10`, returns minus one. `LoptFindNextIV` uses a
strict greater-than depth test, so the second equal-depth branch cannot
replace the first. `LoptFindBestIV` returns the pan-scaled induction followed
by its pan cursor. LFTR then substitutes that chain into the outer comparison.
This explains the choice from the existing list. The insertion order and
originating expressions are traced next.

`events.jsonl` retains the BestIV return, recursive depth entry/return pairs
and raw NextIV entries. Use the packet's README for the entry-only NextIV
capture limitation. The complete comparison snapshots are `lftr-entry.json`
and `lftr-return.json`. Compiler pointers identify only this observation.

The follow-up `.analysis/sound-iv-insertion/` link also reproduces complete
ordinary code and all 111 owners, with six terminating phase walks.
`HshInsertKill` (`0x89840`) receives the `_i` / count-scaled pair first and
the `_i` / pan-scaled pair second. The captured list updates put each new
node at the front. Both calls return to `LoptMakeIVorRC` at `0x894f8`.
Its first originating candidate is tuple `0x3d3c394`, `i * 4`, source location
278. The PreLower-entry walk shows its address ADD followed by the count-zero
store at rows 679–681. The second candidate is `0x3d7d88c`, `i * 512`, source
location 269; that multiplication is produced during inner-loop optimization
before the outer strength pass. `insertion-summary.json` joins the actual
original operands to both insertions. The packet README records the TupleType
fastcall argument interpretation.

The subsequent source controls all compare the complete 111-owner scope:

| Source control | Complete sound-thread extent | Observation |
| --- | ---: | --- |
| Bind a pan-row pointer before the count read | 1,424 bytes | Indexed sum and different allocation; outer bound still uses pan cursor |
| Bind the row pointer before the ID read | 1,424 bytes | Same instruction listing as the preceding control |
| Use an array reference for that early row | 1,424 bytes | Different extent |
| Read ID through a forced-inline manager accessor | 1,428 bytes | All three differences remain; complete raw text is unchanged |
| Bind a count-field reference only for reset stores | 1,428 bytes | All three differences remain |

Every other owner result, extent and matched-byte count survives these
controls. Sources and reports use `sound-pan-row-before-count`,
`sound-pan-row-before-id`, `sound-pan-row-reference`, `sound-id-accessor` and
`sound-count-reset-reference` prefixes. These controls are restored.

An explicit count cursor used only for reset stores (`sound-count-write-cursor`)
produces 1,456 bytes. The ordinary listing retains one count cursor for reads
and another for writes, including extra stack saves and updates. Feeding the
same cursor into the read accessor (`sound-count-cursor-accessor`) reduces
this to 1,440 bytes, but the ID cursor remains separate and the play path
reloads count after clearing the ID. Both complete reports preserve the other
110 owner results, extents and matched-byte counts. Their native listings
are retained beside the sources and reports.

Deriving the index from the count cursor (`sound-count-derived-index`) gives
1,432 bytes. It retains an index computation at the loop latch, a per-play
pan-row computation and repeated count reads. The remaining controls also
fail to improve the retained complete owner:

| Source control | Complete sound-thread result |
| --- | --- |
| Inline count-clear interface | 1,425 / 1,428 matching bytes; same three differences |
| Continue immediately after handling a stop request | 1,425 / 1,428; complete raw text unchanged |
| Direct count snapshot for the branch, accessor for loop and divisor | 1,424-byte extent; play path reloads count |
| Keep that snapshot for the positive test and divisor | 1,380 / 1,428 matching bytes |

Reports and sources use `sound-count-clear-accessor`, `sound-stop-continue`,
`sound-count-snapshot-query` and `sound-count-snapshot-divisor` prefixes.
Every one of the twelve controls above preserves the other 110 owner results,
extents and matched-byte counts. All failed source changes are restored.

`candidate-worklist.c` decompiles the pinned compiler's `LoptFindCandidates`,
`LoptAddCandidate` and `LoptGetCandidate`. Candidate insertion uses
`GoptListPush`, and retrieval uses `GoptListPop`. Follow the ordering of the
count-zero address and inner-loop pan invariant in the actual block scan;
source reference bindings and an early `continue` alone reproduce the same
native result. Any next source control must keep the scalar count cache as
well as the induction relation.

A forced-inline sound-effect queue helper with one manager receiver also
reproduces the complete raw baseline text (`sound-queue-receiver`). All 111
owner results, extents and matched-byte counts are unchanged. The helper is
restored; this receiver boundary does not repair the remaining differences.

The restored ordinary build is checked in `sound-iv-restored.json`. Its complete
raw text equals the retained count-accessor image, and all 111 owner results,
extents and matched-byte counts return to that baseline. The three protected
dirty files remain unchanged.

## Name-selection controls on 2026-12-03

Two further source forms preserve the 1,428-byte sound-thread extent. Binding
const manager and command-entry references leaves all three differences
unchanged (1,425 matching bytes). A forced-inline name selector with explicit
branch returns changes the name-selection block and lowers the matching count
to 1,409; it does not repair the original differences at offsets `0x3c7`,
`0x53e` and `0x540`.

The complete 111-owner reports use `.analysis/sound-name-owner-baseline.json`,
`sound-name-owner-views.json` and `sound-name-owner-selector.json`. Both
controls preserve the other 110 owner results, extents, matched-byte counts
and reported first differences. The source snapshots use the same prefixes.
Both trials are restored; the final handoff comparison is
`.analysis/handoff-restored-20261203.json`. Continue from the queue induction
inputs above rather than repeating these name-selection forms.

The 2026-12-12 array-reference name selection retains all three original
residuals. Putting playback before stop in the source preserves the
1,428-byte extent but moves the native playback block, dropping the strict
comparison to 1,294 matching bytes. Both controls are restored. The focused
reports are in `.analysis/title-sol-dec12-sound/`.
