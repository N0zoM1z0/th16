# Exact dialogue VM construction and position-array context

Starting checkpoint: `4087c56`, PDB age 504. The complete **1,223-byte**
`GuiMsgVm::GuiMsgVm` at `0x00429B20` is now **exact**, improving from 1,080
matching bytes. Only `Gui.cpp` and `Gui.h` retain game-source changes. No game
runtime, native fixture or emulation is used.

## Retained source and layout

The four default text positions previously had separate `Float3` member
declarations. Existing script source indexed them through
`(&side_text_pos_0)[active_side]`. They are now one ordinary member array:

```cpp
Float3 side_text_pos[4];
```

The constructor still calls the existing `set_float3` helper four times with
`(16, 0, 0)`; script accesses use `side_text_pos[active_side]`. No helper body,
timer, flag declaration, callback argument or compiler option changes.
The array occupies the same **48 bytes at `[0x15C,0x18C)`**. A new offset
assertion and the existing following-member/size assertions preserve
`ecl_resume_timer` at `0x18C`, the bubble position at `0x1B0`, and the complete
`0x1C8` object layout.

With separate members, MSVC places seven scalar state-clear stores after most
coordinate construction. With the array, the original source statement order
produces the original instruction order: next line, cleared state, four colors
and active side are cleared before the coordinate writes. The packed X/Y
stores and stack-to-Z transfers remain intact. Only **143 raw bytes** change,
all inside parent interval **`[0x3A7,0x45A)`**. There is no padding, register
constraint, added volatile access, barrier, forced inlining, cookie suppression
or Oracle exception.

This is a natural source/type organization that reproduces the complete
owner; it does not prove the original C++ declaration or spelling. In
particular, the script case sets `active_side` to zero and its native position
reads can be constant-folded. The old source indexing expression alone is not
independent proof of a general runtime array index or its bounds. The complete
script interpreter remains raw-identical and incomplete, with its existing
nine unbound fields. Source-origin review remains open.

## Complete static acceptance

Independent original-only traversal reaches all **287 instructions** in the
1,223-byte owner, with **26 calls**, **22 branches** and one return at offset
**1,220**. Its complete SHA-256 is
`37aace843463bba3c737163c51862346147fcdcec4c0e4ae613f7f0f49f1c6e2`.
No subrange or reordered-instruction equivalence receives credit.

Focused, canonical and standalone strict comparison pass every owned byte
and all **33 linked fields: 25 REL32 and eight DIR32**. All field identities,
offsets and all 956 comparison-unit definitions remain unchanged. Original
and candidate extents are both 1,223 bytes.

Canonical totals are **893 exact, 63 mismatch and 259 incomplete** among
1,215 annotations, with **182,330 exact primary bytes** and **956 units**.
All prior 892 exact results and the other 1,214 annotation results/diagnostics
are preserved, apart from current build identities. Every original boundary
and comparison address is unchanged.

All other **1,718 native owners** remain raw-identical (**525,913 bytes**),
including Boss logic, the Reimu bomb update and the dialogue interpreter.
All candidate addresses/extents, all image base relocations and every raw
`.text` byte outside this constructor are unchanged. The final constructor
is raw-identical to the first exact PDB-514 image. The final incremental
build is **PDB age 515**, source input
`80da752f1d593ebbb54bc5fecf92210566c8ba0ed0acb6e05ce1e4659e99259d`.
Factory acceptance is not submitted.

## Rejected source forms and substantial-owner follow-up

| Dialogue initialization form | Complete candidate bytes | Result |
| --- | ---: | --- |
| Explicit coordinate component stores | 1,210 | Loses packed vector/stack-to-Z construction and the original frame |
| Combined scalar/position initialization helper | 1,028 | Adds an out-of-line call absent from the original |
| Scalar-state helper only | 1,223 | Inlines but preserves the complete baseline mismatch |
| Position-state helper only | 1,097 | Adds an out-of-line call absent from the original |
| Four-element position array | 1,223 | Complete exact owner; retained |

A Boss statistics helper with direct side effects and a void result is also
rejected. Combined with conditional dialogue suppression, the complete logic
owner is **2,199/2,207 bytes**. It preserves both statistics additions but still
loads the manager too early and exchanges the damage registers. Both original
source changes are restored; see the Boss hit-effect work (Git history).

