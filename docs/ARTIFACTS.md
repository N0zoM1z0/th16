# Local artifacts and storage

Updated 2026-12-12. Keep the incremental build and private inputs in place.
Bulk trial diagnostics can be restored from the verified local archives below.
Do not commit any of these private inputs or outputs.

## Keep in place

| Path | Purpose |
| --- | --- |
| `resources/th16.exe`, `../game_exe/` | Canonical private target and supplied game files |
| `build/reference-candidate/` | Current PE/MAP/PDB, receipt, objects and incremental dependencies |
| `.tools/`, `.venv/`, `ghidra-project/` | Game-owned Wine prefix, tool selections, Python and analyzer projects |
| `_reference/johnthreekay-th16/` | Unmodified pinned reference checkout |
| `.analysis/handoff-ready-20261212/` | Current scoped strict audit, switch diagnostics, build and audit logs, and comparisons with prior scopes |
| `.analysis/current-scan.json`, `.analysis/handoff-ready-20261203/` | Historical full local audit and December 3 scoped handoff; not current-tree evidence |
| `.analysis/reference-audit.json`, `.analysis/handoff-current-20261203/` | Earlier reference and handoff comparison inputs still used by diagnostic controls |
| `.analysis/step-back-compiler/`, `.analysis/claude-tools/` | Pinned C2 PDB, compiler symbol index and scripts; `p/stub.obj` is a diagnostic input |
| `.analysis/factory-*`, `.analysis/ghidra/` | Local Factory registration, analyzer state and cached context |
| `.analysis/th16-pilot-*`, `.analysis/th16-follow-up-state/` | Isolated historical pilot receipts |

The current handoff report, baseline and retained comparison reports stay
in place, along with diagnostic source snapshots, scopes, scripts and
response files. Bulky rejected trial reports, private relinks and some raw
traces are archived under their original relative paths. Debug relinks are
observer inputs, not substitutes for the live build.

## Evidence archives

All entries below are relative to `.analysis/`. Each manifest lists the
members, byte counts and checksums verified before unlinking the originals.

| Archive | Contents | Manifest |
| --- | --- | --- |
| `handoff-native-20261212.tar.zst` | ECL, Player and title observer artifacts: trial PE/MAP/PDBs and large raw traces | `cleanup-native-20261212.json` |
| `handoff-reports-20261212.tar.zst` | Superseded ECL, Player and title trial reports and case diagnostics | `cleanup-reports-20261212.json` |
| `handoff-roi-native-20261203.tar.zst` | Recent Pause, Title, Bullet, Gui and related compiler packets: trial images, symbols, maps and large traces | `cleanup-roi-native-20261203.json` |
| `handoff-roi-reports-20261203.tar.zst` | Superseded reports from those trials, including native link controls' ordinary comparison inputs | `cleanup-roi-reports-20261203.json` |
| `handoff-evidence-20261203-later.tar.zst` | Earlier December 3 native artifacts and traces, including later line-laser controls | `cleanup-20261203-later.json` |
| `handoff-reports-20261203-later.tar.zst` | Superseded earlier December 3 trial reports | `cleanup-20261203-later-reports.json` |
| `handoff-evidence-20261203.tar.xz` | Status, snapshot, sound, player, blur and startup compiler packets | `cleanup-20261203-handoff.json` |
| `handoff-evidence-20261202.tar.xz` | December 2 replay, blur, piercing, ANM loader and other packets | `cleanup-20261202-handoff.json` |

The December 12 cleanup archived 1,921 files (1,281 MiB) into two bundles
(133 MiB combined) and removed regenerable Python bytecode. It verified
sizes and SHA-256 hashes against every decompressed member before unlinking
the loose copies. Allocated `.analysis/` storage fell from about 2.42 GiB
to 1.31 GiB. The target and live build graph were checked byte for byte;
tools, projects, reference checkouts and source snapshots were left in place.

## Restore on demand

Run from the repository root. Use the manifest or `tar -tf` to locate a
member; extract only what the observer actually needs. Some packets use both
native inputs and an archived ordinary comparison report. Restore both before
running `control.py`. For example:

```sh
# Player state-clock observer: only its archived native relink artifacts.
tar --zstd -xf .analysis/handoff-native-20261212.tar.zst --wildcards '.analysis/player-dec12-writeback/late-narrow/x.*'

# One rejected upper-ECL case report.
tar --zstd -xf .analysis/handoff-reports-20261212.tar.zst .analysis/ecl-boss-focus/dec12-sol-writeback-types/angle-direct-result.json

# December 3 Bullet allocation observer: native images and ordinary comparison.
tar --zstd -xf .analysis/handoff-roi-native-20261203.tar.zst --wildcards '.analysis/bullet-ex-afinl/*'
tar --zstd -xf .analysis/handoff-roi-reports-20261203.tar.zst .analysis/bullet-ex-afinl/ordinary.json

# An earlier compiler packet.
tar -xJf .analysis/handoff-evidence-20261203.tar.xz --wildcards '.analysis/status-enter-cache/*'
```

For older packets that span archives, restore in chronological order. The
bundles recover the original files, not fresh Oracle results. Don't rewrite
historical receipts to refer to a different build. Python bytecode caches and
confirmed temporary outputs can be regenerated; check diagnostic dependencies
before removing anything else from `.analysis/`.
