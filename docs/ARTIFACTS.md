# Local artifacts and storage

Updated 2026-12-03 after the later handoff cleanup. Keep the incremental
build and private reconstruction inputs in place. Bulk diagnostic evidence is
archived losslessly; current summaries and selected reports remain readable.

## Current working state

| Path | Retained purpose |
| --- | --- |
| `resources/th16.exe`, `../game_exe/` | Canonical target and supplied game files |
| `build/reference-candidate/` | Current PE/MAP/PDB, receipt, objects and incremental dependencies |
| `build/toolchain-smoke/` | Existing toolchain smoke output |
| `.tools/`, `.venv/` | Game-owned Wine state, shared-tool selectors and Python environment |
| `ghidra-project/` | Game and compiler analyzer projects |
| `_reference/johnthreekay-th16/` | Unmodified pinned reference checkout |
| `.analysis/current-scan.json` | Latest full local strict audit: 1,100 exact, 29 mismatch, 86 incomplete; predates subsequent focused changes |
| `.analysis/handoff-current-20261203/` | Current 292-owner comparison, address scope and incremental build log |
| `.analysis/handoff-restored-20261203.json` | Earlier 210-owner handoff checkpoint, not the current baseline |
| `.analysis/reference-audit.json` | Historical import audit used by diagnostic scripts |
| `.analysis/full-scan-98e4642.json.gz` | Superseded 1,097-pass full report |
| `.analysis/step-back-compiler/` | Pinned C2 PDB, public symbols, symbol index and local scripts |
| `.analysis/claude-tools/` | Existing diagnostics, including required `p/stub.obj` |
| `.analysis/factory-*`, `.analysis/ghidra/` | Operator registration, runtime/analyzer state and cached context |
| `.analysis/th16-pilot-*`, `.analysis/th16-follow-up-state/` | Historical isolated pilot receipts |
| `.analysis/handoff-evidence-20261202.tar.xz` | December 2 bulk reports and native/trace packets |
| `.analysis/handoff-evidence-20261203.tar.xz` | Earlier December 3 diagnostic binaries and raw traces |
| `.analysis/handoff-evidence-20261203-later.tar.zst` | Native artifacts and large raw traces from the later checkpoints |
| `.analysis/handoff-reports-20261203-later.tar.zst` | Large superseded trial reports; retained/restored checkpoints are still loose |

Current closure and frontier reports named in [NEXT_AGENT.md](NEXT_AGENT.md)
remain uncompressed, including LZSS, sound load, texture conversion, replay
save, piercing, line tick and text blur. `anm-freeze-restored.json` and
`text-blur-retained.json`, required by the current observer controls, remain
available. Source snapshots, scripts, response files, logs, diagnostic diffs,
small summaries and control receipts remain at their original paths.

## Recover archived evidence

Run these commands from the repository root. Archive members use their original
`.analysis/...` paths.

```sh
# List the stored members.
tar -tJf .analysis/handoff-evidence-20261202.tar.xz

# Restore one report.
tar -xJf .analysis/handoff-evidence-20261202.tar.xz .analysis/anm-freeze-baseline.json

# Restore a compiler packet before running its control.py.
tar -xJf .analysis/handoff-evidence-20261202.tar.xz --wildcards '.analysis/anm-freeze-tracing/*'
```

For the December 3 status, snapshot, sound, player, blur and startup packets,
use the newer archive, for example:

```sh
tar -tJf .analysis/handoff-evidence-20261203.tar.xz
tar -xJf .analysis/handoff-evidence-20261203.tar.xz --wildcards '.analysis/status-enter-cache/*'
tar -xJf .analysis/handoff-evidence-20261203.tar.xz --wildcards '.analysis/winmain-loop-source/*'
```

The later archives can be listed and restored with GNU tar and `zstd` on
`PATH`. For example, to recover the native inputs and raw trace for the
line-laser motion observer, and the report for the three-pointer Replay trial:

```sh
tar --zstd -tf .analysis/handoff-evidence-20261203-later.tar.zst
tar --zstd -xf .analysis/handoff-evidence-20261203-later.tar.zst --wildcards '.analysis/line-step-phase/*'
tar --zstd -xf .analysis/handoff-reports-20261203-later.tar.zst .analysis/replay-save-write-focus/header-three-pointer-reads.json
```

