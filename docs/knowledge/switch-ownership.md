# Bounded switch ownership

## Original extent evidence

The 2026-11-11 review found code-only Ghidra extents that omit compiler-owned
absolute jump tables. The original executable establishes each table's scope:
a register comparison against the maximum unsigned index, an adjacent `ja`
default branch, and `jmp dword ptr [index * 4 + table]`. The table starts at the
encoded absolute address and has exactly maximum-index + 1 four-byte slots.
Every slot points to a decoded instruction start within the same code owner.
The complete extent includes the code, zero to three alignment bytes and every
table slot. No independent function starts within these extended extents.

| Original start | Owner | Code | Padding | Slots | Complete bytes |
| --- | --- | ---: | ---: | ---: | ---: |
| `0x00401460` | `UpdateFuncRegistry::run_all_on_tick` | 272 | 0 | 9 | 308 |
| `0x004015A0` | `UpdateFuncRegistry::run_all_on_draw` | 235 | 1 | 6 | 260 |
| `0x00402FF0` | `PosVel::update_secondary_fields` | 255 | 1 | 5 | 276 |
| `0x00403110` | `PosVel::step` | 679 | 1 | 5 | 700 |
| `0x00407900` | `anm_masked_effect_on_switch` | 296 | 0 | 10 | 336 |
| `0x0040DA90` | `BombInf::destroy_all` | 127 | 1 | 4 | 144 |
| `0x0044B530` | `TitleInf::on_draw` | 108 | 0 | 12 | 156 |
| `0x00468C00` | `AnmVm::write_sprite_corners` | 84 | 0 | 4 | 100 |

`config/switch-owners.toml` pins each complete original extent hash, guard and
dispatch instruction offsets, code/table boundary and every case destination.
These records were derived from the original, separately from candidate byte
comparison. The original-review diagnostic is
`.analysis/bounded-switch-original-review.json`. Candidate PDB contributions
supply the independently required complete candidate sizes; they do not define
original table bounds.

For example, the corners owner compares EAX with 3 at `0x00468C12`, branches
above the range, and dispatches at `0x00468C17` through `0x00468C54`. Its four
slots point to offsets `0x39`, `0x1E`, `0x39`, `0x39`. The old 84-byte code
extent omitted all 16 table bytes. The next independent function starts at
`0x00468C70`, outside the complete 100-byte owner.

## Strict comparison contract

`scripts/switch_ownership.py` validates the original and candidate structures.
It requires the unsigned guard and adjacent branch to use the dispatch index,
all slots to target owned instruction starts, and the full reviewed mapping.
Direct and table edges cannot bypass the comparison by entering its branch or
dispatch. Alignment bytes must be NOP or INT3 and the table must be aligned.
The candidate dispatch operand and every complete table slot require PE base
relocations. Partial, extra or crossing table relocations are refused.

`Context.check_boundary` decodes the reviewed code portion for control-flow
checks and retains full-extent overlap checks. It permits only that specific
reviewed indirect dispatch. Other indirect dispatches remain incomplete.
The existing exhaustive field enumeration and replay then compare every byte
of the complete PDB contribution, including padding and every table entry.
This adds no masks, shortened contributions, inferred external identities or
upstream matching authority. Both the proof module and records participate in
the Oracle fingerprint.

Nineteen controls cover all reviewed original extents, alignment
padding, partial/expanded ownership, target hashes, signed/wrong bounds,
index disagreement, table-address interiors, every case mapping, invalid case
destinations, missing/extra/crossing relocations, bypassing the guard, overlapping owners and
unreviewed indirect jumps. Complete replays also verify every table field and
reject changed code and alignment bytes. See `.analysis/switch-ownership-controls.log`.

## Screen-center literal

The masked-effect callback's source initializes position to `(320, 240, 0)`.
The original instruction at `0x004079C6` loads a four-byte `240.0f` from
`0x00494678`; its complete bytes are `00 00 70 43`. This establishes the
`__real@43700000` binding independently of comparison operands. The adjacent
instruction at `0x004079CE` loads `320.0f` from `0x00494690` and cannot witness
the 240 binding. The existing typed-literal validation checks the value, width,
candidate bytes and fixed original instruction witness. New negative controls
reject the adjacent read, a wrong load mnemonic and a wrong width.

## Masked-effect center construction (2026-11-30)

The current 336-byte masked-effect switch owner matches 291 bytes locally;
its unsigned guard, table boundary and case mapping pass the bounded-switch
checks. Explicitly building a real `D3DXVECTOR3` center through Y, X and Z
member assignments, then retaining the four chained position copies, restores
the original 240-before-320 load order. The complete owner stays 336 bytes and
matches 295 bytes. Its zero still materializes at offsets `0xdf`/`0xe6`, before
the four XY stores; the target materializes it at `0xff`/`0x106`, after those
stores. This remains a complete-owner mismatch, so the control is restored.

