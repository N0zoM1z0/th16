# GUI notice ownership and compiler context

## Original notice extent

`Gui::show_notice` starts at `0x42bcf0`. Its seven-entry unchecked dispatch
at `0x42bd01` reads the kind from EBP+`0x0c` and indexes the table at
`0x42c054`. The old 24-byte Ghidra extent ended immediately after that jump,
omitting the actual notice handlers. The original-only traversal reaches all
257 instructions in 866 code bytes. Two NOP bytes and 28 table bytes complete
the 896-byte extent, ending immediately before `show_stage_clear_bonus` at
`0x42c070`. No other inventory entry or unexplained gap lies in that range.
The target has no PE base-relocation directory; the table address and each
cell are read directly from its instruction and data bytes.

The fixed original review is
`.analysis/title-compiler/review-gui-notice-original.py`; its hashes, targets
and coverage are in `gui-notice-original-owner.json`. Ghidra's caller query is
`gui-notice-context.txt`. Source/candidate sizes are not inputs to the review.
The restored candidate has 888 bytes, still incomplete against 896. The
boundary remains provisional for comparison: the existing bounded-switch
verifier does not accept this unchecked dispatch, and its checks have not
been relaxed. This review grants no exact credit.

## Rejected source controls

Changing the high-score flag access from its low bitfield to the full flag
word leaves `update_score` at 195 bytes against the target's 224. Its integer
body remains close; the target additionally realigns its frame through EBX.
Replacing only show_notice's effect-creation wrappers with direct calls while
removing its old dead-double placeholder expands that owner to 932 bytes and
does not repair update_score or the season gauge. The real creator retains
its complete 236-byte pass. Both controls are restored. Reports are
`gui-hiscore-word-strict.json` (56 related owners) and
`gui-notice-direct-strict.json` (47 owners) under `.analysis/title-compiler/`.

## Verified compiler call graph

The read-only `trace-gui-caller-frame.py` observer exits normally and reproduces
all 47 complete ordinary owners. Its guarded image, map and trace use the
`gui-caller-frame` prefix under `.analysis/title-compiler/`. In both native
frame-decision walks, `MdmComputeReferenceWeights` returns zero with both
reference counters zero for notice, score and season-gauge updates.

Before native frame selection, notice has node flags `0x1000` and weight data
`[4, 4, 0, 0]`; score has `0x1800` and `[0, 3, 0, 0]`; season gauge has zero
flags and weights. Score's sole callee is notice, with edge weight 1 and flags
`0xa0`. Its caller is `GameThread::on_tick_body`, whose node flags are
`0xc00`. Notice reaches the opaque `create_effect_via_pointer` wrapper with
weight 15, rather than having a direct edge to the real effect creator.
Season gauge instead has its own interrupt, VM lookup, gauge-ratio and
`anm_vm_run_func` edges. These are observed candidate compiler facts; the
target's corresponding intermediate graph is unavailable.

A function-pointer accessor around the GameThread score call leaves score at
195 bytes and preserves that caller's complete 945-byte pass. It does not
repair score's missing EBX alignment prologue. The accessor is restored;
`gui-score-callback-strict.json` records its 61-owner control. This simple
accessor does not establish a separate opaque compiler boundary. Follow the
real caller/provider summaries before changing score's local declarations,
and preserve the exact GameThread caller and world creator. For notice, first
recover the eight missing bytes from natural source. Its unchecked table will
also need an independently reviewed comparison model before a complete pass
can be claimed; the current bounded-switch rules remain unchanged.

## Alignment selection and visibility controls

The later `trace-gui-alignment.py` observation reproduces all 67 complete
owners in `gui-ecl-restored-related-strict.json`; its guard and images use
the `gui-alignment-stages` prefix. All ten global entry/return snapshots
complete. Before accumulation, notice has local weight 4, score has zero,
season gauge has zero, and GameThread tick has 3. Accumulation produces
`[4, 4, 0, 0]`, `[0, 3, 0, 0]`, `[0, 0, 0, 0]` and
`[3, 2460572, 0, 0]` respectively. `CgNewDoubleAlignDecision` already selects
the final node flags `0x1000`, `0x1800`, zero and `0xc00`; subsequent hoisting
and final selection retain them. The global pass selects score's alignment
before native register allocation.

Removing notice's existing dead-double placeholder alone reduces its extent
from 888 to 884 bytes and leaves score at 195. Its 67-owner comparison keeps
57 passes, but the complete caller scopes reveal three lost passes:

| Owner | Restored source | Placeholder removed |
| --- | --- | --- |
| `Item::collect_point` (`0x430620`) | 384-byte pass | One-byte mismatch |
| `Globals::add_power` (`0x43ddf0`) | 93-byte pass | 89 bytes, incomplete |
| `show_extend_notice` (`0x43e080`) | 194-byte pass | 165 bytes, incomplete |

The 46-owner control is `gui-no-placeholder-callers-strict.json`; its restored
baseline is part of `gui-restored-callers-interp-strict.json`. The placeholder
is restored. Its current effect crosses translation units, so deleting it
requires a natural replacement that preserves these callers too.

Two private visibility controls narrow the remaining question. Splitting only
`AnmManager::get_vm_with_id` into another `/GL` object preserves the instruction
and data bytes of the 67 selected comparison windows after linked fields are
excluded. Compiling that one lookup as native COFF prevents notice from
reloading the global manager, but saves the manager to the stack instead of
the target's EBX. Notice remains 888 bytes. Inputs use `lookup-single-`;
`gui-lookup-boundary-code-comparison.json` records the diagnostic windows.

A separate GameThread control retains complete PDB extents. Its `/GL` copy
reproduces all 67 complete owners after linked fields are excluded. Compiling
GameThread as native COFF leaves score at 195 and notice at 888 while changing
tick from 945 to 985 bytes. It changes 29 of the 67 complete owners, including
ECL's extent from 21,396 to 21,408 bytes with its opcode 601 source held fixed.
Hiding this caller alone therefore does not repair score. Sources, receipts,
images and comparison are under `game-tick-visibility-*`; the summary is
`gui-game-tick-visibility-comparison.json`. Neither native control changes
the ordinary compiler profile or establishes a source match. Follow the
real weighted callee graph and original source partition before repeating
local frame declarations or callback-accessor forms.
