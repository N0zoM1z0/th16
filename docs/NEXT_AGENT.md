# TH16 next-agent handoff

Updated 2026-11-28 for handoff after source investigation and storage cleanup.
The last functional source checkpoint is `7e94db9`: paired 2D interpolation
improves to 747/757 bytes in each complete owner. Subsequent private controls
were rejected. This handoff changes documentation and source comments only.

## Resume safely

- Read [AGENTS.md](../AGENTS.md), [ROADMAP.md](ROADMAP.md) and the relevant
  knowledge note. Use `gpt-6.1-sol: ...` local commits; push only when asked.
- Preserve the preexisting opcode 601 experiment in `src/EnemyEcl.cpp`
  (seven additions, six deletions). Do not stage or revert it.
- Keep `build/reference-candidate/` and its incremental graph. Its retained
  receipt and reports predate this comment-only cleanup. Build incrementally
  on the next source iteration; do not cold-build to refresh documentation.
- No compiler/debugger experiment remains running. Native controls completed;
  their sources and results were recorded before cleanup.
- Factory acceptance remains `not-submitted`; the shared accepted snapshot is
  inventory-only and returns no Oracle results. Broad ledgers and the progress
  chart are historical, not current whole-tree totals.

## Last retained functional results

`.analysis/title-compiler/float2-curve-inputs-related-strict.json` compares 203
complete related owners: 180 local passes, 17 incomplete and six mismatches.
It preserves every preceding pass. The affected complete pair remains a
mismatch; no exact owner was added by that checkpoint.

| Owner | Address | Result |
| --- | --- | --- |
| Ordinary 2D step | `0x463d40` | 747/757 bytes, six bound fields |
| Radial 2D step | `0x425570` | 747/757 bytes, six bound fields |
| Enemy interpolator caller | `0x41bb50` | All 1,692 bytes and 48 fields pass |
| Float3 step | `0x406e10` | All 906 bytes and six fields pass |
| Integer step | `0x464590` | All 926 bytes and six fields pass |

Preserve memberwise Int3 addition in `ZunMath.h`, the 25-byte double-intermediate
`zun_fabsf`, both value-return 2D declarations, the Enemy caller's returned-pair
initialization, and the named curve-call inputs. The original paired bodies
have identical 757-byte extents apart from a rebased call to `0x4033f0`.

## Immediate choices from current evidence

**Paired 2D source context.** Read
[the 2D note](knowledge/float2-interpolator-compiler-context.md). All ten remaining
differences are at `+0x145..+0x153`, acceleration's X ADD. The guarded field-origin
trace confirms that key `0x131a0` is X of the actual eight-byte `_tmp`, source
ordinal 6. Velocity X has key `0x18008`, through SDK receiver ordinal `0x124`.
The target wants the copied initial field first. Other branches already agree.

Component-reference construction repairs this local addition but changes the
velocity update and Hermite code, leaving a 758-byte owner. Copy assignment is
neutral; shared snapshot/helper, memberwise and real curve-input controls also
fail. Do not repeat these without new definition evidence. OptTree and
OptLeftWeightTree can restore ordering after FactCanonSort, so follow the
whole phase chain. Compiler-modified counterfactuals grant no source credit.
Compare the complete Interp, Enemy and AnmVmRun scopes after retained changes;
widen when shared declarations, ABI or alignment summaries change.

**Ending allocation context.** Read
[the new Ending note](knowledge/ending-initialize-compiler-context.md).
`Ending::initialize` (`0x4191f0`, 593 bytes) and `StageInner::run_std`
(`0x40b3b0`, 3,184 bytes) each remain incomplete on an EH field in
`linked-frontier-baseline-strict.json`. Diagnostic handler-role rebasing still
leaves primary differences; it is not an EH graph review.

Ending has seven primary differences: frame `0x10` versus target `0x14`, and
six local displacements. A calibrated read-only StackPack trace shows that the
candidate merges the draw allocation, ANM result and protected script VM
allocation into one four-byte slot. The target reserves the draw allocation's
slot separately. Value initialization is neutral; a separate draw pointer and
factory helper fail. Follow actual allocation temporary lifetimes and provider
visibility. The cleanup action also reads a different saved-pointer slot;
review the complete auxiliary graph after a justified source repair. Stage
has much larger body differences and is not a quick linkage closure.

## Other roadmap frontiers

- [Bullet](knowledge/bullet-compiler-context.md): tick 1,568/1,592 bytes;
  collision 449/448. Preserve manager, wrap, move and clear-all source forms.
- [Pause](knowledge/pause-menu-compiler-context.md): snapshot 443/464;
  tick-open 4,675/4,676. Follow aliases, stack packing and the remaining copy SIB.
- [Title](knowledge/title-menu-compiler-context.md): preserve exact difficulty
  selection. Title screen remains 3,899/3,964; replay-save regrouping occurs
  before the SSA displacement fold. Practice selection needs its real caller.
- [GUI](knowledge/gui-compiler-context.md): notice 888/896 with unreviewed
  dispatch, score 195/224. Preserve 945-byte GameThread tick and 236-byte world
  creator; frame decisions depend on the weighted call graph.
- [ECL](knowledge/ecl-boss-eh.md): complete upper owner remains
  21,396/21,408, incomplete on extent and dispatch. Dirty opcode 601 changes
  allocation beyond its case. Preserve it and the four exact argument leaves.
- Continue remaining Line EX, projectile, player and subsystem owners from
  [the roadmap](ROADMAP.md), using complete owners and actual consumers.

## Evidence availability and checks

The 2026-11-28 cleanup reclaimed 388 MiB of redundant trial EXEs, PDBs, objects
and bytecode caches. Source snapshots, recipes, maps, logs, JSON/JSONL reports,
guarded observer images and current incremental outputs remain. Some old
private comparison scripts now require regeneration of their deleted native
outputs; a missing trial binary is not a broken ordinary build. See
[ARTIFACTS.md](ARTIFACTS.md) and `.analysis/cleanup-20261128.json`.

For the next source iteration, use `scripts/repo-python scripts/build.py`, then
`audit-reference.py --address ... --json .analysis/...json` for all affected
complete owners. No native build or replay was run for this handoff cleanup.
The last earlier tooling receipts retain 26 passing EH and six focused switch
controls; they were not rerun. The full switch test file has stale candidate
addresses in `config/match-units.toml`; refresh independently bound fixtures
when changing that tooling rather than cold-replaying the game.
