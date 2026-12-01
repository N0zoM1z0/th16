# TH16 next-agent handoff

Updated 2026-12-01 during resumed reconstruction. `ZunAngle::operator-`
now passes its complete 142-byte local strict comparison after extracting
the shortest-difference scalar inputs into an inline helper. All seven angle
owners and the 813-byte interpolation caller pass; `PosVel::step` remains
696/700 bytes. See [the angle input note](knowledge/angle-difference-inputs.md)
and `.analysis/gpt61-angle/final.json` for the focused 52-owner comparison.
The subsequent motion and snapshot controls are restored. Their retained
findings are in the [motion context](knowledge/bullet-compiler-context.md#common-motion-arithmetic-controls)
and [snapshot input note](knowledge/anm-snapshot-read-inputs.md); final related
replay is `.analysis/gpt61-motion/restored.json`.
The pre-existing uncommitted trials in `AnmDraw.cpp`, `Laser.cpp` and
`Stage.cpp` are preserved, with initial copies in `.analysis/gpt61-draw/`.
No build or observer remains active at this checkpoint. The retained build
includes those trials and the angle closure; older restoration records below
describe the preceding cleanup checkpoint.
The old `stash@{0}` ("Always inline AnmVm::show_tree_inline") is unrelated
and remains untouched.

Read [AGENTS.md](../AGENTS.md), [ARTIFACTS.md](ARTIFACTS.md), then the relevant
knowledge note before editing. Use the requested `gpt-6.1-sol:` commit prefix
and push within the user's authorized scope. Detailed frontier notes and
historical scans are preserved in [HANDOFF_20261201.md](HANDOFF_20261201.md);
[ROADMAP.md](ROADMAP.md) describes the broader remaining work.

## Retained build and evidence

- `build/reference-candidate/` retains the incremental object/dependency graph,
  PE, MAP, PDB and build receipt. The final restoration used one incremental
  build and a focused comparison; no cold replay or broad ledger refresh ran.
- `.analysis/anm-radius-flow/handoff-restored.json` compares 164 complete
  related owners, preserving the same 138 local passes. The corresponding
  `handoff-restored-control.json` verifies all 164 bodies, bound destinations,
  PDB ownership/extents and relocation footprints against the stable source.
- `.analysis/reference-audit.json`, `config/reference-functions.csv` and the
  progress chart are older broad snapshots, not current project totals.
  Factory acceptance is still `not-submitted`; the shared accepted snapshot
  is inventory-only and returns no Oracle results.

## Current ANM frontier

`AnmVm::run` (`0x45f980`) owns all 14,177 target bytes and passes its reviewed
switch mapping and 583 field bindings. The local strict result remains
mismatch: 14,142 bytes match and 35 differ. Preserve both retained changes:

- Common ADD/MUL integer writeback recovers ADD's instruction sequence and
  both handlers' EAX destination / ECX result roles.
- `AnmPolarSample` materializes the two real RNG inputs, restoring the missing
  register-to-register radial multiplication and complete owner extent.

Remaining sites are the GameThread freeze branch, MUL's constant reload
schedule, random-radius bound homes/SSE roles, SCROLL_MODE's V-address merge,
and FSET_RAND's back edge (0x220 instead of target 0x21a).

The matched current-source observations identify the radial allocation conflict:

| Value | Points | Priority | Selected register |
| --- | --- | ---: | --- |
| Range | 1766–1770 | 5646 | XMM0 |
| Radius | 1769–1775 | 5644 | XMM1 |

Range takes XMM0 first and blocks radius's overlapping requirement. Both have
all eight SSE candidates and no explicit preference. Follow coalescing of
the sampled input and scaled result. Ordinary bounds recover the target's
homes but fold the sample into memory MULSS and lose four bytes; the tested
helper/container changes do not solve this. An accumulating-radius form grows
to 14,181 bytes. Splitting the integer load from multiplication is neutral.
All trials are restored.

`allocation/` and `sse-regions/` under `.analysis/anm-radius-flow/` retain the
complete raw walks, baseline/debug native pairs and normal-exit controls.
Use [the interpreter note](knowledge/interpreter-and-laser-complete-owner-trials.md#current-radial-sse-allocation)
before another observer run. Earlier integer-allocation scores describe the
pre-writeback source: the pointer at 737–751 belongs to ISET_DIV (118), not
IMUL (106), whose old pointer is at 1078–1091.

## Source closures to preserve

These are local strict results from their recorded affected scopes; they do
not constitute Factory acceptance or a fresh whole-tree replay.

| Owner | Complete local result | Source/evidence note |
| --- | --- | --- |
| Aya bomb start | 578 bytes, 23 fields | [Primary ANM receiver](knowledge/aya-bomb-start-inputs.md) |
| ANM script start | 365 bytes, 3 fields | [First-frame helper](knowledge/anm-script-start-inputs.md) |
| Player circle collision | 258 bytes, 6 fields | [Real XY inputs](knowledge/player-context-trials.md) |
| Big-power pickup | 373 bytes, 24 fields | [Level-size addition](knowledge/item-power-inputs.md) |
| Laser curve angle acceleration | 323 bytes, 10 fields | [Actual state member](knowledge/laser-curve-angle-accel.md) |
| Infinite / straight laser cancellation | 633 / 657 bytes, 14 / 21 fields | [Vector and receiver lifetimes](knowledge/laser-cancel-layout.md) |
| Replay destructor, including EH graph | 416 bytes, 38 fields | [Guarded member inputs](knowledge/status-and-replay-lock-inputs.md) |
| Decrypt / encrypt | 264 / 262 bytes, 3 fields each | [Block cursor and remainder](knowledge/crypt-cursor-context.md) |
| File read | 444 bytes, 35 fields | [Shared success return](knowledge/file-read-cursor-context.md) |
| Shake callback | 476 bytes, 28 fields | [Timer result/writeback](knowledge/timing-literal-identities.md) |
| Integer interpolator | 926 bytes, 6 fields | [Shared vector result](knowledge/integer-interpolator-compiler-context.md) |

## Other open frontiers

- ECL boss: committed branch-local opcode-601 vectors (`ef65dfc`); complete
  owner 21,424/21,408 bytes, with reviewed EH3 and switch gates passing.
  The old target-sized offset-Y trial failed EH and is superseded. See
  [ECL context](knowledge/ecl-boss-eh.md).
- Paired 2D interpolators: 747/757 bytes each; acceleration X operand order
  remains open. Preserve the shared pair and caller scope; see
  [paired interpolation](knowledge/float2-interpolator-compiler-context.md).
- Bullet tick/collision and world-position inputs: follow
  [Bullet context](knowledge/bullet-compiler-context.md) and
  [position inputs](knowledge/world-position-inputs.md).
- Laser allocation, extended line motion and rectangles: follow
  [allocator stack packing](knowledge/laser-allocate-new-laser-compiler-context.md),
  [line context](knowledge/line-run-ex-compiler-trace.md) and
  [rectangle inputs](knowledge/rectangle-corner-context.md).
- Menu/Ending frames: follow [Pause](knowledge/pause-menu-compiler-context.md),
  [Title](knowledge/title-menu-compiler-context.md) and
  [Ending](knowledge/ending-initialize-compiler-context.md).
- Runtime/audio, text, drops and callback copies retain measured open questions;
  the detailed handoff links their native controls and failed source variants.

## Checks and storage

Use `scripts/repo-python scripts/build.py` without `--clean`, then
`audit-reference.py --address ... --json .analysis/<name>.json` over the
complete affected owners. The private `anm-radius-flow/audit-candidate.py`
already carries the 164-owner ANM scope. Compiler traces and case scores are
locating evidence; retain the extent, relocation, EH and switch requirements.
Prose edits need diff review, not another compiler or receipt refresh.

The cleanup reclaimed about 1.37 GiB. Source snapshots, reports and raw traces
remain, but many historical EXE/PDB/OBJ files are gone. The current build,
current ANM control pairs, tools, Wine prefix, target, original reference,
Ghidra project and Web work are retained. See the deletion manifest and
recovery rules in [ARTIFACTS.md](ARTIFACTS.md). The retained current control runs
with `scripts/repo-python .analysis/anm-radius-flow/control-handoff-restored.py`.
