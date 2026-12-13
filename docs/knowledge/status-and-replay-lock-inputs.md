# Status filling and replay callback inputs

## Replay destructor now passes locally

`ReplayManager::~ReplayManager` (`0x447c80`) now passes its complete 416-byte
owner and 38 independently bound linked fields. Each callback member has an
outer null check, then passes directly by value to the existing
`UpdateFuncRegistry::unregister_locked` helper. This reads the registry within
the guard and preserves the selected callback across lock acquisition. The
original and candidate keep the tick, fast-forward and draw pointers in EBX
at offsets `0x81`, `0xd6` and `0x11e`.

The exact source distinction matters: retaining a named `func` in the outer
check and passing that local to the same helper still produced 437 bytes.
Passing the member expression directly restores the original one-word local
frame, loop alignment and import treatment. These are measured compiler
results; the internal decision that distinguishes those two source forms
has not been traced.

The original EH root is the complete 27-byte handler at `0x48a8e0`, followed
by five INT3 bytes. Its complete 36-byte FuncInfo at `0x49b4a4` has magic
`0x19930522`, no states or tables, and flags 5. The existing
`empty-eh3-saved-ebx-esi-edi-v1` profile now verifies both original and candidate
frames, private PDB owners, metadata and runtime edges. The new declaration
in `config/eh-handlers.toml` binds all three original extent hashes; the
verifier is unchanged.

Final evidence is `.analysis/replay-api-input/guarded-field-final.json`:
29 exact and four incomplete owners in the 33-owner ReplayManager, registry
and deletion-caller scope. All 28 preceding passes survive. The image, MAP,
PDB and source are retained under `guarded-field-argument.*`. Existing
saved-register mutation controls also exercise the new Replay graph using a
private unit assembled from the focused strict reports. All eighteen new-graph
controls and eighteen existing fixture controls pass, including metadata,
frame, relocation, wrong-parent and ordinary-body mutations. The fixture
loader now selects its declared samples and resolves their current candidate
addresses through the verified EH proofs, avoiding stale ledger addresses.

The earlier 415-byte source tested each member before locking but read it
again afterward. Its three post-lock memory PUSHes at offsets `0xb3`, `0xfd`
and `0x147` are recorded with the complete PDB owner in
`.analysis/replay-unregister-inputs/old-source-diagnostic.json`. Explicit
pre-lock local snapshots corrected that input behavior but grew to 437 bytes:
C2 cached the enter import in EBX and spilled callbacks into another local
word. That superseded checkpoint is the baseline for the compiler observations
below. Its `retained-callback.json` also protected all 106 preceding passes in
the broader 125-owner restoration scope.

## Native allocation costs

Read-only v141 observations now reproduce all 33 ReplayManager/registry and
deletion-caller bodies, plus the complete 27-byte private handler and 36-byte
descriptor. The first observation follows PreLower, Lower, NColor and
pre-encoding; the second records NColor's actual cost contributions. Their
eight and two linear walks terminate without truncation. Those observations
use the superseded 437-byte scoped callback snapshot checkpoint.

The observed NColor budget is 6. A use contributes
`(budget + 4 - block_weight) * use_count * 8 * 4^depth`; a live-through block
without a use contributes `-block_weight * 4^depth`. All recorded contributions
have depth zero, and their sums recover the priorities exactly:

| Value | Use benefits | Live-through costs | Priority |
| --- | ---: | ---: | ---: |
| Tick callback | 128 | -10 | 118 |
| Fast-forward callback | 128 | -10 | 118 |
| Draw callback | 136 | -10 | 126 |
| EnterCriticalSection import value | 168 | -41 | 127 |

The first two callbacks receive benefits 96 and 32; draw receives 96 and 40.
The enter import receives 48, 40, 40 and 40, with nine live-through penalties.
Its priority therefore exceeds the strongest callback by one. The leave
import has observed priority 169 and receives ESI; the enter value receives
EBX, while callback values initially receive EAX and spill across the enter
calls. This establishes the current competition, without identifying the
original source property that reverses it.

Keep `.analysis/replay-callback-allocation/` and
`.analysis/replay-callback-costs/`. Each `allocation-control.json` binds its
normal and observed images, whole PDB extents and exhaustive linked fields.
`cost-breakdown.json` checks every contribution against the formula and sums;
the raw observations remain in `allocation.jsonl` and `priority-costs.jsonl`.

