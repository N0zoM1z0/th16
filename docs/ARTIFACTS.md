# Local artifacts and storage

Updated 2026-12-03. Keep the incremental build and private inputs in place.
Bulk compiler diagnostics can be retrieved from the verified archives below.
Do not commit any of these private inputs or outputs.

## Keep in place

| Path | Purpose |
| --- | --- |
| `resources/th16.exe`, `../game_exe/` | Canonical private target and supplied game files |
| `build/reference-candidate/` | Current PE/MAP/PDB, receipt, objects and incremental dependencies |
| `.tools/`, `.venv/`, `ghidra-project/` | Game-owned Wine prefix, tool selections, Python and analyzer projects |
| `_reference/johnthreekay-th16/` | Unmodified pinned reference checkout |
| `.analysis/handoff-ready-20261203/` | Current 198-owner strict report, scope, build log and resource measurements |
| `.analysis/current-scan.json` | Historical full local strict audit; later closures are recorded in the handoff |
| `.analysis/reference-audit.json`, `.analysis/handoff-current-20261203/` | Earlier reference and handoff comparison inputs still used by diagnostic controls |
| `.analysis/step-back-compiler/`, `.analysis/claude-tools/` | Pinned C2 PDB, compiler symbol index and scripts; `p/stub.obj` is a diagnostic input |
| `.analysis/factory-*`, `.analysis/ghidra/` | Local Factory registration, analyzer state and cached context |
| `.analysis/th16-pilot-*`, `.analysis/th16-follow-up-state/` | Isolated historical pilot receipts |

Focused closure reports named in [NEXT_AGENT.md](NEXT_AGENT.md) remain
uncompressed, as do the restored Gui and Bullet reports, source snapshots,
scopes, scripts, response files and disassembly. For older controls some
native images, PDBs, traces and large JSON reports are archived at their
original relative paths.

## Evidence archives

All entries below are relative to `.analysis/`. Each manifest lists the
members, byte counts and checksums verified before unlinking the originals.

| Archive | Contents | Manifest |
| --- | --- | --- |
| `handoff-roi-native-20261203.tar.zst` | Recent Pause, Title, Bullet, Gui and related compiler packets: trial images, symbols, maps and large traces | `cleanup-roi-native-20261203.json` |
| `handoff-roi-reports-20261203.tar.zst` | Superseded reports from those trials, including native link controls' ordinary comparison inputs | `cleanup-roi-reports-20261203.json` |
| `handoff-evidence-20261203-later.tar.zst` | Earlier December 3 native artifacts and traces, including later line-laser controls | `cleanup-20261203-later.json` |
| `handoff-reports-20261203-later.tar.zst` | Superseded earlier December 3 trial reports | `cleanup-20261203-later-reports.json` |
| `handoff-evidence-20261203.tar.xz` | Status, snapshot, sound, player, blur and startup compiler packets | `cleanup-20261203-handoff.json` |
| `handoff-evidence-20261202.tar.xz` | December 2 replay, blur, piercing, ANM loader and other packets | `cleanup-20261202-handoff.json` |

The latest cleanup archived 650 files totaling about 1,091 MiB into two
bundles totaling about 22.4 MiB. It verified every member and preserved the
live build graph, target and current reports. Allocated `.analysis/` storage
fell from about 1,573 MiB to 505 MiB. No target, tool, project, reference or
user source was removed.

## Restore on demand

Run from the repository root. Use the manifest or `tar -tf` to locate a
member; extract only what the observer actually needs. Some packets use both
native inputs and an archived ordinary comparison report. Restore both before
running `control.py`. For example:

```sh
# Latest Bullet allocation observer: native images and ordinary comparison.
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
