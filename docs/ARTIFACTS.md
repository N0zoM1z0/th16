# Local artifacts and storage

Updated 2026-11-28. Keep the current reconstruction inputs and incremental
build. The user explicitly authorized permanent deletion of old large evidence
without retaining archives; the deleted set supersedes earlier retention and
recovery instructions in historical handoffs.

## Preserved working state

| Path | Purpose |
| --- | --- |
| `resources/th16.exe`, `../game_exe/` | Canonical private target and supplied game files |
| `.tools/`, `.venv/` | Game-owned Wine runtime, shared-tool selectors and Python dependencies |
| `ghidra-project/` | Imported and analyzed target database |
| `build/reference-candidate/` | Current PE/MAP/PDB, receipt and incremental object/dependency graph |
| `_reference/johnthreekay-th16/` | Pinned original reference checkout |
| `.analysis/line-run-ex-compiler/` | Active compiler traces, scripts, source snapshots and focused checks |
| Other `.analysis/*-compiler/` directories | Active and historical compiler evidence, source snapshots and focused reports |
| `.analysis/claude-tools/`, Factory registration/validation files | Diagnostic scripts and private service inputs |
| Historical source snapshots, small notes and receipts | Context for retained and reverted changes |

The current game Wine prefix remains at `.tools/wine/`. Removing old archived
pilot prefixes did not remove that runtime. Local audit reports and historical
pilot receipts do not establish current shared Factory acceptance.

## Permanent cleanup on 2026-11-26

Two cleanup passes were performed on 2026-11-26:

1. **First pass**: removed retired large native fixtures, expected/output files,
   historical audit reports, PDBs and trial binaries, plus their compressed
   copies and old pilot-prefix archives (reclaiming **2.44 GiB**; record in
   `.analysis/cleanup-deleted-20261126.json`).
2. **Second pass (handoff cleanup)**: removed 3 detached historical git
   worktrees (`.analysis/factory-replay-th16`,
   `.analysis/factory-replay-th16-follow-up`, `.analysis/worktrees/de0cb82`),
   76 obsolete `*-work` and old baseline directories, 13,740 loose `.analysis/`
   trial files, stray `print_enemy_offsets.obj`, and `scripts/__pycache__/`.
   This reclaimed another **~1.55 GiB**, bringing `.analysis/` down to
   **467 MiB**.

Sizes immediately after the 2026-11-26 cleanup: `.analysis/` ~467 MiB (dominated by the preserved
`*-compiler/` evidence directories, `claude-tools/`, and `archives/`),
`build/reference-candidate/` ~108 MiB, `.tools/` ~586 MiB, `.venv/` ~26 MiB,
`ghidra-project/` ~14 MiB, and `_reference/johnthreekay-th16/` ~17 MiB.

Deleted evidence is not recoverable through the archive helper. Older notes
may still cite its historical paths; those citations record the experiment,
not present file availability. Recovery records for removed payloads were
pruned from the ignored `cleanup-handoff-*.json` indexes. The temporary archive
set created earlier in this cleanup was also deleted, with no retained backup.

## Handoff cleanup on 2026-11-28

Later investigations grew `.analysis/` again. The handoff cleanup removed
258 files and reclaimed **388 MiB** of allocated storage. The ignored
`.analysis/cleanup-20261128.json` records the exact deleted paths and retained
build hashes. Deleted items were completed title/interpolation/Ending trial
EXEs, PDBs and objects, plus regenerated Python bytecode caches. No archive
was retained for this set.

All trial source snapshots, response files, MAPs, logs, disassembly, JSON/JSONL
reports and guarded observer images remain. Full native payloads were also
kept for `ecl-601-{current,head}`, `int3-operator-{baseline,memberwise}` and
`radial-call-curve-inputs`. The current incremental graph and receipt, canonical
target, dirty ECL source and private Factory inputs were hash-checked unchanged.
Tools, reference checkout and analyzer projects were not cleaned.

After cleanup `.analysis/` is about **1.01 GiB** and
`build/reference-candidate/` about **101 MiB**. Older sizes above describe their
dated checkpoints. A private comparison script that opens a removed trial
PE/PDB needs its native outputs regenerated from the retained source/recipe;
its saved result remains historical evidence. Do not mistake that for a missing
ordinary build dependency.

## Second handoff cleanup on 2026-11-28

Removed 266 paths (196 MiB), listed in `.analysis/cleanup-20261128b.txt`:
completed trial EXE/PDB/OBJ payloads under `.analysis/*-compiler/`, LTCG
probe outputs in `.analysis/claude-tools/p/`, superseded audit copies
(`claude-*.json`, `claude-tools/exp.json`, `cur-audit.json`,
`oracle-follow-up/full*.json`), loose `build/` diagnostics (`EnemyEcl-*`
objects, the preprocessed listing, `ecl-experiments/`, vectorcall and
offset probes) and bytecode caches. Kept: `step-back-compiler/c2.pdb`, the
`title-compiler/ecl-601-*` and `radial-*` native sets, `p/stub.obj`, all
trace JSONL, logs and source snapshots, `build/toolchain-smoke/` and the
incremental `build/reference-candidate/` graph. Afterwards `.analysis/` is
about 874 MiB and `build/reference-candidate/` about 102 MiB.

## Third cleanup on 2026-11-28

At the user's request all historical trial evidence was permanently deleted
(5,742 paths, 703 MiB; list in `.analysis/cleanup-20261128c.txt.gz`): the
top-level audit/variant JSON and `ecl-align-*.txt` reports, `archives/`,
`oracle-follow-up/`, `th16-follow-up-evidence/`, `factory-native-ghidra/`
call outputs, non-script files in `claude-tools/`, and everything in the
`*-compiler/` directories except `.py`/`.sh` scripts, `step-back-compiler/c2.pdb`
and `c2-publics.txt`, and the active-frontier `title-compiler` files
(`radial*`, `float2*`, `ecl-601*`). Kept: `reference-audit.json`,
`factory-registration.toml`, `factory-validation.toml`, `factory-runtime/`,
`ghidra/`, `claude-tools/p/stub.obj` and the small `th16-pilot-*` and
`th16-follow-up-state` receipts. `.analysis/` is now about 149 MiB.
Knowledge notes still cite deleted report paths; those citations record past
experiments, and their conclusions are in the notes themselves. Most kept
comparison scripts need their inputs regenerated before they run again.

## Remaining archives

None: `.analysis/archives/` was deleted in the third 2026-11-28 cleanup.

## Further cleanup

Regenerated Python bytecode caches and known temporary outputs can be removed.
Check references and build dependencies before deleting other files. Preserve
source snapshots and concise findings that explain the current reconstruction.
Do not delete the entire `.analysis/` tree, current build graph, toolchain,
canonical target or analyzer project as part of artifact cleanup.