When a packet spans archives, restore the original paths in chronological
order: December 2, earlier December 3, then the later bundles. They are
additive. Top-level JSON reports and the current replay scopes remain loose.
Restore a packet's PDB, MAP, image and raw trace before rerunning its
control script.

The December 2 packet extraction also works for `blur-c2-allocation`,
`replay-c2-baseline`, `replay-c2-reloaded`, the piercing packets and the ANM loader packets. A script
that needs another archived report must have that report restored too. Preserve
the original input identities; do not rewrite old receipts for a new build.

These archives contain evidence that existed at their respective cleanups.
They cannot recover payloads permanently removed by earlier cleanups. Historical
notes may cite those older missing paths; their findings and source checkpoints
remain in the notes and Git history.

## Handoff cleanup on 2026-12-02

The cleanup archived **299 files**, approximately **293.4 MiB** before
compression, into a **15.94 MiB** archive. Every member was checked against its
original SHA-256 before the loose copy was removed. It also deleted **28
regenerable Python cache files**. Allocated storage under `.analysis/` fell
from about **381.3 MiB to 103.3 MiB**, reclaiming approximately **278.0 MiB**.

The exact member list, hashes, cache deletions and byte counts are in
`.analysis/cleanup-20261202-handoff.json`. The archive SHA-256 is recorded there.
`.analysis/handoff-cleanup-protected.json.gz` records the protected build,
inputs, analyzer state, tools, reference checkout and tracked machine inputs.
All 3,205 protected files were checked after cleanup. The three pre-existing
source modifications and the stash remain untouched.

For the December 2 handoff, the full audit was refreshed against the existing
build. No source implementation, compiler recipe or incremental build output
changed during that cleanup.
The earlier 2026-11-26 through 2026-12-02 storage figures are historical;
prior versions of this document and surviving `cleanup-*` manifests retain
those records.

## Handoff cleanup on 2026-12-03

The cleanup archived **591 diagnostic files**, approximately
**672.3 MiB** before compression, into
`.analysis/handoff-evidence-20261203.tar.xz` (**53.23 MiB**). Each archived
member was verified against its original SHA-256 before its loose copy was
removed. Another **25 regenerable Python cache files** were deleted.
Allocated `.analysis/` storage fell from **897.9 MiB to 281.6 MiB**,
reclaiming **616.3 MiB**, including the cost of the new archive and manifest.

The member hashes, archive digest, cache deletions and storage measurements
are retained in `.analysis/cleanup-20261203-handoff.json`. The complete current
build graph, three protected dirty sources and stash were checked before and
after cleanup and are unchanged. Tools, private game inputs, analyzer projects,
the reference checkout, Factory runtime and pilot receipts were excluded.

Before cleanup, the failed sound-name and WinMain sources were restored and
the existing build was updated incrementally. The complete 210-owner replay
returns to its baseline: 198 exact, 3 incomplete and 9 mismatch. Its readable
report is `.analysis/handoff-restored-20261203.json`. No full audit or cold
replay was run for this handoff.

## Later handoff cleanup on 2026-12-03

The cleanup archived 376 native artifacts and raw traces (576.12 MiB) into a
95.48 MiB bundle, and 234 large superseded reports (231.74 MiB) into a 2.66 MiB
bundle. It verified every restored member against its original SHA-256 before
unlinking the loose copy. It also removed 26 regenerable Python cache files.
Allocated `.analysis/` storage fell from about 1,224.0 MiB to 513.2 MiB,
reclaiming about **710.8 MiB** including the archives and manifests.

The two member lists, archive digests and byte counts are in
`.analysis/cleanup-20261203-later.json` and
`.analysis/cleanup-20261203-later-reports.json`. The cleanup verified all 582
files in the current incremental graph and preserved the target, the three
pre-existing source edits and the stash. The current 292-owner comparison,
`.analysis/handoff-current-20261203/strict.json`, is loose and ready to read.

## Further cleanup

Keep the current build graph, target, tools, environments, projects, reference
checkout and Factory registration. Keep the evidence archives and manifests.
Check packet dependencies before removing other ignored files. Python caches
and confirmed temporary outputs can be regenerated. An archived report remains
evidence for its recorded checkpoint, not a fresh Oracle result or Factory
acceptance.
