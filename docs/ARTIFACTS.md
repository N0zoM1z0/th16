# Local artifacts and storage

Updated 2026-12-02 for the agent handoff. The current incremental build and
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
| `.analysis/current-scan.json` | Current full local strict audit: 1,100 exact, 29 mismatch, 86 incomplete |
| `.analysis/reference-audit.json` | Historical import audit used by diagnostic scripts |
| `.analysis/full-scan-98e4642.json.gz` | Superseded 1,097-pass full report |
| `.analysis/step-back-compiler/` | Pinned C2 PDB, public symbols, symbol index and local scripts |
| `.analysis/claude-tools/` | Existing diagnostics, including required `p/stub.obj` |
| `.analysis/factory-*`, `.analysis/ghidra/` | Operator registration, runtime/analyzer state and cached context |
| `.analysis/th16-pilot-*`, `.analysis/th16-follow-up-state/` | Historical isolated pilot receipts |
| `.analysis/handoff-evidence-20261202.tar.xz` | Archived bulk reports, native observer images/PDBs/MAPs and raw traces |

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

The same packet extraction works for `blur-c2-allocation`, `replay-c2-baseline`,
`replay-c2-reloaded`, the piercing packets and the ANM loader packets. A script
that needs another archived report must have that report restored too. Preserve
the original input identities; do not rewrite old receipts for a new build.

This archive contains the recent evidence that existed at this cleanup. It
cannot recover payloads permanently removed by earlier cleanups. Historical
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

The full audit was refreshed against the existing build for this handoff.
No source implementation, compiler recipe or incremental build output changed.
The earlier 2026-11-26 through 2026-12-02 storage figures are historical;
prior versions of this document and surviving `cleanup-*` manifests retain
those records.

## Further cleanup

Keep the current build graph, target, tools, environments, projects, reference
checkout and Factory registration. Keep the evidence archive and its manifest.
Check packet dependencies before removing other ignored files. Python caches
and confirmed temporary outputs can be regenerated. An archived report remains
evidence for its recorded checkpoint, not a fresh Oracle result or Factory
acceptance.