All 45 preceding passes survive across 52 compared owners: nineteen from the
ANM callback unit plus thirty-three ReplayManager/registry/deletion callers.
The Replay scope verifies restoration of its input experiments and preserves
the destructor's new pass. Evidence, full trial PE/MAP/PDB and source remain
under `.analysis/masked-position-inputs/` (`center-fields.json` and
`center-fields.*`); `restored.json` checks the final source restoration. Follow
the zero value through aggregate-copy lowering and scheduling before another
center-literal ordering rewrite. Diagnostic disassembly beyond
code offset `0x128` includes the jump table and must not be interpreted as
instructions; the strict comparison still includes every table byte and field.

### Zero construction and final scheduling

A read-only v141 link now reproduces all nineteen complete callback-unit
bodies. The comparison checks the masked switch's entire 336-byte PDB owner,
including the independently reviewed guard, every table destination and all
relocations in both images. Ten properly nested linear entry/return walks
terminate without truncation; the final scheduler runs inside `PreEncode`.
Evidence is `.analysis/masked-zero-phases/`, especially `phase-control.json`,
`allocation.jsonl` and `phase-summary.json`.

The zero definition already precedes the four aggregate copies at
`PreLower` return. `Lower` expands each copy into an eight-byte XY part and
a four-byte Z part. After `NColor`, a single read of the zero temporary
feeds all four Z stores. At scheduler entry, the XY and Z stores are
interleaved; the zero read follows the first XY store. At return, all four
XY stores precede all four Z stores, while both the zero definition and read precede the first XY
store. Thus final scheduling moves the read earlier and groups stores, but
does not originate the early zero definition.

Replacing the chained assignment with explicit copies from each preceding
VM reproduces all nineteen baseline bodies after complete field-aware
comparison (`separate-control.json`). A four-iteration position-initialization
loop instead produces a 384-byte owner, against the target's 336, while
preserving all sixteen preceding callback passes (`position-loop.json`). Both
controls are restored. Follow the shared zero home's scheduling dependencies
and priorities before another copy-syntax rewrite.

### Shared-zero dependencies and priorities

A second read-only observation reproduces all nineteen callback-unit bodies
and records eight complete `SchComputeStaticPriority` entry/return pairs.
Every node and edge walk closes within its sampled graph. The position block
has seventeen nodes and thirty-three edges; all observed heights satisfy
`height = max(successor height + edge latency + 1)`, with zero at the exit.
The relevant computed priorities are:

| Operation | Height | Priority |
| --- | ---: | ---: |
| Zero definition | 4 | `0x1400` |
| Shared zero read | 3 | `0x9c00` |
| Each XY store | 3 | `0x1000` |
| Each Z store | 2 | `0x0c00` |

The zero definition feeds its read through a `0x20` edge with latency zero.
No XY-store node has a path to the zero definition. The definition is therefore
available independently of those stores and has higher priority; its newly
available read then outranks them too. This accounts for the early zero pair
without relying on an equal-priority ordinal tie. Evidence is under
`.analysis/masked-zero-priority/`: `priority.jsonl`, `priority-summary.json`
and `priority-control.json`. Sampling uses real function entries and explicit
return-PC, stack and thread checks, rather than treating an internal scheduler
instruction as a call entry.

Two source controls preserve the preceding sixteen callback passes. Passing
a field-built center to an inline copy helper by const reference reproduces
all nineteen bodies of the earlier 295/336-byte field-construction control.
Constructing the SDK vector from an initialized `D3DVECTOR` reproduces all
nineteen original baseline bodies. Full field comparisons are
`reference-control.json` and `base-vector-control.json`; both source controls
are restored. Neither input form recovers the required zero placement.

A separate private `/favor:blend` recompilation and link reproduces all
nineteen ordinary callback bodies, including their PDB extents and bound
fields. Its paired `/favor:ATOM` control grows the masked callback to 340
bytes, with 300 bytes of code/padding followed by its forty-byte table. The
zero definition/read still precede all four XY stores. This diagnostic does
not recover the target block, and the normal recipe remains unchanged. Inputs,
compiler logs, both complete images and disassembly remain under
`.analysis/masked-scheduler-model/`; `blend-control.json` establishes the
ordinary recompilation control and `masked-owners.json` records both extents.
Follow the scalar home and its source lifetime during aggregate-copy lowering
before another local spelling or scheduling-model control.

## Virtual tail calls

`EclRunContext::get_int_arg` (`0x00473C90`) and `get_float_arg_ptr`
(`0x004743A0`) end one path with `JMP [vptr + slot]` after restoring their
frame. The boundary check accepts such a mid-function indirect jump only when
its operand has a base register and no index, a slot-aligned displacement
below 0x1000, and the base was loaded by `MOV reg, [ECX]` in the same block
with neither register written again. It leaves the function, so it needs no
switch ownership. Both owners are exact.

## Interposed register save

`ScreenEffect::initialize` (`0x0045D1A0`) saves ESI between its `ja` default
branch and the dispatch. A record may name that one-byte `push` with
`saved_register_push_offset`; it must be EBX, ESI or EDI and not the index
register. The complete owner is 406 code bytes, two padding bytes and the
ten-entry table (448 bytes), and it is exact.