Seven further natural source controls preserve the 437-byte incomplete
result and all 28 preceding passes in the 33-owner scope: a `register`
declaration on a shared callback cursor, a free inline unregister helper, an explicit snapshot-slot
cursor/countdown, a conditional-expression manager reset, registry references,
the existing member helper under outer null checks, and a fastcall free
helper. Their sources and reports are retained beside the first observation.
These are verdict/extent results, not a claim that all trial bodies are
byte-identical. All controls are restored. The direct member-argument form
above is distinct from the guarded helper control, which kept an explicit
callback local.

### Globregs creates the promoted values

A third read-only observation locates their construction in `Globregs`
(v141 C2 RVA `0x1b3f5a`). Its entry has 134 linear tuples and no opcode-1807
preload markers; its return has 141 tuples and three markers for the leave
import, enter import and global replay-manager value. The double-alignment
and EBX-intrinsic passes preserve those three nodes. NColor turns the two
import markers into ordinary loads assigned to ESI and EBX, respectively.
The manager marker is eliminated or folded during that pass.

`MdmDetermineDoubleAlignAndFpo` executes once before NColor and again inside
it. The observation therefore has ten complete, properly nested entry/return
walks. All 33 primary bodies and both private EH blocks again reproduce the
ordinary link. Evidence is `.analysis/replay-preload-construction/`, including
`allocation-control.json`, `preload-summary.json` and the raw phase records.

### Import selection inside Globregs

Two further read-only observations reproduce all 33 primary bodies and both
private EH blocks from the 437-byte baseline. The selection walk has ten
complete entry/return records; the filtering walk has eighteen, with proper
nesting and no truncation. Evidence is in `.analysis/replay-global-selection/`
and `.analysis/replay-preload-filtering/`, including each `allocation-control.json`.

`AvoidAirlocks` (`0x1b207a`) introduces the two import preload markers:
134 tuples and no markers become 136 tuples and two markers. Their alias
symbols point directly to `__imp__EnterCriticalSection@4` and
`__imp__LeaveCriticalSection@4`. `CmdIdentifyImmedCandidates` does not insert
them. `Enterloads` (`0x1d72d0`) then adds twelve markers: five for the enabled
flag, six for the depth counter and one for the global replay-manager value.
`CreateGlobregs` (`0x13da99`) keeps the 152 tuples and fourteen markers;
`RewriteAsGlobregs` (`0x13ddc0`) leaves 158 tuples and fourteen markers.
`NColHandleWorthlessCandidates` (`0x1b4b70`) removes eleven markers, leaving
141 tuples and the three seen at Globregs return. Subsequent BLT, FP-constant
and volatile cleanup passes preserve that count.

The temporary CreateGlobregs allocation table contains 23 slots with 22
nonzero records. Its entries are provisional compiler records: source-symbol
and mapped-ordinal fields are usable during Create/Rewrite, but records are
freed or overwritten later and the table is zeroed by NColor return. Do not
interpret later storage as live symbol data. Separate flag entries can share
one mapped ordinal; the depth counter has six distinct mapped ranges.

The bounded locating disassembly in `avoid-airlocks-window.txt` identifies
`GrgFindNearestDominator` (`0x1ffcc1`), `CanExtendLivenessAux` (`0x259bf2`),
`GetEnterInsertPoint` (`0x264b03`) and `CmdInsertEnter` (`0x1526e4`) as possible
observation points for a future promotion question. This locates calls rather
than proving complete compiler-routine ownership. The successful source above
does not require further debugger links. A typed, named WinAPI enter pointer
was also tested; full field-aware comparison proves that control reproduces
all 33 baseline bodies and both EH blocks (`enter-input-control.json` under
`.analysis/replay-api-input/`).

## Status padding and import caching

`ScorefileStatus::init` (`0x449720`) remains 181 bytes against the 183-byte
target. The original caches EnterCriticalSection outside its padding loop;
the candidate calls its IAT slot inside the loop. Three controls preserve
the other ten Scorefile/RNG local passes:

| Control | Complete candidate | Finding |
| --- | ---: | --- |
| Name the RNG receiver | 183 bytes | Still loads the enter import in the loop; 36/183 bytes matched |
| Move the padding loop into an inline helper | 181 bytes | Same baseline result |
| Expand the RNG lock and state update directly in the loop | 181 bytes | Same baseline result |

