# Local artifacts and storage

Keep private inputs, the current incremental build, and active evidence in
place. Nothing under `.analysis/` or `build/` belongs in Git. Archives listed
here are local to this worktree; a fresh clone does not contain them.

## Live inputs and evidence

| Path | Purpose |
| --- | --- |
| `resources/th16.exe`, `../game_exe/` | Canonical Japanese v1.00a target and original supplied data (if available) |
| `build/reference-candidate/` | Current EXE/MAP/PDB, function map, receipt, and both incremental object trees (`obj/` and `sym/` with their dependency stamps) |
| `.tools/`, `.venv/`, `ghidra-project/` | Game-owned Wine prefix, tool selections, Python environment and game analyzer project |
| `_reference/johnthreekay-th16/` | Unmodified pinned reference |
| `.analysis/factory-native-ghidra/`, `.analysis/factory-runtime/`, `.analysis/ghidra/` | Factory/Ghidra working state |
| `.analysis/reference-audit.json` | Full audit written by `audit-reference.py`; regenerate after any source change |
| `.analysis/diff-tools/` | Local diff and rewrite-sweep scripts; see [NEXT_AGENT.md](NEXT_AGENT.md#local-diff-tools) |
| `.analysis/baseline-audit.json` | Audit of the last commit, the comparison base for `cmp.py` |
| `.analysis/gpt-web-20261215-r120/`, `.analysis/gpt-web-20261214-r119/final.json` | Old reports cited by knowledge notes; they do not describe the live executable |
| `.analysis/handoff-ready-20261214/addresses.txt` | An older focused scope; a full audit is now about as quick |

The older diagnostic scripts under `.analysis/gpt-web-20261214-r48/` and
`-r65/` remain where the knowledge notes cite them. Use a report and a
candidate image from the same build.

## Cold storage

Archive and manifest paths below are relative to `.analysis/`. Each manifest
records the archived paths, byte counts, and SHA-256 hashes. Members were
verified after decompression before removing the loose originals.

| Archive | Manifest | Contents |
| --- | --- | --- |
| `historical-trials-through-r120.tar.zst` | `historical-trials-through-r120.json` | Superseded r1–r120 trial files, pre-r88 handoff reports and receipts, and old build probes |
| `handoff-gpt-web-20261213-14.tar.zst` | `cleanup-gpt-web-20261214.json` | Earlier sweep of r1–r87 reports and trial images; this archive was left intact |
| `compiler-c2-14.10.tar.zst` | `compiler-c2-14.10.json` | Standalone `c2.dll` Ghidra project formerly under `build/c2-14.10/`; only needed for compiler IR investigation |

Search the manifests for the original relative path, then extract only the
members you need from the repository root. For example:

```sh
tar --zstd --keep-old-files -xf .analysis/historical-trials-through-r120.tar.zst \
    .analysis/handoff-ready-20261214/current-audit.json
```

To resume compiler investigation, restore that project separately:

```sh
tar --zstd --keep-old-files -xf .analysis/compiler-c2-14.10.tar.zst build/c2-14.10/
```

The December 2, 3, 12 and 13 archives named in older handoffs are not present
in this worktree. Refer to Git for the notes and source, and reproduce only
the needed control if the raw payload is unavailable.

## Cleanup policy

Keep the live incremental graph intact. Linker and compiler leftovers under
`.tools/wine/drive_c/users/*/Temp/` from interrupted builds are disposable when
no build is running. `build/toolchain-smoke/` is disposable:
`scripts/repo-python scripts/verify-toolchain.py --execute` regenerates it.
`.analysis/refbuild/` is disposable: `diff-tools/refbuild.sh` regenerates it.
Retain a few input-matched reports and the diagnostics that guide the next
source change, not every trial image, log, or repeated source snapshot. Record
useful failed approaches in the relevant knowledge page. Before unlinking
substantive evidence that is not reproducible from Git, verify its cold copy.
Do not use a blanket `git clean -fdx` or purge the game analyzer project, Wine
prefix, reference checkout, or Factory working state.
