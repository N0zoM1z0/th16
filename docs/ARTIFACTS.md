# Local artifacts and storage

Updated 2026-12-02. Keep the current reconstruction inputs and incremental
build. The latest user-authorized cleanup removes superseded native outputs and
temporary audit files; the dated records below describe earlier states, not
current file availability.

## Preserved working state

| Path | Purpose |
| --- | --- |
| `resources/th16.exe`, `../game_exe/` | Canonical private target and supplied game files |
| `.tools/`, `.venv/` | Game-owned Wine runtime, shared-tool selectors and Python dependencies |
| `ghidra-project/` | Imported and analyzed target database |
| `build/reference-candidate/` | Current PE/MAP/PDB, receipt and incremental object/dependency graph |
| `build/toolchain-smoke/` | Toolchain smoke test output |
| `_reference/johnthreekay-th16/` | Pinned original reference checkout |
| `.analysis/current-scan.json` | Full 1,215-function baseline audit; later focused comparisons are listed in `NEXT_AGENT.md` |
| `.analysis/reference-audit.json` | Historical broad import audit baseline |
| `.analysis/step-back-compiler/c2.pdb`, `c2-publics.txt` | Pinned historical MSVC `c2.dll` PDB and symbol list |
| `.analysis/claude-tools/` | Diagnostic scripts and `p/stub.obj` |
| `.analysis/factory-registration.toml`, `factory-validation.toml`, `factory-runtime/`, `factory-native-ghidra/`, `ghidra/` | Private Factory service inputs and runtime/Ghidra caches |
| `.analysis/th16-pilot-*`, `th16-follow-up-state/`, `cleanup-*` | Small historical receipts and cleanup manifests |

The current game Wine prefix remains at `.tools/wine/`. Removing old archived
pilot prefixes did not remove that runtime. Local audit reports and historical
pilot receipts do not establish current shared Factory acceptance.

## Second handoff cleanup on 2026-12-02

Removed **102 temporary and stray workspace files**, reclaiming **38.44 MiB**
(plus 64 temporary probe outputs / 1.40 MiB in the external agent scratch
directory): loose session audit JSONs under `.analysis/` (`tmp_*.json`,
`batch*.json`, `sky_step*.json`, `gui_msg_run*.json`, `gui_tu.json`,
`check_bm.json`, `anmload.json`), stray root `vc140.pdb`, and
`scripts/__pycache__/`.

Retained intact: `.analysis/` (~56 MiB, containing only the preserved working
state listed above, with `.analysis/current-scan.json` refreshed at `98e4642`),
`build/reference-candidate/` (~103 MiB incremental build graph),
`build/toolchain-smoke/`, `resources/th16.exe`, `ghidra-project/`, `.tools/`,
`.venv/` and `_reference/johnthreekay-th16/`.

## First handoff cleanup on 2026-12-02

Removed **32 temporary and stray workspace files**, reclaiming **6.50 MiB**
(plus 403 temporary probe outputs / 17.00 MiB in the external agent scratch
directory): `.analysis/check-tmp.json`, `.analysis/focused.json`,
`.analysis/cleanup-20261201-plan.json`, stray root `vc140.pdb`,
`scripts/__pycache__/`, and 3 stray probe files in `.analysis/claude-tools/p/`
(`up2.map`, `za.cpp.tmp`, `za.cpp.bak`).

Retained intact: `.analysis/` (~56 MiB, containing only the preserved working
state listed above, with `.analysis/current-scan.json` refreshed at `fcfb504`),
`build/reference-candidate/` (~103 MiB incremental build graph),
`build/toolchain-smoke/`, `resources/th16.exe`, `ghidra-project/`, `.tools/`,
`.venv/` and `_reference/johnthreekay-th16/`.

## Second handoff cleanup on 2026-12-01

Removed **5,169 superseded trial files** and Python bytecode caches, reclaiming
**1,504.0 MiB** (about **1.47 GiB**). `.analysis/` falls from **1,556.8 MiB**
to **53.3 MiB** (~56 MiB on disk). The deletion manifest is
`.analysis/cleanup-20261201b.txt.gz`; no archive was made.

Deleted items are completed/superseded historical investigation directories
under `.analysis/` (whose findings are already recorded in git commits and
`docs/knowledge/`), loose temporary audit JSONs and logs (`batch*.json`,
`test-*.json`, `trial-*.json`, `web-*.{json,log,txt,py}`, `now-scan.json`,
per-function exact JSONs superseded by `current-scan.json`), old `.exe`/`.map`
files under `.analysis/step-back-compiler/`, and `scripts/__pycache__/`.

Retained intact: `build/reference-candidate/` (~103 MiB incremental build
graph), `build/toolchain-smoke/` (~1.4 MiB), `resources/th16.exe`,
`ghidra-project/` (~112 MiB), `.tools/` (~587 MiB), `.venv/` (~26 MiB),
`_reference/johnthreekay-th16/` (~17 MiB), `.analysis/current-scan.json`,
`.analysis/reference-audit.json`, `.analysis/step-back-compiler/c2.pdb` and
`c2-publics.txt`, `.analysis/claude-tools/`, Factory inputs/runtime caches,
small pilot receipts and cleanup manifests.

Older notes in `docs/knowledge/` and `docs/HANDOFF_*.md` may cite paths removed
in this pass; those citations record the historical experiment, not current
file availability.

## First handoff cleanup on 2026-12-01

Removed **515 files**, reclaiming **1,402.6 MiB** (about **1.37 GiB**).
`.analysis/` falls from 2,853.6 to 1,451.0 MiB of allocated storage. The
deletion manifest is `.analysis/cleanup-20261201.json`; no archive was made.
The retained incremental `build/` is about 104 MiB.

The deleted set is 480 superseded native trial files, four unexecuted ANM
scratch plans and 31 regenerated Python bytecode files. Executed trial source
snapshots, MAPs, JSON/JSONL, disassembly and logs remain. Selected final,
retained, exact and observer images remain, including the current ANM pairs
listed above. Web investigation directories, Factory/Ghidra runtime caches,
the pinned C2 PDB, `claude-tools/p/stub.obj`, tools, prefixes, reference checkout,
target and analyzer project were excluded from deletion. The old Git stash
was left untouched.

The source is restored to the retained `c29ca83` form. One incremental rebuild
and the 164-owner `handoff-restored.json` comparison restore the matching build
inputs; the all-owner control preserves the preceding 138 local passes and
all complete native bodies/bound destinations. Cleanup then verifies 625
retained file hashes, including the entire build tree, target, Factory inputs,
current ANM native pairs and raw observations, unchanged.

For the current ANM evidence, run
`scripts/repo-python .analysis/anm-radius-flow/control-handoff-restored.py`.
It uses retained inputs and checks all 164 owners. Older private controls may
refer to deleted EXE/PDB/OBJ files: regenerate those native inputs from the
recorded source and recipe before rerunning them. Saved reports retain their
original identities; do not rewrite their hashes to reuse a different build.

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