The equal-length receiver control does not recover import caching. Its
complete strict report binds the import at offset `0x51`, inside the loop.
All three controls are restored. Sources, build logs and complete reports
remain under `.analysis/score-status-rng/`; `expanded-rng.json` additionally
checks restoration of the ReplayManager unit. Earlier exposure of the RNG
body alone does not explain the missing import cache.

### Status excludes EBX before allocating the imports (2026-12-03)

The fresh status baseline is still 181 bytes against the complete 183-byte
target. The target caches the enter import in EBX after `memset`; the
candidate uses the IAT operand inside the loop. The current source scope
contains all twelve annotated Scorefile, RNG and CriticalSections owners.

Four read-only C2 links under `.analysis/status-enter-cache/` reproduce the
full ordinary `.text`, relocations, read-only data outside verified debug
identity, and all twelve complete PDB owners. Every link exits normally;
all eighteen phase walks terminate. The retained collections distinguish
promotion, allocation costs, region selection and frame initialization.

`AvoidAirlocks` creates both import preload markers. They survive
`NColHandleWorthlessCandidates` and reach NColor. Both priorities are 312:
32 from the preheader definition, 384 from the call use and 104 in
live-through costs. The observed budget is 17. All six captured multi-block
priorities reproduce their actual terms; eight other totals have no captured
per-block terms. Enter is processed first and receives no assignment. Leave
receives a one-tuple EAX assignment; its native call still uses the IAT operand.

The usable register sets explain why priority alone cannot recover the target.
Both imports get EAX, ECX, EDX, ESI and EDI; EBX is absent. The cursor and
remaining count already use ESI and EDI. Physical ordinals are checked against
the actual assignment records: ordinal four is EBX, physical ID three.

The frame trace locates its removal in `NColMdPerFuncInit`, C2 RVA
`0x1b6a7f`. At `0x1b6afd`, the selected function has raw words `+0xb8 =
0x104800`, `+0xbc = 0`, `+0xc0 = 0`. The predicate
`(word_bc & 5) == 0 && (word_b8 & 0x28000000) == 0` selects the common
branch. The set contains ordinals `{1,2,3,4,6,7,8}` before its first clear
and `{1,2,3,6,7,8}` immediately afterward at `0x1b6b0b`. EBX is therefore
removed before either import's region selection. Both observed
`MdmDetermineDoubleAlignAndFpo` calls leave the relevant masked fields
unchanged. Those fields already select this branch at PreLower entry;
follow their producers before PreLower and the real frame/alignment context.
The public compiler PDB has no TPI records, so the raw offsets are retained
without inventing field names.

Further source controls are all restored:

| Control | Complete status bytes | Result |
| --- | ---: | --- |
| Explicit enter-function value before the expanded RNG loop | 181 | Import remains inside the loop |
| Cursor/countdown loop | 181 | Import remains inside the loop |
| `HARNESS_CALLED` through the real constructor caller | 181 | No closure |
| Fill helper taking the enter API as a parameter | 69 | Helper stays out of line; constructor also loses its pass |
| Force-inline that parameterized helper | 181 | No closure |
| Fixed nine-byte name `memcpy` | 181 | No closure |
| Copy from a used local constant name array | 181 | No closure |
| Local `Rng &` receiver | 183 | 36 bytes match; enter remains an IAT call |
| Scoped RNG lock ending before the seed read | 181 | Entire native `.text` and relocation table equal baseline |

Sources and disassembly are in `.analysis/status-enter/`; focused reports and
incremental logs use `.analysis/status-enter-*`. The out-of-line helper
retains ten passes; the other controls retain eleven. The final restored
report is `.analysis/status-enter-last-restored.json`, with eleven exact
owners and status still incomplete. No new owner closes here.

## Game-thread flag word (2026-12-13)

The `GameThreadFlags` bitfields and whole-word masks now have a common
32-bit union at `GameThread+0x88`. The stage-transition and game-state
paths, the Player shooting gate and both GUI music-restart tests use
the declared mask view instead of aliasing the bitfield object through
a scalar pointer. The existing replay-mode offset remains `0xac`.

The baseline and retained incremental reports under
`.analysis/gpt-web-20261213-r2/thread-{baseline,fields}.json` compare 97
owners (81 exact, 13 incomplete and three mismatch). All results, linked
fields and binding identities reproduce, and `.text`, `.data` and `.reloc`
are byte-identical. This recovers the shared state representation without
claiming an additional exact function.
