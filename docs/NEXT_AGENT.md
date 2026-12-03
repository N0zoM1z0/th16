# TH16 next-agent handoff

Updated 2026-12-03. Start with [AGENTS.md](../AGENTS.md) and the shared
Factory workflow named there. Prioritize large owners, one function at a time.
The latest trial sources are restored and the incremental build is ready.

## Current baseline

The latest full **local strict linked-owner audit** reports **1,100 / 1,215
exact**, **29 mismatch** and **86 incomplete** in
`.analysis/current-scan.json`. It precedes the sound count accessor and ASCII
closure below. The subsequent sound comparisons narrow
`SoundManager::update_sound_thread` to three differing bytes.
The latest nineteen-owner ASCII comparison closes `AsciiInf::tick` at all
120 raw bytes, preserving the other eighteen owner results. Its report is
`.analysis/ascii-tick-final.json`; the restored sound report is
`.analysis/sound-iv-restored.json`. No new full audit, clean build or cold replay
was performed. The older full report includes eight non-exact owners in the
protected dirty files, four each in EclRunContext.cpp and Enemy.cpp.

The current cursor proof corrects `collision_line_rect` from 704/947 to
707/947 matching bytes without changing native code. Its 35-owner report is
`.analysis/collision-cursor-final.json`; no new owner passes. The comparison
now derives the edge-array end instead of binding an adjacent sound IID.

These are candidate-owner results, not whole-image completion or Factory
acceptance. The shared Factory accepted snapshot is inventory-only, with no
Oracle results; acceptance remains `not-submitted`. `config/functions.csv`
is the target inventory. `config/reference-functions.csv`,
`.analysis/reference-audit.json` and the README chart are older snapshots.

The retained source includes alpha-blur destination indexing (`108c8bf`),
the ASCII source-index correction and the partial sound count-accessor
improvement below. `3d5c55b` records the earlier compiler investigation.
All failed source controls were restored. The previous 1,097-pass full report
is retained as `.analysis/full-scan-98e4642.json.gz`.

The final restored 210-owner comparison is
`.analysis/handoff-restored-20261203.json`: 198 exact, 3 incomplete and
9 mismatch. Every owner result, extent, matched-byte count and reported first
difference agrees with the pre-trial baseline. This affected scope is not a
new full audit. The restored build also reproduces the baseline raw text and
source input identity. WinMain and sound-name trials added no exact closure.

## Worktree and preserved inputs

- **Do not edit, revert or stage** the pre-existing changes in `src/Ecl.h`,
  `src/EclRunContext.cpp` and `src/Enemy.cpp`.
- Leave `stash@{0}` ("Always inline AnmVm::show_tree_inline") untouched.
- Retain `build/reference-candidate/`, including its PE/MAP/PDB, receipt,
  objects and dependency graph. It is ready for incremental work.
- Keep `resources/th16.exe`, the supplied game files, `.tools/`, `.venv/`,
  `ghidra-project/`, the pinned reference checkout and Factory registration.
- Bulk reports and compiler-observer payloads are archived losslessly. Read
  [ARTIFACTS.md](ARTIFACTS.md) before rerunning their scripts or cleaning more.
- Commit coherent checkpoints with the user's prefix `gpt-6.2-sol:`. Push only
  when the user asks. Write maintained source and notes in English.

## Recent complete local closures