The complete **1,145-byte** `BombReimuAInf::on_tick` at `0x00410DE0` is also
reviewed: all **298 instructions** are reachable, with 19 calls, 34 branches
and returns at offsets 268, 481 and 1,144. A frame predicate, a predicate with
an explicit frame value, a shared loop index and a frame/changed-state output
helper all fail the complete owner and are restored. Every candidate remains
1,145 bytes; equal size does not resolve the timer-register, pointer-reload
and stack-slot differences. No partial exact credit is added.

Preserve `.analysis/dialogue-initialization-work/`: baseline/first-exact/final
five-artifact images, complete owner inventories and packets, original CFG,
source snapshots/build logs, focused/canonical/standalone reports and both
image regressions. Preserve `.analysis/boss-statistics-call-work/` and
`.analysis/reimu-bomb-tick-work/`, including failed source forms, complete
packets, focused reports and trial images. Keep the current incremental graph.

## Dialogue argument and position controls, 2026-12-02

The four text-decoding sites in `GuiMsgVm::run` now address variable-length
arguments as raw bytes plus `offsetof(MsgRawInstr, args)`, rather than through
the nominal one-element string member. The site at `+0x34c` changes from
`8d 49 04` to the target's `83 c1 04`. The other three pointer adjustments
retain their existing ADD instructions. The complete owner remains 4,780 bytes
and still fails the reviewed switch-padding check because the coordinate
scaling sequence consumes one extra code byte before the table.

Capturing the raw pointer in `text`, advancing it, then assigning the decoded
result back to `text` is a different control: it shrinks the owner to 4,776
bytes and changes the timer's floating addition. Keep the single-expression
argument view instead.

The following position controls are restored:

- Scaling both coordinates through one scalar-argument helper gives 4,776
  bytes; both multiplies fold their coordinate loads into memory operands.
  Extracting only X, or merely exchanging the X/Y statements, retains the
  original unwanted X load and 4,780-byte extent.
- Combining all three vectors into one constructor expression gives 4,776
  bytes and changes the stores before `transform_coords`.
- Reversing the SDK addition's two vector arguments repairs X but reverses
  Y and Z. Copying the first vector into `pos` before an in-place SDK addition,
  combined with Y-first scaling, instead gives 4,804 bytes and stack copies.

Focused reports and locating disassembly use `.analysis/gui-run-*` and
`.analysis/gui-popup-*`. These controls distinguish a real argument-view
improvement from changes that merely move the floating differences elsewhere.
The final 99-owner comparison, `.analysis/ui-followup-final.json`, preserves
all 88 preceding passes across Gui, PopupManager, AnmManager, Interp and
SoundManager. Only the dialogue argument-view source change is retained.

### Where the scaling operands turn

`GuiMsgVm::run` still has the target's 4,780-byte extent, but its extra
scale instruction replaces one byte of table alignment. The read-only
links in `.analysis/gui-run-fpprobe/` and `.analysis/gui-run-fpinner/`
reproduce all 101 ordinary owners, raw text and relocations. Both multiply
tuples enter `PreLower` with the division result on the left. `GlobalOptimize`
shares the division without changing either input order. The following
`OptFuncExpr` flips both multiplies, putting the stack coordinate on the
left; Lower and NColor keep that order. Follow the X expression inside
`OptFuncExpr`. The target wants Y to keep the coordinate on the left and X
to use the factor on the left, so reversing both is not a closure.

The `Float2` in-place scale gives 4,776 bytes and folds both coordinate
loads, not just X. A distinct scaled text position instead gives 4,792
bytes and retains the unwanted X load. Building the first position sum
component by component can put entity X first, but also reverses Y and Z.
A separate YZ vector preserves all three operand directions but exchanges
the X/Z registers and moves the receiver setup. An in-place third-vector
addition admits the switch proof but matches only 4,640 of 4,780 bytes;
it changes the position schedule beyond the residual two sites.

All those controls were restored in
`.analysis/gui-run-focus/coordinate-output-restored.json`.

### Reuse the VM's position transform

