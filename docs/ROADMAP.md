# Reconstruction roadmap

Updated 2026-12-03. [NEXT_AGENT.md](NEXT_AGENT.md) distinguishes the latest full
audit from subsequent focused results and records the current worktree state.
The [knowledge index](knowledge/README.md) links source controls and ownership
evidence. The [detailed handoff](HANDOFF_20261202.md) preserves earlier
candidate leads; their historical byte counts are not a ranking of remaining
effort.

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
| Bullet, player and collision | Movement dataflow, caller alignment and complete collision owners | [Bullet context](knowledge/bullet-compiler-context.md), [bullet ages](knowledge/player-bullet-age-compiler.md), [collision inputs](knowledge/collision-predicate-endpoints.md) |
| Laser and player shots | Movement/offscreen inputs, EX cursor lifetimes, cancellation and piercing load overlap | [Line tick](knowledge/line-tick-inputs.md), [EX trace](knowledge/line-run-ex-compiler-trace.md), [piercing](knowledge/table-entry-scopes.md#compiler-input-lifetimes) |
| Menus, pause and ending | Temporary/return-object storage, frame selection and SIMD key reduction | [Title context](knowledge/title-menu-compiler-context.md), [pause context](knowledge/pause-menu-compiler-context.md), [ending context](knowledge/ending-initialize-compiler-context.md) |
| GUI | Dialogue X scaling still takes reviewed switch padding; notice dispatch and score/gauge frame context remain open | [Dialogue coordinates](knowledge/dialogue-position-array-exact.md), [GUI context](knowledge/gui-compiler-context.md) |
| Large ECL dispatch | Preserve branch-local opcode-601 vectors while recovering the complete owner and cleanup graph | [ECL boss](knowledge/ecl-boss-eh.md) |
| Startup and audio | WinMain loop/status and import lifetimes; sound queue induction and copy addressing | [Startup trials](knowledge/winmain-loop-inputs.md), [sound queue](knowledge/audio-scalar-and-sound-data.md) |
| Status and snapshots | Lock-import register availability and coupled read/pointer stack homes | [Status inputs](knowledge/status-and-replay-lock-inputs.md), [snapshot inputs](knowledge/anm-snapshot-read-inputs.md) |
| Runtime and inventory | Remaining original owners outside the candidate set, source-origin review and whole-image validation | [Reference evaluation](REFERENCE_IMPORT.md), [math identities](knowledge/math-runtime-identities.md) |

The [ANM interpreter](knowledge/interpreter-and-laser-complete-owner-trials.md#share-the-scalar-writeback-and-advance)
now passes all 14,177 bytes in the local strict comparison. Other recent
closures include ASCII compaction, LZSS decompression, sound-buffer loading
and texture conversion. Preserve their passing source and affected consumers.
Other established closures include Bullet manager/wrap/move/clear,
curve acceleration and cancellation, menu difficulty and score-name entry,
integer interpolation, collision predicates and popup ticking. Current results
come from the latest full report and later focused reports linked in the
handoff. Historical progress charts and `config/reference-functions.csv` do
not track the current tree.

## Shared dependencies

Translation-unit boundaries, call-provider visibility, inline aggregate
construction and actual value lifetimes affect this v141 LTCG build. Compare
known consumers when changing shared vectors, timers, transform-state views,
headers, signatures or `HARNESS_CALLED` declarations. Keep the complete ECL
owner, synthetic EH siblings and reviewed switch tables in their affected
scope.

Existing dead-double placeholders and `volatile` operand-order casts are
legacy dependencies. Do not spread them or remove them as cosmetic cleanup.
A natural replacement must preserve the related complete owners. Source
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
findings and coherent local commits with the user's prefix. Push only on
request. Reserve clean builds and broad replay for meaningful milestones or
demonstrated dependency problems; routine iterations use affected scopes.
