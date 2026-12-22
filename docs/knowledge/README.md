# Reconstruction knowledge index

Start with [the current handoff](../NEXT_AGENT.md). These notes document compiler
investigations, source trials and evidence used by the Oracle review profiles.
Measurements belong to the checkpoint named in each note. The handoff links
the live scoped comparison and distinguishes older broad reports from it.
The shared Factory snapshot remains inventory-only, with no Oracle results.

Retained compiler evidence and private inputs live under `.analysis/`.
The December 13–14 trial reports and native artifacts have a verified
lossless archive; source snapshots, scripts and selected reports remain live.
Several older private archives and payloads are absent from this worktree. Read
[artifact availability and recovery](../ARTIFACTS.md) before rerunning a control.
Earlier tracked notes remain searchable in Git history. `scripts/progress.py`
requires an input-matched audit before reporting project totals.

## Recent source work

| Topic | Files |
| --- | --- |
| Pause snapshot storage | [Recovered handle/source lifetime and remaining texture-index schedule](pause-menu-compiler-context.md) |
| Title return slots | [Shared background recreation result and the remaining first-show difference](title-menu-compiler-context.md#share-only-the-recreation-return-slot) |
| Large ECL interpreters | [Beam result PHI extraction](ecl-boss-eh.md#where-the-beams-planar-additions-merge), [lower result tails](remapped-owner-scopes.md#2026-12-12--lower-ecl-result-tails) |
| Player geometry, clocks and movement | [Box operands, scaled clock stores and effect handle lifetimes](player-tick-geometry.md) |
| Complete LZSS decompression | [Shared bit-result lifetime](lzss-bit-result-inputs.md) |
| Complete sound-buffer loading | [COM receiver and cleanup inputs](sound-buffer-load-inputs.md) |
| Complete texture conversion | [Byte channels and neighbor cursors](texture-channel-inputs.md) |
| Complete ASCII compaction | [Independent timer and indexed source traversal](ascii-position-compiler.md#matching-the-source-traversal) |
| Startup loop and restart status | [WinMain helper boundaries, import allocation and EH caller dependency](winmain-loop-inputs.md) |
| Call arguments and tail copies | [Unused stack arguments and stores that block merges](unused-arguments-and-tail-merges.md) |
| Vector steps and inline lookups | [Component order and null returns](vector-component-order.md) |
| Collision predicates | [Declaration, swap and write order](declaration-and-swap-order.md) |
| Sound queue | [Count-cache induction and name-selection controls](audio-scalar-and-sound-data.md) |
| Status initialization | [Lock-import register availability before allocation](status-and-replay-lock-inputs.md) |
| Snapshot loading | [Coupled read and callback-pointer stack homes](anm-snapshot-read-inputs.md) |
| Replay saving | [Snapshot/chunk inputs, header writes and allocation](replay-save-inputs.md) |
| Text pixel processing | [Bleed channels, blur induction and width lifetimes](text-alpha-inputs.md) |
| ANM interpreter and freeze guard | [Complete-owner trials and bounded compiler trace](interpreter-and-laser-complete-owner-trials.md#freeze-branch-formation-2026-12-02) |
| ANM loading | [Counts, guard removal and compiler inputs](anm-loader-compiler-inputs.md) |
| ANM text formatting | [Font index and height allocation](anm-text-format-inputs.md) |
| ANM fan drawing | [Device/vtable numbering, equal priorities and operation order](anm-device-context.md#fan-lifetime-numbering-2026-12-02) |
| Collision geometry | [Endpoint lifetimes and the independently derived edge-array limit](collision-predicate-endpoints.md#edge-array-limit-identity) |
| Piercing damage | [Input overlap before allocation](table-entry-scopes.md#compiler-input-lifetimes) |
| Line laser motion | [Geometry and scale inputs](line-tick-inputs.md) |
| Player bullet ages | [Timer induction and stack storage](player-bullet-age-compiler.md) |
| ASCII and polar motion | [ASCII drawing and compaction inputs](ascii-position-compiler.md), [angle inputs](angle-difference-inputs.md) |

## Ownership and other subsystem evidence

| Topic | Files |
| --- | --- |
| Active Line EX layout | [Cursor, aliasing, flow cleanup and caller/register context](line-run-ex-compiler-trace.md) |
| GUI compiler and ownership frontier | [Notice extent, caller graph and frame selection](gui-compiler-context.md) |
| Item power pickup | [One-level operation and inline argument copies](item-power-inputs.md) |
| ANM world-position inputs | [Parent Y address identity and stack protection](world-position-inputs.md) |
| Integer vector result construction | [Complete RGB interpolation and early LEA operand order](integer-interpolator-compiler-context.md) |
| Paired 2D interpolation frontier | [Curve inputs, paired original bodies and native operand ordering](float2-interpolator-compiler-context.md) |
| Ending and stage linkage frontier | [Ending allocation lifetimes, stack colors and unreviewed EH](ending-initialize-compiler-context.md) |
| Closed enemy and curve owners | [Enemy interpolators](enemy-interpolators-compiler-trace.md), [curve tick](curve-tick-compiler-trace.md), [curve step-back](curve-step-back-compiler-trace.md), [curve EX](curve-run-ex-compiler-trace.md) |
| Strict comparison and linkages | [Reference evaluation](../REFERENCE_IMPORT.md), [reviewed linkages](reviewed-linkages.md), [replay format](replay-format-linkage.md), [season names](season-name-linkage.md) |
| EH and class metadata | [EH handlers](eh-handlers.md), [empty EBX/ESI frames](ebx-esi-empty-eh.md), [shared empty frames](shared-empty-eh-frames.md), [enemy](enemy-empty-eh.md), [single-state terminal graphs](single-state-terminate-eh.md), [terminate chain](terminate-destructor-eh.md), [allocation cleanup](allocation-cleanup-eh.md), [member constructors](member-constructor-eh.md), [array/thread constructors](array-thread-constructor-eh.md), [AnmManager constructor](anm-constructor-eh.md), [sound tables](sound-eh-vftables.md), [ECL vftables](ecl-vftable-identities.md), [Gui destructor](gui-destructor-exact.md) |
| Owner scopes and dispatch | [Bounded switches](switch-ownership.md), [compound owners](compound-owner-scopes.md), [remapped owners](remapped-owner-scopes.md), [direct-table owners](direct-owner-scopes.md), [upper ECL frame store](upper-ecl-frame-store-scope.md), [special vertices](special-vertices-scope.md), [masked effect](masked-effect-exact.md), [dialogue VM](dialogue-position-array-exact.md) |
| Entries and callbacks | [Runtime entries](runtime-entry-scopes.md), [registered callbacks](registered-callbacks.md), [callback tables](table-entry-scopes.md), [Anm callbacks](anm-callback-scopes.md), [Anm private dispatch](anm-private-dispatch.md), [manager callbacks](manager-callbacks.md), [manager wrappers](manager-wrapper-scopes.md), [static sin/cos](static-sincos-ownership.md), [further sin/cos](further-sincos-scopes.md) |
| Runtime and literal identities | [Conversion runtime](conversion-runtime.md), [math runtime](math-runtime-identities.md), [atan2](atan2-runtime-identities.md), [failure/tangent](failure-tangent-runtime.md), [loader errors](loader-error-identities.md), [COMISD literals](comisd-literal-identities.md), [timing literals](timing-literal-identities.md), [replay literals](replay-literal-identities.md), [menu literals](menu-literal-identities.md), [stage/time](stage-time-identities.md) |
| Audio | [Initialization](audio-isa-aligned-eh.md), [rand/vector](audio-rand-vector-identities.md), [release/strncmp](audio-release-strncmp.md), [sound data](audio-scalar-and-sound-data.md) |
| Source-context notes cited by code | [Player](player-context-trials.md), [Boss counter/stage fog](boss-counter-and-stage-fog-trials.md), [camera sky/Boss query](camera-sky-and-boss-query-trials.md), [interpreter/laser/menu](interpreter-and-laser-complete-owner-trials.md) |
| Setup | [Bootstrap](../BOOTSTRAP.md), [shared tools](../SHARED_TOOLS.md), [artifacts](../ARTIFACTS.md) |