`GuiMsgVm::run` now uses `AnmVm::get_own_transformed_pos` for the bubble.
LTCG inlines the position sum and leaves the original `transform_coords`
call. All 18 previously differing bytes in the position sum now match,
with no other raw text or relocation changes. The 149-owner report
`.analysis/gui-run-focus/bubble-transform-retained.json` preserves every
outcome, including both VM position helpers. `GuiMsgVm::run` still fails
the table-padding check on the scale sequence.

The calibrated `.analysis/gui-run-fporder/` trace of the pre-change
coordinate code follows the two `OptExpr2` assignments, not the standalone
multiply tuples. The first `FactCanonSort` call orders the coordinate ahead
of the shared factor on both axes: keys `0x18120` (X) and `0x18140` (Y)
beat `0x165c0` (factor). Changing C++ multiplication spelling or declaring
an early factor does not change the emitted order. Reading X through the
returned coordinate pointer of `transform_coords` does fold the X operand,
but retains the EAX alias and grows the owner to 4,820 bytes. The retained
position helper leaves only the asymmetric scale input to recover. Its own
returned position pointer is byte-neutral. A two-field accumulator folds
both multiplies and changes the earlier position schedule; a scalar X
intrinsic preserves operand direction but keeps an explicit X load and
adds a register copy. Both controls are restored in
`.analysis/gui-run-focus/position-helper-restored.json`.

The later `scale-split-ctor` trial initialized an XY pair with the factor
and scaled Y, then multiplied the pair's X by the original X. It kept both
coordinate loads and moved the earlier position schedule. The trial is
restored; compare its `-coords.asm` and the earlier
`retained-split-axis-coords.asm` in `.analysis/gui-run-focus/` before trying
another pair representation. The latest handoff replay has the same
4,780-byte extent and switch-padding refusal as the pre-trial build.

### Closed: scale the existing XY view in place

The complete `GuiMsgVm::run` owner at 0x42A1D0 now passes the local strict
Oracle, 4,780 of 4,780 bytes with all 255 linked fields. Rather than copy
coordinates to a new vector or express two independent scalar assignments,
use the SDK's existing `D3DXVec2Scale` on the XY prefix of the transformed
position. This preserves Z and uses the same storage for both input and
output:

```cpp
D3DXVec2Scale((Float2 *)&pos, (const Float2 *)&pos,
              2.0f / g_screen_coord_scale);
```

The original Y coordinate load and register multiply now precede the
factor copy and memory-operand X multiply, with the original switch
alignment restored. There are no changes to the switch proof, data
ownership, compiler options or the earlier position transformation.

The shared-position control changed earlier layout and shrank the owner
to 4,756 bytes. Scalar conversion helpers retained the extra X load; a
representation copy added a temporary store. The successful in-place SDK
call retains the original stack slots and asymmetric instruction order.
Evidence is under `.analysis/gui-run-focus/shared-position-20261205/`,
`scalar-coordinate-20261205/` and `xy-view-20261205/`. The final 107-owner
report is `.analysis/gui-run-focus/xy-exact-final/audit.json`: 98 exact,
seven incomplete, two mismatch, no regression among the 103 overlapping
owners of the December 3 controls. It also retains the new 175-byte ECL
getter closure and its caller and adjacent getters.

This is a complete local linked-owner match, not raw whole-image identity
or a submitted Factory receipt. The earlier failed scaling controls above
remain historical compiler evidence.

## Recover the dialogue flags and color array (2026-12-13)

The original `GuiMsgVm::run` reads its flags at `this+0x190`. Opcode 10
updates bit 0 with the xor/and/xor sequence at `0x42afc2`; opcode 29
updates bits 2–5 with the sequence at `0x42b161`. Its text calls, for
example the one at `0x42a307`, load the color from `this + side*4 + 0x1a0`.
The four colors now form an actual `i32[4]` member, and the flag word
and bitfields share an explicit union rather than a cast to an unrelated
object. Offset and size assertions preserve the established layout.

The incremental reports in `.analysis/gpt-web-20261213/gui-baseline.json`
and `gui-fields.json` preserve all 49 scoped owner results (41 local
exact, eight incomplete), sizes, addresses and field bindings. The entire
linked `.text`, `.data` and `.reloc` sections are byte-identical across
this change. The dialogue constructor and the complete 4,780-byte `run` both
remain locally exact in the current baseline and retained reports. This is
source-layout recovery, not an additional exact owner.