| Owner | Complete bytes | Linked fields | Retained evidence |
| --- | ---: | ---: | --- |
| `AnmVm::run`, `0x45f980` | 14,177 | 583 | `.analysis/anm-large-owner/run-exact.json`; [scalar writeback and reentry](knowledge/interpreter-and-laser-complete-owner-trials.md#share-the-scalar-writeback-and-advance) |
| `AsciiInf::tick`, `0x408fb0` | 120 | 0 | `.analysis/ascii-tick-final.json`; [indexed source traversal](knowledge/ascii-position-compiler.md#matching-the-source-traversal) |
| `lzss_decompress`, `0x457f00` | 469 | 4 | `.analysis/lzss-final.json`; [bit-result inputs](knowledge/lzss-bit-result-inputs.md) |
| `SoundBufferEntry::load`, `0x45e990` | 702 | 37 | `.analysis/sound-com-final.json`; [COM loader inputs](knowledge/sound-buffer-load-inputs.md) |
| `AnmManager::convert_texture`, `0x46c0d0` | 2,014 | 9 | `.analysis/texels-final.json`; [texture inputs](knowledge/texture-channel-inputs.md) |

## Active source questions

Candidate and target columns below are **complete extents**. Matching-byte
counts are stated separately. The knowledge notes record failed controls;
read them before repeating a source form. These are leads, not a required order.

| Owner | Candidate B | Target B | Current question and evidence |
| --- | ---: | ---: | --- |
| `Bullet::run_ex`, `0x413860` | 5,436 | 5,436 | 5,405 bytes match. ANIM scheduling and the SIZE exit remain. The enemy member call also retains the third argument at the GameThread spawn sites: `begin_stage` is 650 bytes and `finish_stage_transition` is 625. Include both callers when changing the Bullet frame. [Enemy parameter home](knowledge/bullet-compiler-context.md#recover-the-enemy-parameter-home) |
| `GuiMsgVm::run`, `0x42a1d0` | 4,780 | 4,780 | The VM position helper matches the entire bubble sum. `FactCanonSort` flips both multiplies after the division is shared; only X needs factor-first inputs. The extra scale byte consumes switch padding. [Coordinate operands](knowledge/dialogue-position-array-exact.md#reuse-the-vms-position-transform) |
| `PauseMenu::tick_open`, `0x43f980` | 4,676 | 4,676 | 4,675 bytes match. `LoptBuildAddressModes` reinstates the score copy's `ADD source, delta`; `BuildAddr` preserves that order as base/index at IR location 420. The replay branch at 410 already matches. [Paired copy trace](knowledge/pause-menu-compiler-context.md#distinguish-the-score-copy-from-the-replay-copy) |
| `ReplayManager::save`, `0x448400` | 2,052 | 2,061 | Snapshot/chunk rereads recovered; header reloads alter compressed-length versus CloseHandle allocation. Shared `file_close()` preserves native code. [Replay inputs](knowledge/replay-save-inputs.md) |
| `TextHelper::blur_alpha`, `0x458af0` | 389 | 388 | The third LoptInsertIVUpdates directly initializes the destination cursor after the trip guard; cleanup does not move it. Follow its insertion block. [Text pixels](knowledge/text-alpha-inputs.md#destination-insertion-inside-strength-reduction) |
| `Player::tick_bullets`, `0x4456d0` | 861 | 861 | 856 bytes match. Five VM reload paths come from the age bypass and final Y comparisons of the four corners. They determine the stack order before native merging. [Bullet edge inputs](knowledge/player-bullet-age-compiler.md#sources-of-the-edge-reloads) |
| `TextHelper::bleed_color`, `0x458730` | 933 | 954 | Byte channel writes recovered; channel/cursor allocation and frame remain open. [Text pixels](knowledge/text-alpha-inputs.md) |
| Piercing damage, `0x4474a0` | 39 | 39 | 34 bytes match. Single-use copy propagation creates the input overlap before allocation. [Callback inputs](knowledge/table-entry-scopes.md#compiler-input-lifetimes) |
| `LaserLineInf::on_tick`, `0x432f40` | 1,473 | 1,473 | 1,435 bytes match. The bounds constants and operand directions agree. The two bounds X lifetimes still exchange XMM3/XMM4; motion scheduling and the acceleration-call register remain. [Line tick](knowledge/line-tick-inputs.md#keep-the-tips-right-edge-in-its-x-component) |
| `AnmLoaded::load`, `0x46cdd0` | 461 | 430 | Script total beats entry count in allocation; the first null guard disappears before Lower. [Loader inputs](knowledge/anm-loader-compiler-inputs.md) |
| `AnmManager::draw_text`, `0x46d990` | 281 | 281 | 255 bytes match. Initial font index receives EAX while height receives EDI. [Formatting inputs](knowledge/anm-text-format-inputs.md) |
| `AnmManager::draw_vertex_fan`, `0x468350` | 313 | 313 | 309 bytes match. Device/vtable get consecutive ordinals and equal single-block priorities before any relevant lifetime merge. Reading the device before the cache write recovers EDI/ESI but changes load/store order; naming both inputs after the write returns to baseline. [Numbering and complete controls](knowledge/anm-device-context.md#fan-lifetime-numbering-2026-12-02) |
| `AnmVm::load_from`, `0x46ffb0` | 650 | 650 | 647 bytes match. Calibrated C2 local liveness introduces the `read`/`src` conflict at `malloc`'s alias definition. Removing that conflict alone frees the second argument home for the callback-field pointer; both homes must be preserved together. All six source controls are restored. [Coupled stack homes](knowledge/anm-snapshot-read-inputs.md#coupled-stack-homes-2026-12-03) |
| `ScorefileStatus::init`, `0x449720` | 181 | 183 | Both lock-import preloads survive to NColor at priority 312, but the function's frame flags make `NColMdPerFuncInit` remove EBX from the initial register set. The relevant masked fields already select that branch at PreLower entry. Follow their earlier producers; nine source controls are restored. [Status register availability](knowledge/status-and-replay-lock-inputs.md#status-excludes-ebx-before-allocating-the-imports-2026-12-03) |
| `collision_line_rect`, `0x404600` | 947 | 947 | 707 bytes match after correcting the edge-array end binding. Position still loads after trig calls; start-coordinate homes and distance inputs differ. Vector and endpoint-record controls are restored. [Endpoint and cursor evidence](knowledge/collision-predicate-endpoints.md#edge-array-limit-identity) |
| `SoundManager::update_sound_thread`, `0x45e330` | 1,428 | 1,428 | 1,425 bytes match. LFTR keeps the first equal-depth candidate; inserting the count-zero index before the pan index puts pan first. Preserve the scalar count cache while changing that relation. The copy SIB also remains. [Queue candidates](knowledge/audio-scalar-and-sound-data.md#equal-depth-queue-candidates) |
| `WinMain`, `0x459830` | 2,919 | 2,919 | 900 bytes match. Whole-loop helper variants trade correct frame-status allocation against cached imports, producing 2,903 or 2,935 bytes and invalidating the deleting-destructor caller proof. All six controls are restored. `result` controls restart; WinMain returns zero. [Loop inputs](knowledge/winmain-loop-inputs.md) |
| `TitleInf::do_player_data`, `0x452330` | 2,304 | 2,304 | 2,302 bytes match; the intrinsic argument sort exchanges inputs using keys derived from partial-accumulator ordinals shifted left six bits. Follow their real source inputs. [Menu inputs](knowledge/title-menu-compiler-context.md#vector-reduction-formation) |

Other subsystem work and inventory closure are in [ROADMAP.md](ROADMAP.md).
The [detailed 2026-12-02 notes](HANDOFF_20261202.md) retain older candidate
leads and controls. [The knowledge index](knowledge/README.md) links ownership,
EH, switch and shared-provider evidence. Earlier dated handoffs preserve
chronology rather than current measurements.

## Working rules that matter here

Use natural C/C++. Do not add dummy locals, dead arithmetic, padding or new
`volatile` casts to obtain bytes. Existing legacy placeholders and operand-order
casts have known dependencies; removing them is a reconstruction change,
not routine cleanup. See [the source guide](../src/README.md).

Build incrementally, then compare complete affected owners, all annotated
owners in the edited TU and known affected callers. Include extents, linked
fields, relocations, EH and switch ownership. Shared-header or ABI changes
need the relevant consumers. Diagnostic disassembly and compiler traces give
no separate exact credit.

Wait for a build/link to exit before reading its PE. Wait for an audit to
return before editing its inputs or starting another build. One policy-helper
trial was correctly refused when those operations overlapped; its log is
preserved and supplies no passing result.

A debugger link must reproduce the ordinary native owners before its C2
observations are used. The current freeze trace captures only 800-tuple
prefixes; its complete-code calibration covers 98 owners. Other compiler
packets have their own scopes and input identities.

Use existing commands from this directory:

```sh
scripts/repo-python scripts/build.py
scripts/repo-python scripts/audit-reference.py --address 0x458af0 --json .analysis/blur-next.json
```

Repeat `--address` for an affected batch. Reserve a full audit or clean build
for a meaningful milestone or demonstrated dependency problem. Ordinary
Markdown edits need diff review, without rebuilding or refreshing receipts.
