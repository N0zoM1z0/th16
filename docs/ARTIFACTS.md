# Local artifacts and storage

Updated 2026-12-03 for the agent handoff. The current incremental build and
private reconstruction inputs are retained. Bulk diagnostic evidence is
compressed losslessly; current summaries and selected reports remain directly
readable.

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
| `.analysis/handoff-restored-20261203.json` | Restored 210-owner scope: 198 exact, 3 incomplete, 9 mismatch |
| `.analysis/reference-audit.json` | Historical import audit used by diagnostic scripts |
| `.analysis/full-scan-98e4642.json.gz` | Superseded 1,097-pass full report |
| `.analysis/step-back-compiler/` | Pinned C2 PDB, public symbols, symbol index and local scripts |
| `.analysis/claude-tools/` | Existing diagnostics, including required `p/stub.obj` |
| `.analysis/factory-*`, `.analysis/ghidra/` | Operator registration, runtime/analyzer state and cached context |
| `.analysis/th16-pilot-*`, `.analysis/th16-follow-up-state/` | Historical isolated pilot receipts |
| `.analysis/handoff-evidence-20261202.tar.xz` | December 2 bulk reports and native/trace packets |
| `.analysis/handoff-evidence-20261203.tar.xz` | Later diagnostic binaries, large nested reports and raw traces |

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

When a packet spans both archives, restore December 2 first, then December 3.
The later archive does not replace the earlier one. Top-level JSON reports
remain readable, including reports required by observer scripts. Native
images, PDBs, MAPs and large nested traces need extraction before those
scripts are rerun.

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

## Further cleanup

Keep the current build graph, target, tools, environments, projects, reference
checkout and Factory registration. Keep the evidence archive and its manifest.
Check packet dependencies before removing other ignored files. Python caches
and confirmed temporary outputs can be regenerated. An archived report remains
evidence for its recorded checkpoint, not a fresh Oracle result or Factory
acceptance.
