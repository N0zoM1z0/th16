# Local artifacts and storage

Updated 2026-12-14. Keep private inputs, the current incremental build and
active evidence in place. Never commit game binaries, private analysis or
build outputs. Historical storage records are preserved in Git
(`git show 1caca82:docs/ARTIFACTS.md`); their presence is not guaranteed.

## Verified live inputs

| Path | Purpose |
| --- | --- |
| `resources/th16.exe` | Canonical Japanese v1.00a target |
| `../game_exe/` | Original supplied game files, if available on this host; not cleaned |
| `build/reference-candidate/` | Current PE/MAP/PDB, receipt, objects, incremental dependencies and probe inputs |
| `build/c2-14.10/` | Compiler Ghidra project and observer context |
| `.tools/`, `.venv/`, `ghidra-project/` | Game-owned Wine prefix, tool selections, Python environment and analyzer project |
| `_reference/johnthreekay-th16/` | Unmodified pinned reference |
| `.analysis/factory-native-ghidra/`, `.analysis/factory-runtime/`, `.analysis/ghidra/` | Live Factory/Ghidra state and caches; not cleaned |
| `.analysis/handoff-ready-20261214/` | Current scoped audit, pre-cleanup audit, scope, build receipts/logs, section verification and storage measurements |
| `.analysis/gpt-web-20261214-r84-kF1LfU/` through `r87-wD8d9a/` | Selected retained report/image pairs, source trials and case listings |
| `.analysis/gpt-web-20261214-r48/owner-score.py`, `.analysis/gpt-web-20261214-r65/{case-report,lower-cases}.py` | Reusable diagnostic scripts |

The current report is `handoff-ready-20261214/current-audit.json`, not the
older `scoped-audit.json` from before comment cleanup. The live build receipt
and report artifact hashes agree; see [NEXT_AGENT.md](NEXT_AGENT.md).

## Verified archive

| Archive (relative to `.analysis/`) | Manifest |
| --- | --- |
| `handoff-gpt-web-20261213-14.tar.zst` | `cleanup-gpt-web-20261214.json` |

The December 14 cleanup archived 1,112 superseded trial JSON/EXE/native
artifacts (831,253,282 bytes) into a 66,490,497-byte zstd archive. Every
decompressed member's path, size and SHA-256 was checked before the original
files were unlinked; the manifest records the member checksums and archive
hash. Net savings after the manifest are 764,574,558 bytes (about 729 MiB).
The original target, candidate EXE/MAP/PDB, function map and build receipt
were verified unchanged during archival. A subsequent incremental build
refreshes the comment-only source identity without altering text, data or
relocations. No toolchain, game/analyzer project, source snapshot, diagnostic
script or live incremental object was removed.

All older r1–r83 trial source snapshots, logs, assembly excerpts and scope
lists remain available at their original paths. The bulk JSON and executable
artifacts are now archive members. Selected r84–r87 retained checkpoints
remain live; other reports and images in those directories are also archived.
The archive is private ignored data, not part of Git and not a substitute
for a current Oracle run.

### Restore an archived member

Run from the repository root. Search the manifest or list archive members
before extraction. Paths include the `.analysis/` prefix.

```sh
tar --zstd -tf .analysis/handoff-gpt-web-20261213-14.tar.zst

# Example: restore the historical Player movement baseline and image.
tar --zstd -xf .analysis/handoff-gpt-web-20261213-14.tar.zst \
    .analysis/gpt-web-20261214-r79/turn-copy-and-run-scope.json \
    .analysis/gpt-web-20261214-r79/turn-copy-and-run.exe
```

Restore only the members needed. Do not overwrite a newer live file with a
historical artifact. Use the archived source snapshot and corresponding
image/report together when interpreting a trial.

### Older archives are not present in this worktree

The December 2, 3, 12 and 13 archive bundles and manifests listed in the
previous version of this document are absent from the live December 14
inventory, as are the older `handoff-ready-20261213`,
`handoff-ready-20261212`, `current-scan.json` and `reference-audit.json`
payloads. Their tracked notes and prior source remain in Git. Recovery from
an external copy has not been verified. Do not promise extraction of an
absent archive or pass a historical report off as current. Reproduce only
the needed control with the corresponding source and tools if no private
copy is available.

## Further cleanup policy

Retain the current incremental graph and authoritative private inputs.
Remove regenerated Python bytecode or confirmed disposable temporary outputs
only. For substantive analysis evidence, archive with a verified checksum
manifest before unlinking. Do not use blanket `git clean -fdx`, delete the
Wine prefix, drop the reference checkout, or purge Ghidra projects. A
historical note may reference a missing private input; explicitly document
that limitation rather than inventing a new receipt.
