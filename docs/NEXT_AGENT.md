# TH16 next-agent handoff

Updated 2026-11-28 after recovering the paired 2D interpolators' Hermite
code through real curve-call inputs and returned-pair construction. Both
complete 757-byte owners now match 747 bytes. Only the constant-acceleration
X addition remains; this batch adds no exact owner.

## Current state

- Read [AGENTS.md](../AGENTS.md) and [ROADMAP.md](ROADMAP.md). Keep checkpoints
  local with `gpt-6.1-sol: ...` messages; push only when asked.
- Preserve the preexisting opcode 601 experiment in `src/EnemyEcl.cpp`
  (seven additions, six deletions). Do not stage or revert that hunk.
- Keep `build/reference-candidate/` and its incremental object/dependency graph.
  The current image has 1,166 annotated functions.
- Latest focused report:
  `.analysis/title-compiler/float2-curve-inputs-related-strict.json` compares 203
  complete owners: 180 local passes, 17 incomplete and six mismatches. No
  preceding pass is lost. Only the two paired entries change, from 603 to
  747 matching bytes; all ten differences are at `+0x145..+0x153`.
- The broad `.analysis/reference-audit.json` and `resources/progress.svg` are
  historical and were not refreshed for these focused iterations.
- Factory acceptance remains `not-submitted`. The shared accepted snapshot
  is inventory-only and returns no Oracle results.

## Immediate interpolation frontier

Read [the paired 2D context](knowledge/float2-interpolator-compiler-context.md).
Original entries `0x425570` and `0x463d40` have identical 757-byte bodies apart
from the displacement of their call to `0x4033f0`. Original-only traversal
reaches all 207 instructions in each owner. Both maintained methods now return
`D3DXVECTOR2` values; Enemy interpolation initializes each radial-result local
from the returned pair before writing distance and speed.

Both methods name floating duration, fractional frame and mode for their
ordinary curve call, then construct the final return from current X/Y. The
Hermite formula is unchanged. This repairs the two tangent operand roles in
another branch; all remaining differences belong to acceleration's X ADD.
The complete enemy caller retains 1,692 bytes and 48 fields.

The guarded `radial-near-canonical` observer reproduces 67 complete ordinary
owners and finishes six phase walks with 473 key observations. The remaining
ADD sorts velocity X (`0x18008`, SDK `_v` ordinal `0x124`) before the copied
initial-X field (`0x131a0`). The target wants the copied field first. Preserve
`radial-near-acceleration-x.json` and follow both the temporary field and the
receiver definition, including other branches.

`radial-key-watch` shows why the earlier key-only counterfactual was byte-neutral:
OptTree and OptLeftWeightTree restore operand order after FactCanonSort;
OptBuildTree/OptRebuildTuples also rewrite the list. The combined X/Y-return
and two-Lower-input counterfactual reproduces the entire original 757-byte
body, but uses a modified compiler process and grants no source exactness.

Shared helpers, basis values, input/storage references and SDK arithmetic
controls remain rejected in the knowledge note. Reversing the acceleration
sum or using an SDK output temporary falls to 743 matching bytes. Constructing
the velocity snapshot from components deletes required integer copies and
changes its frame. Do not repeat those controls without a new definition
finding. Evidence uses `radial-*` and `float2-*` under
`.analysis/title-compiler/`. Compare complete Interp, Enemy and AnmVmRun scopes
for kernel changes; widen when declarations, ABI or alignment summaries change.

Preserve [memberwise Int3 addition](knowledge/integer-interpolator-compiler-context.md):
`InterpInt3::step` (`0x464590`) passes all 926 bytes and six linked fields.
The shared result construction fixed its LEA SIB with the interpolation formula
unchanged. The 25-byte `zun_fabsf` double-intermediate implementation also passes.

## Other active frontiers

- **Bullet motion and collision**: tick remains 1,568/1,592 bytes, collision
  449/448. Follow input definitions, vector/box lifetimes and call summaries
  in [the Bullet context](knowledge/bullet-compiler-context.md). Preserve the
  completed manager, wrap, move and clear-all source forms. `BulletExState`
  stores its vector at `+0x28` and saved speed at `+0x14`.
- **Pause frames and copies**: snapshot remains 443/464, tick-open
  4,675/4,676. The snapshot handle retains later aliases; tick-open's remaining
  replay-copy SIB is `0x0e` versus `0x31`. Read
  [the pause context](knowledge/pause-menu-compiler-context.md). Preserve the
  surface-copy exits and const name reader. The narrower observer
  `.analysis/pause-compiler/trace-copy-address-routines.py` is prepared but
  unexecuted.
- **Title and stage transition**: preserve difficulty selection's shared
  cancellation exit. Title screen remains 3,899/3,964; replay-save regrouping
  is in OptBuildTree/FactCanonSort/OptFinalPeeps before the later SSA offset
  fold. Practice selection and its tick caller need real call/local context.
  GameThread's BGM store still differs by one SIB byte. Read
  [the title context](knowledge/title-menu-compiler-context.md).
  `.analysis/pause-compiler/trace-stage-address-returns.py` is prepared but
  unexecuted; the old FinishBreakpoint pilot observes enclosing returns.
- **GUI**: notice remains 888/896; its unchecked seven-entry dispatch has no
  comparison profile. Score remains 195/224. Global tracing selects the final
  score/notice/tick flags in CgNewDoubleAlignDecision. Removing the old notice
  placeholder loses three caller passes; hiding lookup or GameThread
  definitions does not repair the group. Read
  [the GUI context](knowledge/gui-compiler-context.md). Keep the restored
  sources, 945-byte GameThread tick and 236-byte world creator.
- **Upper ECL**: the ordinary owner remains 21,396/21,408 bytes, incomplete
  on extent and dispatch mapping. Its cleanup profile pins Fog/cookie/state
  at EBP-`0x418/0x45c/4`. Dirty opcode 601 changes allocation beyond that case;
  its isolated scalar control restores 21,408 bytes and Fog at `-0x40c`.
  These observations belong to their complete object graphs: native
  GameThread visibility also changes ECL's extent. Read
  [the ECL note](knowledge/ecl-boss-eh.md), preserve the four exact argument
  leaves and remeasure a selected case before editing it.
- **Further owners**: follow the roadmap for remaining projectile, collision
  and larger menu candidates, including
  [Line EX](knowledge/line-run-ex-compiler-trace.md), practice-stage selection,
  player data, score-name entry, player-shot laser and bomb cancellation.
  Detailed older controls remain in their knowledge notes and Git history.

## Working and evidence

```sh
scripts/repo-python scripts/build.py
scripts/repo-python scripts/audit-reference.py --address 0x425570 --json .analysis/radial-check.json
```

Use incremental builds and affected complete scopes; the single-owner command
above is for inspection. Do not add unused locals, dead arithmetic or arbitrary
alignment flags. Retain current ignored compiler evidence and read
[ARTIFACTS.md](ARTIFACTS.md) before cleaning outputs.

Known tooling limitation: the full switch test file consumes historical
candidate addresses from `config/match-units.toml`; many mutations fail before
their intended checks. A private address-rebinding control also encounters
trailing-data/decoder overlap. Its source is
`.analysis/title-compiler/test-switch-live-address-control.py`. Refresh fixtures
from independently bound current units when working on that tooling, rather
than cold-replaying the game to hide stale addresses. Earlier receipts retain
26 passing EH controls and six focused switch controls; those suites were not
rerun for this source-only batch.
