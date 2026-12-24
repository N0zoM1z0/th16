# Reconstruction roadmap

Subsystem leads were written on 2026-12-14; byte counts and remaining
differences in this table may have moved since. The [handoff](NEXT_AGENT.md)
has the current measurements and open owners. The [knowledge index](knowledge/README.md)
links source controls and ownership evidence. Dated handoff files preserve
older leads; their byte counts do not rank remaining effort.

Choose an owner with a concrete source or ownership question. A small byte
delta alone does not make a productive next target. Read the existing failed
controls before repeating pointer, declaration-order or helper variants.

## Current work by subsystem

| Area | Remaining question | Starting evidence |
| --- | --- | --- |
| ANM loading | Entry/script count allocation and removed first guard; texture reload receiver lifetime | [Loader inputs](knowledge/anm-loader-compiler-inputs.md) |
| ANM rendering and text | Frame/alignment and scalar operand lifetimes; font-index/height allocation | [Device context](knowledge/anm-device-context.md), [text formatting](knowledge/anm-text-format-inputs.md) |
| Replay save | Remaining snapshot schedule, output addressing and header writes; compressed-size versus CloseHandle allocation | [Save inputs](knowledge/replay-save-inputs.md) |
| Text pixels | Blur induction placement and width lifetimes; bleed-color channel/cursor storage | [Pixel inputs](knowledge/text-alpha-inputs.md) |
| Bullet, player and collision | State-clock register lifetime, box scheduling, movement dataflow and complete collision owners | [Player tick](knowledge/player-tick-geometry.md), [bullet context](knowledge/bullet-compiler-context.md), [collision inputs](knowledge/collision-predicate-endpoints.md) |
| Laser and player shots | Line EX continuation, movement/offscreen inputs, cancellation and piercing load overlap | [Line tick](knowledge/line-tick-inputs.md), [EX trace](knowledge/line-run-ex-compiler-trace.md), [piercing](knowledge/table-entry-scopes.md#compiler-input-lifetimes) |
| Menus, pause and ending | First-show `0x65` return slot; screenshot source/entry schedule after recovered stack reuse; ending storage | [Title context](knowledge/title-menu-compiler-context.md), [pause context](knowledge/pause-menu-compiler-context.md), [ending context](knowledge/ending-initialize-compiler-context.md) |
| GUI | Notice dispatch and score/gauge frame context; dialogue is locally exact | [Dialogue closure](knowledge/dialogue-position-array-exact.md#closed-scale-the-existing-xy-view-in-place), [GUI context](knowledge/gui-compiler-context.md) |
| Large ECL dispatch | Recover the upper switch layout after the vector reset and the lower integer result tails; preserve EH and recovered arithmetic and laser paths | [Upper ECL](knowledge/ecl-boss-eh.md), [lower ECL](knowledge/remapped-owner-scopes.md#2026-12-12--lower-ecl-result-tails) |
| Startup and audio | WinMain loop/status and import lifetimes; sound queue induction and copy addressing | [Startup trials](knowledge/winmain-loop-inputs.md), [sound queue](knowledge/audio-scalar-and-sound-data.md) |
| Status and snapshots | Lock-import register availability and coupled read/pointer stack homes | [Status inputs](knowledge/status-and-replay-lock-inputs.md), [snapshot inputs](knowledge/anm-snapshot-read-inputs.md) |
| Runtime and inventory | Remaining original owners outside the candidate set, source-origin review and whole-image validation | [Reference evaluation](REFERENCE_IMPORT.md), [math identities](knowledge/math-runtime-identities.md) |

Choose a substantial owner and an independent leaf, not only near-exact functions.
The published chart and `config/reference-functions.csv` are snapshots, not
a current-tree or Factory acceptance ledger.

## Shared dependencies

Translation-unit boundaries, call-provider visibility, inline aggregate
construction and actual value lifetimes affect this v141 LTCG build. Compare
known consumers when changing shared vectors, timers, transform-state views,
headers, signatures or `HARNESS_CALLED` declarations. Keep the complete ECL
owner, synthetic EH siblings and reviewed switch tables in their affected
scope.

Dead-double placeholders and `volatile` operand-order casts are compiler
context, not game code. Add or move one only when a full audit shows which
owners it gains and that none is lost, and do not remove them as cosmetic
cleanup. A natural replacement must preserve the related complete owners. Source
moves and bulk formatting also deserve an input/consumer review.

## Evidence and iteration

Use the retained incremental build and focused complete-owner comparisons.
Wait for linking to finish before reading its PE, and for an audit to finish
before changing its inputs. Preserve extents, relocations, EH, switch ownership
and independent field bindings. A disassembly difference or similarity score
cannot establish exactness.

A read-only compiler observer must reproduce the ordinary native owners before
its traces are interpreted. Restore archived inputs using
[ARTIFACTS.md](ARTIFACTS.md); old controls may need historical source/recipe
inputs regenerated. A prefix trace only explains its captured prefix.

Use the shared [workflow named in AGENTS.md](../AGENTS.md). Keep concise
findings and coherent local commits with plain messages. Push only on
request. Reserve clean builds and broad replay for meaningful milestones or
demonstrated dependency problems; routine iterations use affected scopes.
