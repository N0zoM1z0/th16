# TH16 next-agent handoff

Updated 2026-12-05. Start with [AGENTS.md](../AGENTS.md) and the shared
Factory workflow. The failed Gui scaling experiment is restored. The current
`build/reference-candidate/` graph is ready for incremental work.

## Active function: finish the ECL integer getter first

The retained natural C++ source for `EclRunContext::get_int_arg_given_value`
(`0x473E40`) has a 172-byte owner, compared with the original 175 bytes.
The latest focused incremental report is
`.analysis/ecl-argument-input/ncolor-retained/audit.json`. It preserves
the exact caller and both neighboring getters. The getter is still
incomplete: its scale-eight LEA includes displacement four and occurs
before the range branch; the original emits the scale-only LEA and a
separate ADD after the stack-offset load.

Continue with this function until it is exact. The
[compiler trace](ECL_INT_ARG_C2_TRACE.md#late-register-allocation-refolds-the-independent-scale)
identifies two independent hurdles: BuildAddr follows the single-use
definition, and NColFoldTooCheap refolds the split-index counterexample
into separate memory bases. The latter has a 174-byte owner but extra
EDI save/restore and incorrect addressing; the real source trial is
saved under `.analysis/ecl-argument-input/split-index-live/`. It was
rejected and restored. Do not repeat equivalent integer spellings,
layout-only changes, or the tested processor tuning profiles.

After this closure, return to the large-owner lead below.

## Verified starting point

The handoff report is `.analysis/handoff-ready-20261203/strict.json`, with
`scope.txt` beside it: **173 exact, 3 mismatch, 22 incomplete** across 198
owners in the Gui, Bullet, Title and Pause scopes. The incremental rebuild
restored raw `.text` and PE relocations to the pre-Gui-trial image. Prior
verdicts in those scopes still hold. In particular:

| Complete local owner | Bytes | Linked fields | Finding and original focused report |
| --- | ---: | ---: | --- |
| `Bullet::run_ex`, `0x413860` | 5,436 | 143 | [Explicit ANIM advance](knowledge/bullet-compiler-context.md#keep-the-anim-advance-explicit); `.analysis/bullet-run-ex-focus/anim-final.json` |
| `TitleInf::do_player_data`, `0x452330` | 2,304 | 159 | [Contiguous scancode runs](knowledge/title-menu-compiler-context.md#use-a-run-for-contiguous-scancodes); `.analysis/title-roi/consecutive-map-final.json` |
| `PauseMenu::tick_open`, `0x43f980` | 4,676 | 306 | [Name-copy addressing](knowledge/pause-menu-compiler-context.md#close-the-two-name-copy-addresses-together); `.analysis/pause-roi/final.json` |
| `AnmVm::run`, `0x45f980` | 14,177 | 583 | [Shared writeback and advance](knowledge/interpreter-and-laser-complete-owner-trials.md#share-the-scalar-writeback-and-advance); `.analysis/anm-large-owner/run-exact.json` |

The last full local audit (`.analysis/current-scan.json`) is historical;
it predates these focused closures and does not cover the full original
inventory. So are the README chart, `.analysis/reference-audit.json` and
`config/reference-functions.csv`. The shared Factory accepted snapshot is
inventory-only; these are local strict results, not Factory acceptance.

## Best next large-owner lead

`GuiMsgVm::run` (`0x42a1d0`, 4,780 bytes) is the most developed open lead.
The bubble position sum matches. In the scaling sequence Y needs to stay
coordinate-first while X must use the shared factor as the register operand
and read X from `[esp+0x28]`. The retained source instead loads both
coordinates. That extra byte consumes reviewed switch padding, so the
strict result is **incomplete**, not a partial exact match.

Start at [the scale-input controls](knowledge/dialogue-position-array-exact.md#reuse-the-vms-position-transform).
In `.analysis/gui-run-focus/`, compare `retained-split-axis-coords.asm`
(folds both loads) to `position-helper-restored-coords.asm`. The constructor variant
`scale-split-ctor` did not retain the X fold and shifted the earlier position
schedule; its source and disassembly are saved there. Follow the two
`OptExpr2` assignments into `FactCanonSort`; don't weaken the switch proof
or repeat equivalent multiplication spellings. The 103-owner
`.analysis/gui-run-focus/scope.txt` and `trial.sh` are ready for incremental
trials.

Other leads: [title-screen copy and scheduling](knowledge/title-menu-compiler-context.md),
[replay header writes](knowledge/replay-save-inputs.md#separate-pointer-reads-from-the-size-read),
[line laser inputs](knowledge/line-tick-inputs.md) and
[the ECL boss interpreter](knowledge/ecl-boss-eh.md). The latest ECL boss
candidate has the target's 21,408-byte extent, but its switch case mapping
still differs after SIZE gained natural linkage. The [roadmap](ROADMAP.md)
and [knowledge index](knowledge/README.md) cover the other subsystems. Dated
handoffs preserve historical trials and counts.

## Preserve during takeover

- Inspect and preserve existing worktree changes before editing. Resolve
  outstanding source experiments against the focused baseline instead of
  skipping dirty files. Preserve useful rejected source snapshots and the
  archived AnmVm inline experiment.
- Keep private inputs, the current incremental graph and the verified
  evidence bundles listed in [ARTIFACTS.md](ARTIFACTS.md). Restore archived
  native files before rerunning their observer scripts.
- Build and audit serially. Use `nice -n 10` and cap CPU affinity as needed.
  Compare complete affected owners, including linked fields, switch/EH
  ownership and known consumers. Do not add padding, dummy locals or volatile
  reads to steer codegen. Prose edits need only diff review.
- Keep coherent local commits with `gpt-web:`; push only on request.
