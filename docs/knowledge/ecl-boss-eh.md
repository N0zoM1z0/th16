# ECL boss exception-cleanup graph

Start with the [current handoff](../NEXT_AGENT.md) and the
[complete EH replay](#2026-12-12--complete-eh-graph-and-the-dispatch-frontier).
The retained source matches the 21,408-byte extent and EH graph. The upper
interpreter remains incomplete at switch ownership. Earlier measurements
below describe their dated checkpoints, not the present build.

## 2026-12-07: typed scratch union and near-frame checkpoint

The retained `src/EnemyEcl.cpp` shape now models the four mutually exclusive
laser parameter temporaries as actual `LaserLineInner`, `LaserInfiniteInner`,
`LaserBeamInner`, and `LaserCurveInner` union members. `EclScratchStorage`
is declared after the register-hinted dispatcher locals. The stage-Fog
`CameraSky` is case-local; `etOffsetRad` uses its own case-local `Float3`.
The hitbox rectangle uses an 8-byte `Float2` for width/height and passes its
first two fields to `cancel_rectangle_as_bomb`; the callee reads only `size.x`
and `size.y`. No assembly or padding is involved.

The 2026-12-07 incremental build is deliberately a checkpoint, not an exact
owner. The retail owner is 21,408 bytes with `sub esp,0x478`; this candidate is
21,360 bytes with `sub esp,0x470`. Its actual Fog cleanup funclet loads the
saved allocation pointer from EBP-`0x424` (retail EBP-`0x420`), and its EH3
handler checks the node at EDX-`0x47c` (retail EDX-`0x484`); the state remains
at `-4`. The focused audit accepts the complete EH aggregate and stops only
at the independent complete-owner boundary. Do not call this exact until the
remaining 48-byte owner difference and the two small stack-slot deltas are
resolved. Build/audit evidence and the C2 StackPack trace are retained under
`.analysis/ecl-boss-focus/stack-lifetimes-20261207/restore-near-frame-source/`.

The C2 trace records the 888-byte scratch object, 28-byte stage sky, 64-byte
spell destination, and 8-byte hitbox size as separate typed locals. This is
why the current source shape is preferred over the older raw-byte scratch
layout or the function-scope sky/vector experiments. The EH profile in
`scripts/eh_ecl_boss.py` records the candidate's observed `-0x424` / `-0x47c`
operands separately from the retail `-0x420` / `-0x484` operands.


`EnemyData::ecl_run_over_300` at `0x0041DCB0` owns one EH3 cleanup path for
its inlined `new Fog(0, 0x11, 0)` operation. The original cleanup aggregate at
`0x0048A6B0` is 58 bytes: an 18-byte sized-delete funclet followed by a
40-byte EH3 handler at `0x0048A6C2`. The target handler checks the cookie and
EH state at frame-relative offsets `-0x484` and `-4` respectively. Its one-state
FuncInfo is at `0x0049B274` and its unwind-map entry follows the 36-byte header.

At the 2026-11-27 checkpoint the complete candidate owner was 21,396 bytes
against the 21,408-byte target; after the 2026-11-28 moveVel argument fix
(`ade364e`) it is 21,412 bytes, so slot offsets below need rechecking. Its saved Fog pointer is now at EBP-`0x418`, while cookie
and state remain at `-0x45c` and `-4`. At candidate `0x43903d`, the result of
the 28-byte allocation is saved to that slot; the constructor at `0x43a660`
receives the same pointer, and its result is stored in the Fog field at
`0x439054`. The sized-delete action loads EBP-`0x418`. The existing review
profile now pins that independently rechecked candidate slot; the complete
58-byte code aggregate, 44-byte descriptor, five linked fields and target
identity requirements remain intact. Wrong saved-pointer, cookie, state,
delete-size and call operands are rejected by the EH identity controls.
Evidence is in `.analysis/title-compiler/fabs-ecl-eh-delta.json` and
`fabs-retained-related-strict.json`. The ECL owner remains incomplete because
its extent differs. Three pre-change compiler images (`replay-save-ssa`,
`replay-save-regroup` and `replay-save-inner-expr` under
`.analysis/title-compiler/`) already have the same 19,964-byte code region and
Fog/cookie offsets while `zun_fabsf` is still a jump wrapper. The earlier
attribution of this extent and slot to the absolute-value source change was
incorrect. The opcode measurements below belong to earlier contexts.

An isolated source control identifies the existing dirty opcode 601 vector
assignment as the cause. With the same remaining object graph, its private
image reproduces all 147 ordinary owners byte for byte. Restoring only the
committed scalar form changes only the ECL owner: code grows from 19,964 to
19,976 bytes, the complete extent returns to 21,408, and the Fog slot returns
to EBP-`0x40c`. The cookie remains at `-0x45c`. Inputs and comparison are in
`ecl-601-context-inputs.json` and `ecl-601-context-comparison.json` under
`.analysis/title-compiler/`; the two private graphs use `ecl-601-current/` and
`ecl-601-head/`. They are compiler diagnostics, not acceptance receipts.

This source difference also changes other cases inside the same owner. In
opcode 416, the vector context folds the Z memory operand and removes later
alignment padding: its 150-byte region has the target extent, while the scalar
control occupies 154 bytes. Reading Z through the existing volatile pointer
instead expands this region to 157 bytes and is rejected. The ordinary source
is restored with the preexisting opcode 601 hunk intact. Opcode 601 itself is
231 bytes in both images but still differs in branch-local address formation
and Y/Z dataflow. Matching either a case length or the aggregate length does
not close the owner. Recheck selected cases in this vector context instead of
combining measurements from the scalar baseline.

The cookie negative control now mutates the displacement at byte 27 of the
58-byte aggregate. The old offset 28 also overwrote the following instruction,
so it did not isolate a wrong-cookie operand. All 26 EH identity controls pass
with the corrected mutation; the compared cleanup rules are unchanged.

At the preceding menu checkpoint, the candidate kept the same 18+40-byte
action/handler shape in the
`EnemyEcl.obj` PDB contribution. Its saved Fog pointer, cookie and state were at
frame offsets `-0x40c`, `-0x45c`, and `-4`, respectively. The pointer offset is
verified against the actual allocation store and matching load in the
sized-delete funclet; the cookie and state offsets are read from the emitted
EH3 handler loads. The original uses `-0x420`, `-0x484`, and `-4`.

Returning the shot-origin helper's `D3DXVECTOR3` by value, with the original
`has_origin` true branch first and y loaded before the branch, adds 32 bytes
over the original output-pointer helper (21,296 to 21,328 bytes). The ET_ON
direct-reference experiment then removes 16 bytes, leaving a 21,312-byte owner
and a 96-byte extent difference at the prior checkpoint (whole-owner
instruction-signature alignment 0.93995). Inlining the shot-origin and EX-copy
sequence into the line, infinite, and curve laser cases adds 52 bytes. Reusing
`radial_speed`, `radius`, `ellipse_angle`, and `ellipse_ratio` as their final
fallback-adjusted goal values then removes 16 bytes. The current single-angle
`moveAngleTime` dataflow, with volatile self-stores on all three non-constant
paths (mirrored, unmirrored, and missing-angle), raises the owner to 21,396
bytes, 12 bytes below the target (84 bytes net growth from the 21,312-byte
checkpoint); whole-owner alignment is 0.943183. This natural local reuse also
moves the emitted cookie slot from EBP-`0x470` to EBP-`0x46c`; the Fog pointer
remains at EBP-`0x40c` and the EH state at EBP-`4`.

`moveEllipseTime` now represents its parsed radial and ellipse goals, plus
their initial values, as four `Float2` locals rather than eight independent
scalars. This preserves the argument/fallback lifetime while allowing the
compiler to copy each pair as an aggregate. Both opcode 421 and 423 now occupy
780 bytes, matching the target extent (target/candidate instruction counts are
169/168). The complete owner remains 21,408 bytes. This changes the emitted
candidate cookie slot from EBP-`0x46c` to EBP-`0x45c`; the pointer remains at
EBP-`0x40c` and the state at EBP-`4`. Opcode 702 is 439/441 bytes and opcode
711 is 401/394.

The remaining dispatch frontier is compiler-sensitive. `moveAngleTime` is
537/531 bytes (115/114 instructions); `moveEllipseTime` is 780/780 bytes
(169/168 instructions). The ellipse case now has the target byte extent, but
one instruction and several operand/dataflow choices still differ. Ghidra's
target decompilation and the target instruction stream show that each
sentinel-checked radial/ellipse argument is replaced by its fallback and then
used as a goal; the paired locals preserve that lifetime without duplicating
scalar and vector temporaries. Register hints on the five parsed float
arguments did not change the build; ordinary local declarations are retained.

`diffF` is not missing 26 bytes of logic. The target's switch table at
`0x423040` sends Easy (entry 0) to `0x4207f3`, a 26-byte, six-instruction
block. The candidate's case-local table at `0x4398f4` sends Easy to
`0x438ef2`, also a 26-byte, six-instruction block. The candidate's remaining
three difficulty branches are inline, giving 163 + 26 = 189 bytes and 38 + 6
= 44 instructions, exactly the target's 189-byte / 44-instruction case total.
The apparent contiguous-case deficit is only block placement.

Several source-shape trials on `moveAngleTime` were measured. The current best
uses one effective `angle` local and explicit volatile self-stores on all three
non-constant paths (mirrored, unmirrored, and missing-angle). It emits 537
bytes / 114 instructions against the 531-byte / 115-instruction target and
brings the whole owner to 21,396 bytes, 12 bytes short, with alignment 0.943183.
Removing the unmirrored self-store yields a 527-byte case but a 21,380-byte
owner and slightly lower whole-owner alignment (0.943158). A two-local
`angle_for_delta` form yields a 502-byte case and a 21,348-byte owner. Making
`angle_for_delta` volatile (552 bytes / 21,412-byte owner), removing all
volatile stores, or adding register hints all aligned worse or generated larger
code. The full boss owner remains incomplete because its reviewed switch table
still differs from the candidate case mapping; the case-level byte counts are
not exact credit. Adding vector temporaries on top of the old scalar locals was
rejected: it expanded the owner to 21,536 bytes. Replacing those scalar locals with four
`Float2` pair locals instead is the retained natural-source form; it preserves
the 21,408-byte owner while changing the verified candidate cookie slot to
EBP-`0x45c`. The earlier line-only direct ellipse-field trial also aligned
worse (0.93707); a later all-inline ordinary-float-store trial reached
21,380 bytes and alignment 0.941385. The inverted shot-origin condition
ordering was 48 bytes larger and aligned worse (0.9379).
The values are measured from emitted builds, never inferred from the target
frame. Its unwind-map record
precedes the FuncInfo header in the 44-byte data contribution. The review
checks the complete target parent extent, both complete EH aggregates, the
source-qualified PDB contributions, all five instruction fields, and the
independently bound sized-delete, cookie-check and frame-handler calls. It does
not treat the parent function as exact; the main owner still requires its own
strict linked comparison.

## 2026-11-29: ET_ON branch-local vector lifetime

The retained source at checkpoint `ef65dfc` assigns a `D3DXVECTOR3` directly
to `bullet_props[slot].pos` inside each arm of the origin test. It does not
create a shared `position` reference before the branch and does not hoist the
Y offset into a separate local. This keeps the bullet-record address
branch-local, matching the target's address formation after the origin test.

The target opcode 601 case is 231 bytes / 44 instructions. The retained
candidate case is 244 bytes / 46 instructions, with a 0.87 normalized sequence
ratio. Across the 172 unique switch groups, 30 differ; the weighted case
score is 155.8. The complete candidate owner is 21,424 bytes against the
reviewed 21,408-byte target. The focused strict audit passes the reviewed EH3
and switch-mapping gates and stops only at the complete-owner boundary.
This was the best natural-source control at that checkpoint.

The earlier `a4e853e` offset-Y/memberwise experiment happened to emit a
21,408-byte extent, but its focused audit rejected the Fog cleanup / double-
cookie EH parent. Its case scan also regressed to 31 differing groups, a
169.1 weighted score, and opcode 601 at 44/42 instructions with a 0.63
sequence ratio. That extent was not valid progress; the branch-local vector
form supersedes it. Other memberwise and mixed-construction controls either
failed EH, changed switch ownership, or scored worse. Do not restore the
extent-only form or add padding to close the remaining 16 bytes.

## Positioned ANM store-order controls (2026-11-30)

A fresh complete baseline still occupies 21,424 bytes against the original
21,408. The opcode-307 diagnostic has 42 instructions against 39: its VM run
tail is not shared with the positioned ANM case. The target places rotation
before the final Z store on that path. Moving the helper's rotation write
before the entire position branch increases the 30 differing switch groups'
weighted diagnostic from 155.8 to 163.4. Writing position components with
rotation between Y and Z is worse: 31 groups and 180.9. Both complete owners
remain incomplete, and both controls are restored. The observed store order
alone does not recover the shared tail or its input lifetimes.

The incremental baseline, source replacements and logs are retained under
`.analysis/ecl-anm-front/`. The case scores describe instruction sequences;
they are not complete-owner or Factory results. Keep the shared-rotation
helper and follow the actual position pointer and stack packing before
repeating these store-order controls.

## 2026-12-03: current extent and switch refusal

Natural linkage of `InterpFloat::reset` changed the caller's emitted code
without changing ECL source. The 198-owner handoff report
(`.analysis/handoff-ready-20261203/strict.json`) measures **21,408 bytes**
for both extents at `0x41dcb0`. The strict comparison now stops at the
reviewed switch case mapping, not the earlier extent difference. Check that
mapping before comparing opcode bodies against the older case scans.

## 2026-12-05: positioned ANM coordinate addition

The main dispatch still has the original 174 entries and all 702 remap
bytes. The fresh baseline (`.analysis/ecl-boss-focus/baseline.json`)
has the original 21,408-byte extent, but its first displaced case
follows opcode 338. The opcode 338 region is 341 bytes against 337.
The scalar X result is copied into another XMM register before addition.

The retained source constructs the XY offset, then uses
`D3DXVec3Add(&pos, &final_pos.pos, &offset)`. This preserves the
argument read order (Y, X, rotation, script, file). The complete
position-calculation instructions now follow the retail order, including
the memory operand of the X addition. The 337-byte region begins at the
original +0x317; the following opcode 307 begins at +0x468 again.
The setup after VM allocation and the global stack slots still differ.
The new owner is 21,380 bytes. It remains incomplete, not an extent or
case-level exact pass.

The other argument order for D3DXVec3Add and an in-place vector add leave
the 341-byte case; component assignments regress the opcode 416/417
group. The three member-helper and shared-ANM-ID controls also regress
the whole dispatch. Keep the base-first SDK add rather than those
alternatives. In the normalized contiguous-case diagnostic, the weighted
difference decreases from 774.399 to 765.015 (not an Oracle metric).
The two laser-region layouts remain different; opcode 711 loses nine
bytes and changes its normalized sequence. This is an intermediate
checkpoint, with the complete function still the active target.

The incremental six-owner report `pos-retained.json` under
`.analysis/ecl-boss-focus/` has five exact controls and the incomplete
boss. The source snapshots, complete reports and per-case diagnostic
are retained there.

### Laser origin preparation and record lifetimes

The next retained intermediate source uses D3DXVec2Add/D3DXVec3Add in
702, 703 and 711, and ordinary const shooter references in all four
laser creation cases. The origin marker is an ordinary float field,
not a volatile source. The source preserves the enabled-origin test,
the original zero Z in the absolute branch, EX copy and getter order.

In the retained build, the three constructors, shooter stride
calculation, origin-marker load and EX copy match the target's
instruction sequence through the rep movsd (ignoring the still
different local slots and linked addresses). The remaining origin
branch stores are scalar, unlike the target's common packed XY store.
The weighted normalized case diagnostic decreases from 765.015 to
711.132; the previous 338 improvement and the 416/417 sequence remain.
The beam case's normalized sequence is slightly worse. Complete owner
size is 21,428, still incomplete, so these are source improvements,
not exact credit. All five related owners pass the focused strict audit.

The original line and curve record bases are EBP-0x3e8, infinite
EBP-0x408, and beam EBP-0x3e4. The current explicit union incorrectly
forces a single base, but simply replacing it with four case-local
objects grows the frame to 0xe54 and fails the reviewed EH gate.
Separate source objects alone are insufficient with the current call
graph. The next compiler investigation should compare StackPack's
escape/liveness treatment of these real parameter records, including
the allocation call and earlier volatile reads. The extra aggregate
temporary and conditional-expression forms also fail the EH gate.
Evidence and rejected source snapshots are in
`.analysis/ecl-boss-focus/laser-xy-20261205/`, with the retained
six-owner report named `retained.json`.

### Whole-vector origin assignment

The next source control removes the artificial volatile origin read in
601 and constructs a complete origin vector before adding the offset,
then clears Z on the absolute branch. This is the same semantic structure
as the analogous TH20 opcode. The relative branch uses the existing vector
addition. Both address formations stay branch-local. The 601 region now
has the original normalized instruction sequence and occupies 232 bytes
against 231; the remaining length difference is in the protect-range
store, with different stack offsets still present.

Apply the same whole-vector assignment to all four laser constructors.
This recovers packed XY writes, but still emits them separately in both
branches instead of the common retail tail. The four laser regions and
the 601 improvement reduce the weighted contiguous-case diagnostic from
711.132 to 661.281. The beam region regresses slightly in normalized
sequence, and the owner grows to 21,460 bytes. The constructor calls and
case map remain correct. No case-level metric grants exact credit.

The return-by-value helper controls were rejected: the ordinary helper
stays out of line, while forced inlining adds return-buffer copies and
fails the EH parent check. The unused old beam origin helper is removed.
The retained source and focused six-owner report are
`.analysis/ecl-boss-focus/et-on-20261205/all-vector-clean.cpp` and
`all-vector-clean.json`. All five related owners remain exact.

### Full vector origin addition and zero-Z writeback

The corresponding TH20 etOn and four laser cases use a complete vector
sum, followed by a separate zero-Z write for the enabled absolute
origin. The retained TH16 source now follows this representation:
construct the absolute origin from its two coordinates and zero Z,
add the shooter offset, then clear the destination Z. The other branch
adds the shooter offset and the enemy position. The origin marker is
not interpreted as a Z coordinate.

The 601 region shrinks from 244 to 232 bytes (target 231). Its instructions
through the branch-local packed position writes at relative offset +0xbc
have the target order and registers, excluding stack displacements,
linked addresses and branch destinations. The final BulletManager
receiver and protection-range value use exchanged integer registers.
The normalized contiguous-case signature is identical, not raw exact.

The same source shape in the four laser cases recovers packed XY writes
in both origin branches. The main difference remains that the target
shares the final XY store across the two branches. Moving a vector
return into a normal inline helper leaves a real call; force-inlining
that helper instead introduces extra return buffers and fails the
reviewed EH gate. Retain the direct branch-local assignments. The
unused scalar copy/origin helper is removed; its removal is byte-neutral
in the diagnostic. The new complete owner is 21,460 bytes, with a
661.281 weighted diagnostic (previous 711.132). The 338 and 416/417
controls remain. Some beam and movement scheduling differences still
change; do not treat the smaller diagnostic as an exact result.

Evidence: `.analysis/ecl-boss-focus/et-on-20261205/all-vector-clean.json`
and `all-vector-clean-cases.txt`, five exact controls and the incomplete
boss. The full candidate's case offsets, local frame and reviewed
compound switch still need to match.

### Actual StackPack interference of the laser records

The reduced observer in `.analysis/ecl-boss-focus/stackpack-current/`
reaches StackPacking for the actual upper ECL owner, with no tuple walk
or compiler modification. Its normal/debugger links have identical
21,460-byte complete bodies and all 373 relocation entries. The
observer records 201 elements and 30 final colors. The union is a
single 0x378-byte element (ordinal 5, vertex 200), with final frontend
offset EBP-0x3b4.

The dirty-source control was also preserved and built, rather than
discarded. It replaces the union with four independent case-local
records and removes the other retained volatile reads in the owner.
This has a 21,424-byte diagnostic PDB extent and an 0xe54-byte frame;
the strict comparison rejects the reviewed EH parent. It also
regresses the 601 and 416/417 sequences. The normal/debugger links
of this control agree in full body bytes and all 373 relocations.

At ColorStackElements entry, the actual sparse interference rows of
the four large objects each contain all four record vertices, with
40 set bits per row. The final coloring gives the four records
distinct colors. The matrix is captured before it is reclaimed;
do not interpret the post-color pool contents as a live graph.

| Record | Size | Vertex | Final EBP-relative offset |
| --- | ---: | ---: | ---: |
| beam | 0x354 | 195 | -0xdd4 |
| line | 0x358 | 196 | -0x728 |
| curve | 0x358 | 197 | -0xa80 |
| infinite | 0x378 | 198 | -0x3d0 |

The control has 199 elements and 33 colors. Removing the existing
volatile reads is not sufficient to remove these mutual conflicts.
The specific edge-creation tuple remains to be identified; the
allocator-call escape hypothesis is not yet proven. The current
source uses the union until a natural lifetime/call-context solution
is established. The original line/curve, beam and infinite slots
are not reproduced by that union.

See `dirty-control/source.diff`, `audit.json`, `events.jsonl` and
`debugger-control.json` under the observation directory. The
rejected source was restored, incrementally rebuilt and compared
in `final-audit.json`, reproducing the observed retained owner
exactly and preserving the five related strict passes. No original
compiler IR or Factory acceptance is inferred from these traces.

### Cache the firing receiver only through the shot

Opcode 601 now captures the current BulletManager for setting its
protection range and firing the shot. There is no intervening callback
between the assignment and the call. The final zero assignment still
reloads the published global after the shot, which may run callbacks.
This is an ordinary receiver lifetime, not a fabricated register use.

The new source keeps the 232-byte 601 region and the entire 21,460-byte
owner. It does not fix the remaining one-byte protection-store register
difference. In the same compilation, however, the curve's relative
origin X addition and the beam's absolute origin X addition now put
the offset load first, as the target does. Neither case has additional
instructions. Their normalized ratios improve from 0.8201/0.7910 to
0.8345/0.8507, with no other normalized case ratio or extent regression.
The weighted contiguous-case diagnostic is 633.391. The register-sensitive
beam comparison still differs in scheduling and register selection.
The focused six-owner strict audit remains five exact controls and the
incomplete boss; see `.analysis/ecl-boss-focus/protect-range-20261205/`.

The additional StackPacking phase observer in
`stack-lifetimes-20261205/pack/` used the restored union graph for its
last link, rather than the earlier four-record input. Its local-liveness
snapshot cannot locate the four-object edge creation point. The earlier
four-record interference and normal/debug body comparisons remain valid
for their captured input. Rebuild or preserve the exact object graph
before comparing the next phase observation.

### 2026-12-06: live C2 StackPack trace for the four case-local records

The preserved-volatile case-local experiment was rebuilt incrementally and
run through the real v141 `link.exe`/`c2.dll` under GDB. The owner still fails
the strict EH-parent gate (`ECL candidate Fog cleanup or double-cookie
handler differs`), so this source form is diagnostic, not a retained fix.

The target `ecl_run_over_300` StackPacking invocation registers four distinct
stack symbols:

| Symbol | StackPack vertex | Size | Initial stack offset |
| --- | ---: | ---: | ---: |
| `_beam` | 196 | `0x354` | `0xd4` |
| `_line` | 197 | `0x358` | `0x428` |
| `_curve` | 198 | `0x358` | `0x780` |
| `_infinite` | 199 | `0x378` | `0xad8` |

The initial offsets are consecutive by the preceding object's size. At
`ColorStackElements` entry, the four interference rows all contain vertices
196, 197, 198 and 199; each row has 45 set bits. Thus the four-way clique is
created before final coloring, rather than being an allocator artifact.
The pack's `global_live` sparse bitvector is empty at that point. The
`ColorStackElements` second argument is a distinct sparse bitvector with 16
entries in the compiler's `0xf430...` arena; its precise role and the exact
edge-producing tuple are still unproven.

A filtered trace scoped to the actual owner confirms one
`ComputeLocalLiveness` call and one `ComputeLiveOnDef` call. The earlier
unfiltered probe's 29 repeated hits included later StackPacking invocations
for other functions and must not be treated as 29 passes of this owner.
The function's CFG-side object has a count field of 1 at `+0x18`, but its
meaning is not yet established; do not equate it with a basic-block count.

The next investigation should decode the second `ColorStackElements`
bitvector and trace the exact `colorElemental` edge insertion for vertices
196-199 back to the corresponding tuple/liveness producer. Do not revert to
an allocator-call escape guess without that evidence.

### 2026-12-06: owner-gated trace of the retained union baseline

The preceding four-symbol trace belongs to the rejected case-local experiment,
not the current `EclScratchStorage` source. A second C2 trace now gates every
phase by both the `StackPack*` instance and the exact `tagFUNC*` for
`EnemyData::ecl_run_over_300`; it does not reuse later functions' StackPack
state.

For the current source/build:

- `StackPacking` enumerates one large local symbol, `_scratch`, at vertex 195,
  with size `0x378` (888 bytes). There are no separate `_beam`, `_line`,
  `_curve`, or `_infinite` stack symbols in this owner.
- This owner executes one `ComputeLocalLiveness` pass and one
  `ComputeLiveOnDef` pass before `ColorStackElements`.
- `ColorStackElements` receives a `tagBV*` as its second argument. The raw
  object starts with a node pointer and `0x0a`; its semantics are not yet
  decoded.
- `colorElemental` is called for `_scratch` with integer arguments `(248, 0)`
  and returns `31`. The vertex-195 row changes during this call, but its
  pointer-rich node layout is not yet decoded. Do not interpret it using the
  earlier unverified sparse-64-bit-vector reader.

This owner-gated trace supports the retained single-union scratch shape. It
proves neither the meaning of the compiler's coloring graph nor exactness of
the complete boss function.

### 2026-12-06: current linked switch and hitbox case offsets

The current incremental candidate is newer than the earlier hitbox-order
variant audits. Its main switch retains all 702 remap bytes exactly, but the
main table and trailing dispatch tables are displaced by 32 bytes relative
to the target:

| Data | Target offset | Current candidate offset |
| --- | ---: | ---: |
| Main 174-entry table | `0x4e08` (19976) | `0x4e28` (20008) |
| 702-byte remap | `0x50c0` (20672) | `0x50e0` (20704) |
| First trailing 4-entry table | `0x5380` (21376) | `0x53a0` (21408) |
| Second trailing 4-entry table | `0x5390` (21392) | `0x53b0` (21424) |

The 174 main-table case targets still differ. Opcode 712 (`HITBOX_RECT`)
selects case index 165: its target entry is at `+17700` and the current
candidate entry is at `+17729` (`+29`). The corresponding case bodies have the
same high-level argument/receiver/call sequence, but their stack slots differ.
The target prologue allocates `0x478` bytes; the current candidate allocates
`0x474`. The candidate's second trailing table ends at `+21440`, 32 bytes
past the reviewed target extent of `+21408`.

These measurements are from the current `build/reference-candidate` image,
not the earlier case-order snapshots. Keep the remap match separate from the
case-target and owner-extent mismatches; neither is evidence of exactness.

## 2026-12-06 C2 StackPack write-path follow-up

Keep this investigation scoped to `EnemyData::ecl_run_over_300`; do not treat a successful link as semantic exactness.

- Separate the compiler stages: `ComputeLocalLiveness`, `ComputeLiveOnDef`, `ColorStackElements`, and `colorElemental` are distinct operations. The interference rows are not synonymous with the local-liveness result.
- A GDB hardware-watchpoint run observed adjacency-row writes on the `colorElemental` path, returning through `ColorStackElements` and `StackPacking`. This is a provisional edge-writer location, not yet an accepted explanation of the four-object clique: that particular run reused an LTCG response/object pair older than the current source.
- Do not call the second `ColorStackElements` argument unused merely because one disassembly slice lacks a direct `[ebp+0xc]` read. It is a distinct 16-entry `tagBV*` input and may be forwarded through a stack local into `colorElemental`; decode its entries and producer before changing lifetime assumptions.
- After source edits, regenerate artifacts with the incremental `scripts/build.py` path and trace from the generated `build/reference-candidate/link.rsp`. Archived `normal.rsp` files are not authoritative for the current source revision.
- The current four-slot storage split is an experiment only. It still needs fresh C2 evidence for symbol sizes/order/offsets, the 16-entry vector's edge-producing tuple, and the strict EH-parent gate before it can be considered exact.

### 2026-12-06: restore the spell-loop key-step register lifetime

The current source had declared the spell decoder's `key_step` as `volatile`.
That was not the target behavior. The original loads the initial stack byte into
`DL`, then updates the register in the loop (`add ah, dl; add dl, 0x10`)
without writing the updated value back to the stack. Removing `volatile` from
the ordinary `u8 key_step = 7` local restores that register lifetime; the
candidate loop now has the same key-update instruction sequence.

This is a natural C++ correction, not an assembly constraint. The incremental
candidate build succeeded. Relative to the volatile build, the spell case
shrinks by 35 bytes; the main switch table moves from `+20008` to `+19992`,
and the two trailing dispatch tables move from `+21408/+21424` to
`+21392/+21408`. The 702 remap bytes remain exact. The main switch now has 27
of 174 case targets exact (the volatile build had none); `HITBOX_RECT` moves
from `+29` to `+13` relative to the target. The frame allocation is now
`0x470` versus the target's `0x478`.

The spell case itself starts at `+15015` in both images, but its target span is
265 bytes and the candidate span is 250. The register update loop now matches;
the remaining 15-byte difference is in the setup/restore around that loop.
Do not reintroduce volatility to fill this extent. The next comparison should
isolate the target's length load/test, destination base, and saved-register
restores before changing another source construct.

### 2026-12-06: restore the spell destination buffer extent

Ghidra's target stack-variable analysis identifies the spell decoder's
`local_94[32]` as the destination written by the encrypted-name loop. The source
had declared `dest[0x40]`; it is now `dest[0x20]`, with the declaration returned
to the case-local order after `name_length`, `encrypted_name`, `key`, and
`key_step`. This matches the target's 32-byte local object rather than
preserving an oversized candidate buffer.

After the incremental build, the main dispatch table is at `+19976`, the
702-byte remap at `+20672`, and the trailing tables at `+21376/+21392`—all
exactly the target offsets. The main switch still has 31/174 case targets
exact; opcode 712 (`HITBOX_RECT`) is now only `+1`. The candidate stack frame
is `0x450` versus the target's `0x478`.

The target spell block and candidate now start at `+15015`. The target block
span is 265 bytes; the candidate span is 250. The key-step register loop now
matches, but setup/restore still differs: the target uses a register length
test and restores `EDI` before the zero-length branch, while the candidate
uses a memory compare and an `EAX` length load. The target destination base is
`EBP-0x90`; the candidate StackPack slot for `_dest` is `EBP-0x30`. Ghidra also
reports an adjacent `abStack_74[96]` region whose source identity is not yet
established. Do not add padding or an invented array to force this frame; trace
the missing live object/lifetime before changing the layout again.

### 2026-12-06: owner-gated per-symbol StackPack offset trace

A corrected C2 trace now records both `colorElemental` entry arguments and its
actual return address at the `ColorStackElements` call site. The trace is
scoped to the exact `EnemyData::ecl_run_over_300` `tagFUNC*`, the matching
`StackPack*`, and the caller stack pointer; this excludes nested/reused
StackPack invocations that polluted earlier return logs.

The target owner's current C2 pass contains 121 `colorElemental` calls and
121 matching returns. The second argument is the running byte offset, while
the symbol's size is read from the symbol record. The return advances the
running offset by the aligned size when the symbol needs a stack slot, or
leaves it unchanged for a register-only symbol:

| Symbol | Incoming offset | Size | Returned offset |
| --- | ---: | ---: | ---: |
| `_key_step$1` | 0 | 1 | 4 |
| `_name_length$1` | 40 | 4 | 40 |
| `_sky` | 152 | 28 | 180 |
| `_dest` | 180 | 32 | 212 |
| `_scratch` | 212 | 888 | 1100 |

This establishes that `_name_length$1` does not advance the running offset
in this pass. It can still receive a colored spill slot later; the final
symbol record places it at `EBP-0x3dc`. Do not equate the unchanged running
offset with a guarantee that the variable has no stack storage. It also
confirms that `_dest` and `_scratch` are distinct StackPack symbols, and that
their incoming offsets are not their final EBP-relative locations. The
`ColorStackElements` function's own return value (`30`) is a separate result
and must not be confused with `colorElemental`'s per-symbol returned offset.

The target spell loop still differs in the register chosen for the initial
length load and in its spill/restore layout. The source remains on the
non-volatile `u8 key_step` and 32-byte case-local destination that produce the
matching key-update sequence and exact main dispatch/remap offsets. Further
experiments should change one lifetime/declaration property at a time and
retain the local linked-function audit; do not infer an EBP offset directly
from the StackPack running offset.

### 2026-12-06: owner-gated coloring returns and SPELL local-slot mismatch

The C2 trace now pairs each `colorElemental` entry with the return address at
`ColorStackElements+0x22c` (the call at `C2+0x1d9b73` returns at
`C2+0x1d9b78`). The return filter checks the caller's post-`ret 0xc` ESP and
`EDI == StackPack*`; without both checks, nested calls and other compiler
threads produce false pairings.

For the current committed source, the target owner makes 121 coloring calls
and all 121 return values are paired. The relevant entries are:

| Symbol | Input offset | Size | Returned offset |
| --- | ---: | ---: | ---: |
| `_key_step$1` | 0 | 1 | 4 |
| `_name_length$1` | 40 | 4 | 40 |
| `_sky` | 152 | 28 | 180 |
| `_dest` | 180 | 32 | 212 |
| `_scratch` | 212 | 888 | 1100 |

The SPELL case entry is exact (`+15015`) and the 702-byte opcode remap is
exact, but its body is 15 bytes shorter than the target before the following
case entry. Target assembly uses the 32-byte destination at `EBP-0x90`; the
current candidate uses `EBP-0x30`. Target loads `args[3]` into `EDI`, tests the
register, restores the saved `this` pointer to `EDI`, then enters the loop.
The candidate compares `[ESI+0x1c]` directly and loads the length into `EAX`.
The target also has a two-byte alignment NOP in the loop. This is a concrete
register/lifetime and local-slot mismatch, not a missing switch mapping.

An explicit `if (name_length > 0) { do { ... } while (...) }` experiment
changed instruction scheduling but did not move the following case entry or
reduce the 15-byte body-size delta. It was rejected and the committed `for`
loop restored. Likewise, function-scope `CameraSky`/`dest` placement probes
were rejected: they changed the candidate EH graph or owner extent without
matching the target. The current source is restored to `HEAD` after these
experiments; do not treat their intermediate build outputs as the baseline.


### 2026-12-06: final candidate stack offsets and SPELL buffer-size sweep

The same owner-gated C2 trace captures symbol records after coloring. For the
retained 32-byte case-local destination, the candidate's final offsets are:

| Symbol | Final candidate offset |
| --- | ---: |
| `_key_step$1` | `EBP-0x409` |
| `_name_length$1` | `EBP-0x3dc` |
| `_sky` | `EBP-0x3d0` |
| `_scratch` | `EBP-0x3b4` |
| `_dest` | `EBP-0x30` |

The original disassembly places the spell destination at `EBP-0x90`,
`key_step` at `EBP-0x449`, and the loop-bound spill at `EBP-0x41c`; the original
scratch base is `EBP-0x410`. The mismatch is therefore a real StackPack
layout/lifetime difference, not merely a missing switch-table tail.

A focused incremental sweep changed only the SPELL destination array size,
with the ordinary non-volatile `key_step` and the corrected argument order:

| `dest` size | Frame allocation | Main table / remap | Exact case entries | EH result |
| ---: | ---: | ---: | ---: | --- |
| `0x20` | `0x450` | `19976 / 20672` | 31 / 174 | reviewed EH graph passes |
| `0x40` | `0x470` | `19992 / 20688` | 27 / 174 | rejected |
| `0x48` | `0x478` | `19992 / 20688` | 27 / 174 | rejected |
| `0x80` | `0x4b0` | `20012 / 20708` | 35 / 174 | rejected |

The `0x48` trial matches the original frame size and EH node offset, but its
sized-delete saved-pointer offset is `EBP-0x440` rather than the reviewed
original `EBP-0x420`. The `0x80` trial moves `dest` to `EBP-0x90` and makes the
SPELL opcode-513 entry exact, but its frame grows to `0x4b0` and its EH offsets
are `EBP-0x478` / `EBP-0x4bc`, so it is not acceptable. Moving `CameraSky` to
function scope also removes the unique reviewed cleanup funclet. These are
rejected diagnostics, not retained source changes.

The `local_94[32]` plus `abStack_74[96]` Ghidra stack region remains an
unresolved clue: it may be a larger local storage region or multiple adjacent
objects. Do not infer its source type from the decompiler's split alone. The
32-byte version remains the retained baseline because it is the only tested
form that preserves the reviewed EH graph and current best switch mapping.

### 2026-12-06: ANM shared-tail experiments and retained helper baseline

The explicit `AnmVm *` / `anm_play_front_common` rewrite is not retained. It
was useful for exposing the target control flow, but C2 placed the common tail
after the `ANM_PLAY` setup (`+1237`) and made `ANM_PLAY_POS` branch forward;
the target places the tail at `+1053`, falls through from `ANM_PLAY_POS`, and
branches backward from `ANM_PLAY`. That rewrite also changed the reviewed EH
layout: candidate frame `0x440`, sized-delete temporary at `EBP-0x428`, and
EH-node cookie at `EBP-0x44c`, rather than the accepted candidate profile's
`EBP-0x418` / `EBP-0x45c` slots. The EH audit rejected it.

The retained source uses the ordinary `create_vm_front_at` helper for both
`ANM_PLAY_POS` and `ANM_PLAY`. In the incremental candidate, both dispatch
entries are exact: opcode 338 at `+791` and opcode 307 at `+1128`. The helper
baseline also keeps the reviewed EH3 aggregate: the 18-byte sized-delete
action uses candidate slot `EBP-0x418`; the 40-byte handler uses candidate
node offset `-0x45c`; the 44-byte FuncInfo and its two relocations match the
reviewed profile. The whole boss audit remains incomplete because the main
switch mapping still has 143/174 case-entry mismatches, not because of this
EH graph.

### 2026-12-06: reject independent laser local objects

A follow-up replaced the four-member `EclScratchStorage` overlay with four
separate case-local objects (`LaserLineInner`, `LaserInfiniteInner`,
`LaserBeamInner`, and `LaserCurveInner`). This is not a valid reconstruction
of the target's mutually exclusive temporary storage. The incremental C2
candidate allocated a `0xe54` frame instead of the retained `0x450`, moved the
main dispatch/remap from `+19976/+20672` to `+19984/+20680`, reduced exact
case entries from 31/174 to 27/174, and failed the reviewed Fog cleanup/EH
handler check. This variant was rejected; the natural C++ union overlay and
its per-case placement construction are restored. It is shared storage for
mutually exclusive objects, not padding.

### 2026-12-06: retained ECL boss baseline after ANM and laser experiments

The current `EnemyData::ecl_run_over_300` source retains the 32-byte SPELL
destination, non-volatile `key_step`, `EclScratchStorage` union, and the
`create_vm_front_at` calls for the two front-list ANM opcodes. The incremental
candidate has a `0x450` frame, main switch table at `+19976`, remap at `+20672`,
and 31/174 exact main case entries (maximum absolute displacement 35 bytes).
The SPELL entry (opcode 522) and both ANM entries (307/338) are exact; STAGE_FOG
(557) and HITBOX_RECT (712) are each one byte late. The candidate EH cleanup
and double-cookie graph matches the reviewed profile, including the expected
`-0x418` saved-pointer slot, `-0x45c` EH-node slot, 44-byte FuncInfo, and
relocations at offsets 4 and 16. The strict owner audit still reports the
function incomplete because the remaining switch case mappings are not exact.

Treat this as a measured working baseline, not a finished boss function. The
next source change should target one of the remaining case-body divergences
and preserve this switch/EH baseline; do not reintroduce the rejected expanded
ANM tail or separate laser locals.

### 2026-12-06: C2 stack packing of the ECL laser scratch records

A fresh single-threaded C2 trace was run against the current ECL boss object.
The owner-gated `StackPacking` trace captured all 122 `colorElemental`
entries and their returns. In the retained source, `_scratch` is one 888-byte
StackPack symbol, while `_dest` and `_sky` remain separate symbols. The final
stack-allocation trace gives the candidate offsets `scratch = EBP-0x3b4`,
`dest = EBP-0x30`, `sky = EBP-0x3d0`, `key_step = EBP-0x409`, and
`name_length = EBP-0x3dc`.

The target disassembly gives a more specific layout for the four laser
parameter objects. `LASER_ON` and `LASER_CU_ON` each initialize a 0x358-byte
record at `EBP-0x3e8`; `LASER_ST_ON` constructs its 0x378-byte record at
`EBP-0x408`; and `LASER_BEAM_ON` initializes its 0x354-byte record at
`EBP-0x3e4`. All four records end at `EBP-0x90`. The target therefore reuses
one high-end scratch region, with the object start determined by the record
size. This is stronger evidence than treating all four union members as if
they began at the same address.

Two source experiments were rejected. Four independent case-local laser
objects caused C2 to allocate distinct slots and grow the frame to 0xe54.
Case-local 888-byte scratch unions also remained distinct and grew the frame
to 0xeb8. A function-scope tail-buffer experiment moved the scratch symbol to
`EBP-0x3d0`, but changed the dispatch layout and EH result without fixing the
laser case span. These snapshots are retained under
`.analysis/ecl-boss-focus/stack-lifetimes-20261206/pack/`; none is accepted as
source progress.

The retained baseline remains the ordinary function-scope union. Its
`LASER_CU_ON` body is 396 bytes versus the target's 394 bytes, and its scratch
slot is not yet at the target offset. The next experiment must explain how
the original shared storage acquires the size-dependent starts while keeping
the target EH and main-switch layout. Do not use byte padding or assembly to
force the two-byte case-span difference.

### 2026-12-06: reliable C2 trace entry points for the ECL owner

The generic `OptFuncExpr` probe at C2 RVA `0xd7600` is not the right owner
filter for this ECL function: it observed 702 calls through one optimizer
call site but did not identify `ecl_run_over_300`. Do not treat that trace as
proof that the owner was processed or that no IR was generated.

The useful owner-gated route is the `StackPacking` entry at C2 RVA
`0x1dbd04`, followed by the `ColorStackElements` / `colorElemental` events
and the final stack-allocation pass at RVA `0x1dc019` (return RVA `0x1dc0df`).
Resolve these RVAs from the loaded `c2.dll` base for each run; do not use the
preferred PE base as a runtime address. The trace must gate on the exact
mangled owner name and pair each `colorElemental` entry with its return using
the caller stack and StackPack identity. The current retained traces use this
owner gate and are the source for the 122-call lifetime evidence above.

### 2026-12-07: typed union versus byte-storage A/B for the current ECL owner

A same-toolchain, same-source-tree A/B rebuild compared the committed byte
storage (`struct EclScratchStorage { alignas(4) u8 storage[...] }`) against a
natural typed union containing `LaserInfiniteInner` and its raw byte storage.
The two exact source snapshots, candidate images, maps, function lists,
receipts, and focused owner audits are retained under
`.analysis/ecl-boss-focus/stack-lifetimes-20261206/pack/union-vs-byte-storage/`.

The byte-storage build starts the owner at `0x4345a0` and emits a dynamic
8-byte stack-alignment prologue (`push ebx; mov ebx,esp; sub esp,8; and esp,-8;
...`). Its main dispatch table/remap are at owner offsets `+0x4dd4/+0x508c`;
none of the 174 case targets match the target mapping. The typed-union build
starts at `0x4345c0`, restores the ordinary EBP prologue, and uses a `0x450`
frame. Its table/remap are at `+0x4dc0/+0x5078`; 27 of 174 case targets are
exact. In both builds the 702-byte remap contents themselves are exact. The
union build restores exact entries for `ANM_PLAY` (307), `ANM_PLAY_POS` (338),
and SPELL (522), and improves the reviewed case mapping substantially over
the byte-storage control. The target table/remap are at `+0x4e08/+0x50c0` and
the target frame is `0x478`, so the typed union is a working improvement, not
an exact boss reconstruction.

The EH comparison remains incomplete and must not be hidden by the switch
improvement. The target sized-delete funclet loads its saved Fog pointer from
`EBP-0x420`, and its handler uses the node/state offsets `-0x484/-0x4`. The
byte-storage control uses `-0x414` and handler offsets `-0x468/-0x8`; the
union candidate uses `-0x40c` and `-0x45c/-0x4`. The union therefore restores
the target's ordinary prologue and much better switch targets, but its EH
slots still differ. The strict focused audit correctly remains incomplete.

The owner-gated C2 trace for the typed-union input is
`current-union-object-lifetime/events.jsonl`. It records 121 paired
`colorElemental` calls/returns. Final StackPack slots are `_scratch` (888
bytes) at `EBP-0x3d0`, `_sky` (28 bytes) at `EBP-0x58`, and `_dest` (32 bytes) at
`EBP-0x30`. These final offsets are distinct from the running offsets passed
through `colorElemental`. Do not infer the target's per-case laser object
bases directly from the union symbol's final offset.

The source change is retained in commit `bd190ce`
(`gpt-web: model ECL laser scratch as typed union`). The next experiment
should focus on one real shared local/lifetime in the laser or Fog cases and
measure its effect on the saved Fog pointer and EH node, while preserving the
27 exact switch entries and standard prologue.

### 2026-12-07: isolate ECL live-range and packed-color probes

A function-scope `laser_slot` shared by `LASER_ON`, `LASER_ST_ON`, and
`LASER_CU_ON` was tested against the typed-union baseline. The owner-gated C2
trace still had 121 paired `colorElemental` calls/returns, and its final
`_scratch`, `_sky`, `_dest`, `_key_step`, and `_name_length` slots were
unchanged. The 0x450 frame, dispatch/remap offsets, 27/174 exact entries, and
Fog EH funclets were also unchanged. The isolated source, trace, and rejection
summary are under `pack/current-shared-laser-slot-after-instr/`; the experiment
is rejected as a no-op.

A volatile function-scope `full_vm` pointer was also tested (with the packed
color rewrite described below). It increased the frame from `0x450` to
`0x454`, changed the `this` and `instr` slots, and forced an extra load of the
volatile pointer, but did not move the Fog cleanup temporary to the target's
`EBP-0x420` slot. It did not establish the target register/lifetime pattern;
its exact source, C2 trace, and build are retained under
`pack/current-volatile-full-vm/` and the source change is rejected.

The pre-existing dirty STAGE_FOG rewrite replaced `ZunColor::d3d` plus byte
fields with an `i32` and explicit shifts. It was isolated and compiled. This
made the switch table move from `+0x4dc0` to `+0x4dc8`, reduced exact case
entries from 27/174 to 18/174, and increased the maximum case displacement
from 78 to 94 bytes. Its alpha conversion also expanded to `cvtdq2pd` plus a
sign correction, while the committed `ZunColor` form emits the target-like
`cvtdq2ps` path. The int-color rewrite is rejected; its source, build, audit,
and trace are retained under `pack/current-int-color-only/`.

Clarification of the EH handler offsets: the handler loads its establisher
frame pointer from `[esp+8]` into EDX. The parent prologue links the EH
registration record at `EBP-0xc` (`lea eax,[ebp-0xc]; mov fs:[0],eax`), so EDX
is that registration-record address, not EBP. Consequently the target
handler's `[edx-0x484]` cookie access is at `EBP-0x490`, and the candidate's
`[edx-0x45c]` access is at `EBP-0x468`; both handlers' `[edx-4]` access is at
`EBP-0x10`. These are handler-frame-relative operands, not direct EBP offsets.
This also avoids conflating the target STAGE_FOG `CameraSky` object at
`EBP-0x484` with the separate handler cookie below the allocated frame.

## 2026-12-07 — correction: ECL boss is still incomplete

The exactness statement in the preceding local checkpoint was incorrect. Rebuilding the committed source at `fedca33` and rerunning the focused audit for `0x0041DCB0` gives `result=incomplete`, not `exact`. The report is `.analysis/ecl-boss-focus/stack-lifetimes-20261207/restored-head-audit.json`; the build was incremental and no full cold replay was run.

The current PDB contribution is **21,396 bytes**, 12 bytes shorter than the independently reviewed 21,408-byte target extent. The candidate prologue allocates `0x4d0` bytes, while the target allocates `0x478`. The candidate Fog cleanup loads its saved pointer from `EBP-0x470`, and its EH3 handler reads the double-cookie slot through `[edx-0x4dc]`; the original uses `EBP-0x420` and `[edx-0x484]`, respectively. The reviewed EH-parent audit therefore rejects the candidate before full owner comparison.

The source at this checkpoint uses function-scope `CameraSky sky`, function-scope `Float3 et_offset_rad`, the typed `EclScratchStorage` union, and case-local `char dest[0x80]`. These are retained reconstruction hypotheses, not an exact source lifetime solution. The earlier claimed `.analysis/ecl-boss-focus/stack-lifetimes-20261206/pack/current-tail-buffer-case-local/` acceptance artifact is absent; do not cite it as evidence.

### Laser scratch base evidence

The original line/curve, infinite and beam parameter records have bases `EBP-0x3e8`, `EBP-0x408` and `EBP-0x3e4` (line/curve share the first base). Ghidra's `FUN_00411860` decompilation shows a `0x378`-byte zero-initialization and a default speed value of `8.0f` at offset `0x2c`; the ECL case invokes it on the infinite-laser temporary. This confirms the `LaserInfiniteInner`-sized object and its constructor behavior.

The owner-gated C2 trace for the committed source is `.analysis/ecl-boss-focus/stack-lifetimes-20261207/restored-head-c2/events.jsonl`. It places `_scratch` at `EBP-0x414`, `_sky` at `EBP-0x4dc`, `_et_offset_rad` at `EBP-0x9c`, and `_dest` at `EBP-0x90`. With the existing tail offsets, the union therefore places the line/curve views at `EBP-0x3f4` and the beam view at `EBP-0x3f0`: all four views are 12 bytes below their original bases. The typed union is still the better natural-C++ model than four independent address-taken case locals, which C2's `ComputeLiveOnDef` turns into a four-node interference clique and expands the frame to `0xe54`.

Next, investigate the natural source lifetimes and declaration order that place the shared typed union 12 bytes higher and restore the Fog cleanup slot, while keeping the 21,408-byte complete owner boundary. Do not use padding, dummy locals, volatile reads, or assembly to force the layout.

## 2026-12-08 — laser/spell shared region and Fog EH slot experiments

The original instruction cases now have independently checked stack addresses.
The infinite-laser constructor receives `EBP-0x408`; line and curve records
start at `EBP-0x3e8`; the beam record starts at `EBP-0x3e4`. The spell-name
loop uses a contiguous `0x80`-byte destination beginning at `EBP-0x94` (the
Ghidra view is split between `local_94[32]` and `abStack_74[96]`). Therefore a
single scratch base at `EBP-0x408` places the spell view at offset `0x374` and
preserves the four laser bases with the existing `0x20` / `0x24` member
offsets. A `0x40` or `0x48` spell destination is not the retail extent.

A useful EH control was obtained by giving the Fog allocation result a named
case-local pointer and keeping the STAGE_FOG `CameraSky` case-local. With a
`0x48` spell destination and the ordinary `0x378` scratch union, the
incremental v141 candidate allocates the target-sized `0x478` frame and its
EH3 handler node is exactly `-0x484`. The sized-delete funclet still loads
its saved Fog pointer from `EBP-0x42c`, 12 bytes below the target
`EBP-0x420`. The corresponding C2 stack-color trace is
`.analysis/ecl-boss-focus/stack-lifetimes-20261208/fog-end-distance-first/events.jsonl`:
`_created` is at `-0x3fc`, `_sky` at `-0x3f8`, `_dest` at `-0x58` (size
`0x48`), and `_scratch` at `-0x3dc`. This is a diagnostic, not an accepted
source form: the spell and laser bases are still wrong, and the strict owner
audit remains incomplete.

Several controls were rejected:

- Declaring a separate address-taken `EclScratchStorage` in each of the four
  laser opcode arms while keeping `dest[0x80]` creates a `0xecc` frame. C2
  does not color these four case objects into one shared slot; this reproduces
the interference-clique failure and is not a valid substitute for one shared
  object.
- Extending the function-scope typed scratch union with a `spell_name[0x80]`
  view at `+0x374` gives the correct aggregate extent (`0x3f4`) and the right
  source-level aliasing model, but the tested candidate grows to `0x4ac` and
  moves the Fog saved-pointer / handler-node slots to `-0x460` / `-0x4b8`.
  Naming the Fog result does not repair those offsets while this union is
  function-scope.
- Making `CameraSky` function-scope and assigning to it in STAGE_FOG moves the
  EH slots still farther down (`-0x460` and handler node `-0x4d4`).
- A function-scope union of the Fog pointer and STAGE_FOG's first float, and
  explicit end-distance-first evaluation, did not move the hidden sized-delete
  pointer slot from `-0x42c` to `-0x420`.

The remaining problem is the natural C2 lifetime/coloring relationship
between the laser records, the `0x80` spell destination, the STAGE_FOG
`CameraSky`, and the hidden Fog allocation pointer. Do not retain any of the
rejected source forms or infer exactness from the matching frame/node pair;
the complete owner audit is still the acceptance gate.

## 2026-12-08 — boss EH/stack-slot cross-check from original Ghidra

The original `EnemyData::ecl_run_over_300` disassembly and a fresh Ghidra decompilation establish the following independent stack facts:

- The `stageFog` `CameraSky` constructor receives `ECX = EBP-0x484` (`0x422823`). Ghidra represents this 28-byte object as `local_488[7]`.
- The Fog allocation cleanup funclet at `0x48A6B0` passes the allocation pointer loaded from `EBP-0x420` to sized delete. The EH handler's first cookie read is relative to the same `EBP-0x484` frame region.
- SPELL's destination base is `EBP-0x90`; the name length is stored at `EBP-0x41C`, the encrypted-source offset at `EBP-0x420`, and the key-step byte at `EBP-0x449`. The loop forms the current destination element (`dest+i`), reads at that address plus the encrypted-source offset, and writes back to the current element.
- Ghidra splits nearby stack storage into `local_94[32]` and `abStack_74[96]`. These are decompiler stack variables, not proof that the C++ destination has either a 32-byte or 128-byte declared extent. Keep the destination's full source extent unresolved until the live ranges and all accesses are reconciled.

The `uStack_424` value in the decompilation is also passed as an output/hidden-return storage pointer to the original helpers at `0x426160`, `0x40E5C0`, and `0x46E890`. Independent decompilations show these helpers write a four-byte result through that pointer. The same stack slot is used for SPELL's encrypted-source offset. This is direct evidence that the compiler reuses one four-byte slot across mutually exclusive ANM-return, Fog-construction, and SPELL lifetimes; it is not an arbitrary padding location.

A focused C2 experiment in `.analysis/ecl-boss-focus/stack-lifetimes-20261208/et-offset-case-sky-spell80-named-fog/` reached the original scratch base `EBP-0x408` and SPELL base `EBP-0x90`, but its Fog cleanup pointer and EH node still differ (`EBP-0x470` and `EBP-0x4C0`). The next source investigation is to reproduce the original shared four-byte ANM return/out slot at `EBP-0x420` while retaining the exact 28-byte `CameraSky` object at `EBP-0x484`. Do not infer buffer extent from Ghidra's split stack-variable labels.


## 2026-12-09 — shared transient storage and direct ANM insertion

The active target remains EnemyData::ecl_run_over_300 (0x0041DCB0).
The focused C2 StackPack trace is retained at
.analysis/ecl-boss-focus/dec09-c2-stackpack/events.jsonl; it records 1,118
events for the current committed source. In that trace, the function-scope
laser scratch union is allocated at EBP-0x410 with size 0x378, and the
positioned-ANM Float3 at EBP-0x464 with size 12. The reviewed original
uses EBP-0x408 for the scratch union and EBP-0x46c for that position
object. This is a concrete eight-byte stack-coloring displacement, not a
reason to add padding.

A source-level helper refactor now separates front-list VM preparation
(returning AnmVm *) from AnmManager::insert_in_world_list_front, which
returns the AnmId directly at each opcode call site. This removes the
extra nested AnmId return layer from the positioned ANM path. The
four-byte ANM/Fog/SPELL transient is represented by a natural C++ union
(AnmId, Fog *, or encrypted-source offset), reflecting the reviewed
reuse of the same target stack slot across mutually exclusive opcode
lifetimes. The focused candidate has one Fog cleanup funclet and the
target EH handler node at EBP-0x484; its shared transient is currently at
EBP-0x434 and its frame is 0x46c, so the strict owner audit remains
incomplete (target transient EBP-0x420, frame 0x478).

Rejected variants are retained under .analysis/ecl-boss-focus/dec09-*:
per-case placement construction of the union member creates extra EH
funclets; function-scope CameraSky placement construction also adds an
extra cleanup funclet, while assignment changes the frame/EH layout in the
wrong direction. Do not infer exactness from the matching EH node alone.
The next step remains to reconcile the natural CameraSky, Fog-allocation,
and shared return-object lifetimes without changing the active function.

## 2026-12-09 — shared ANM/Fog/SPELL transient experiment

A retained working-tree experiment replaces the positioned-ANM helper's
hidden `AnmId` return with an `AnmVm*` preparation helper. The ECL caller
holds `CS_ANM_MANAGER`, inserts the prepared VM into the front list, and
stores the resulting `AnmId` in a four-byte `EclTransientStorage` union.
That union is also used for the pending Fog allocation pointer and SPELL's
encrypted-source displacement. The experiment keeps ordinary C++ object
and union lifetimes; it adds no padding or assembly.

The incremental candidate builds, but the strict owner audit remains
`incomplete`. Its complete owner is 21,236 bytes with a `0x488` frame.
The Fog cleanup funclet loads its saved pointer from `EBP-0x434`, and the
EH3 handler uses `[edx-0x494]`; the target requires `EBP-0x420` and
`[edx-0x484]`. The target owner extent is 21,408 bytes and its frame is
`0x478`. Do not treat this experiment as accepted source progress.

The owner-gated C2 trace is
`.analysis/ecl-boss-focus/dec09-c2-stackpack/events-color.jsonl`. It records
185 `colorElemental` calls and 185 paired returns for this owner, 185
StackPack elements, and 29 colors. The final StackAlloc symbol offsets are:

| Symbol | Size | Final EBP-relative offset |
| --- | ---: | ---: |
| `_transient` | 4 | `-0x408` |
| `_pos` (inlined positioned-ANM argument) | 12 | `-0x430` |
| `_rotation` | 4 | `-0x414` |
| `_sky` | 28 | `-0x3f8` |
| `_dest` | 72 | `-0x58` |
| `_scratch` | 888 | `-0x3dc` |

The running color offsets are separate from final EBP offsets. In this
pass, `_transient` advances 16 to 20, `_sky` 140 to 168, `_dest` 168 to
240, and `_scratch` 240 to 1128. The original stack evidence still calls
for the transient slot at `-0x420`, the 28-byte stage `CameraSky` at
`-0x484`, the spell destination at `-0x94` with extent `0x80`, and the
shared laser scratch base at `-0x408`. This narrows the next experiment:
reconcile the real spell/laser shared storage and the stage-Fog object's
lifetime without losing the ANM/Fog transient reuse.

## 2026-12-09 — confirmed ANM getter order and returned ID lifetime

The only active owner remains `EnemyData::ecl_run_over_300`
(`0x0041DCB0`). No other function is selected until this owner's complete
strict comparison is exact.

The target getter sequences are 3, 2, 4, 1, 0 for ANM_PLAY_POS and 1, 0
for both ANM_PLAY and ANM_PLAY_ROTATE. The arguments can consume the replay
RNG, so explicit evaluation in this order is a semantic correction, not
only a register-allocation experiment. The indexed SPELL decoder also
removes the unrelated-object pointer subtraction previously used to
force an encrypted-source displacement. These changes have individual
incremental builds and focused audits.

The retained source obtains `insert_in_world_list_front(vm).id` while
the ANM critical section is held and constructs the returned AnmId from
that integer after releasing the lock. The target loads the returned
integer before the unlock and stores it into the lookup object after
the unlock; the ordinary C++ lifetime split reproduces both instructions.
The retained worktree also uses independent ANM result objects and typed
laser scratch with a real SPELL name member. That scratch organization
and the 0x48 name extent remain hypotheses; the target's actual
`EBP-0x90` destination is known, but the declaration extent is not proven.

Measured against the preceding dirty baseline, changing only the
returned ID lifetime gave:

| Diagnostic | Before | Retained | Target |
| --- | ---: | ---: | ---: |
| Owner bytes | 21440 | 21376 | 21408 |
| Stack allocation | 0x474 | 0x478 | 0x478 |
| ANM_PLAY_POS span | 340 | 337 | 337 |
| ANM_PLAY span | 257 | 203 | 194 |
| ANM_PLAY_ROTATE span | 324 | 332 | 332 |

The normalized ROTATE instruction sequence agrees (1.0), and the
PLAY_POS and PLAY dispatch entries agree. This diagnostic masks stack
displacements and linked addresses; it is not an exactness result.
All 702 remap bytes agree; 37/702 resolved opcode
entries agree. The saved Fog allocation is still at EBP-0x43c
(target -0x420), while the double-cookie handler reads EDX-0x484
(target -0x484). The latest strict audit returns `incomplete`:
reviewed EH parent: ECL candidate Fog cleanup or double-cookie handler differs.

The explicitly shared ANM finalize label experiment is rejected: C2
placed the common tail after ANM_PLAY rather than falling through from
ANM_PLAY_POS, and changed the frame from 0x478 to 0x468. Its source and
measurements remain in `.analysis/ecl-boss-focus/dec09-anm-shared-finalize/`.

Evidence: `.analysis/ecl-boss-focus/dec09-anm-return-value-lifetime/`
contains the precise baseline and retained sources, per-case diagnostics,
build logs, and final focused audit. Continue by recovering the original
Fog saved-pointer and shared ANM return buffer slots, then the remaining
dispatch/body differences. Do not alter the strict Oracle to accept an
incorrect EH graph, or substitute filler bytes or assembly for source.


## 2026-12-09 — laser kinds and SPELL traversal checkpoint

The sole active owner remains EnemyData::ecl_run_over_300 (0x0041DCB0).

The original ECL cases 711 and 713 pass 2 and 3, respectively, to the
laser allocator. Its target jump table at 0x43184c selects the curve
and beam constructors. The original curve initializer at 0x4370a0
stores 2 at object offset 0x14, and the beam initializer at 0x43a860
stores 3 there. Commit 2a064bd restores the shared LaserKind values;
both affected initializers pass local focused strict audit. The
allocator itself remains incomplete, and its implementation was
not changed. This is an ECL dependency correction, not a new focus.

Commit e882e8f walks the encrypted source pointer while indexing the
destination. C2 emits the source displacement calculation without
source-level subtraction of unrelated pointers. The SPELL entry
matches, its span is 259 bytes (target 265), and its normalized
instruction ratio is 0.93617 (previously 229 bytes and 0.78788).
These are diagnostic comparisons, not exactness.

Retained owner: 21,424 bytes, target 21,408; frame 0x478 and EH
handler node -0x484 match. The Fog allocation pointer is at
EBP-0x43c (target -0x420). All 702 remap bytes agree, 49 of 702
resolved entries agree, and 29 unique case sequences differ under
normalization. The focused strict audit remains incomplete.

Rejected controlled experiments are preserved in .analysis/ecl-boss-focus/:
dec09-followup (ANM context/null and DIFF_F default merge),
dec09-origin-common-store and dec09-laser-xy-record (laser coordinate
common stores), dec09-followup-alternate (ANM alternate return object),
dec09-followup-spell80-layout (aggregate 0x80 spell buffer),
dec09-separate-spell80-after-pointer-walk (independent buffer plus
SET_DEATH copy trial), and dec09-set-death-copy (explicit copy loop).
The combined independent-buffer trial reaches EBP-0x90 and a
0.95035 normalized SPELL ratio, but increases the frame to 0x4b0.
The isolated separate 0x80 buffer recheck has extent 21444 and
the same 0x4b0 frame. Its saved Fog slot is -0x474. Neither variant
is retained. The actual original buffer declaration is unresolved;
do not infer it from a matching address alone.

The final retained-source incremental build, focused report, preserved
dirty source and all-case diagnostic are in
.analysis/ecl-boss-focus/dec09-followup-final/. Continue recovering
source lifetimes and dispatch/body differences. Do not alter the
strict Oracle to accept a wrong EH graph.

## 2026-12-09 — indexed spell output with source pointer traversal

The sole active owner is still `EnemyData::ecl_run_over_300`
(`0x0041DCB0`). Commit `2a064bd` restores curve/beam kind values 2/3:
the target ECL pushes those constants, and the target allocator table
at 0x43184c selects the curve/beam constructors in that order. The
focused local audits of the two initialize consumers agree; the allocator
and ECL owner remain incomplete.

Commit `e882e8f` advances the encrypted input pointer while indexing
the decoded output by the loop counter. C2 now computes the source/dest
displacement itself and produces the target loop sequence (with different
local slots and alignment), without subtracting pointers to unrelated
objects in source.

| Diagnostic | Previous | Current | Target |
| --- | ---: | ---: | ---: |
| Owner bytes | 21376 | 21424 | 21408 |
| SPELL span | 229 | 259 | 265 |
| SPELL normalized sequence ratio | 0.78788 | 0.93617 | 1.0 |
| Resolved matching opcode entries | 37 | 49 | 702 |
| Stack allocation | 0x478 | 0x478 | 0x478 |

The 702 remap bytes and EH handler displacement -0x484 agree. Fog's
hidden cleanup allocation pointer still occupies EBP-0x43c instead
of EBP-0x420. The typed laser scratch starts at EBP-0x3dc instead of
EBP-0x408; the spell destination is EBP-0x64 instead of EBP-0x90.
A matching function length alone does not establish progress or exactness.

The controlled trials under `.analysis/ecl-boss-focus/` preserve these
additional results:
- `dec09-spell-pointer-iteration`: advancing both pointers gives a
  different countdown loop; advancing only the source reproduces the
  retail indexed destination loop.
- `dec09-reconcile-spell-layout`: extending the combined scratch name
  to 0x80 matches the SPELL case's span, but grows the frame to 0x4b0.
- `dec09-separate-name-reconcile`: a separate case-local 0x80 name
  matches the destination address -0x90, but still grows the frame to
  0x4b0, moves laser scratch to -0x414 and fails EH review. Neither
  observation proves the original source array extent.
- `dec09-origin-common-store`, `dec09-laser-xy-record`,
  `dec09-alternate-common-return`, and `dec09-beam-natural-marker`:
  the common XY store, temporary Float2 copy, alternate ANM return
  and ordinary beam marker read did not improve the complete candidate.
  Their source snapshots and focused measurements remain available.

The retained checkpoint has been rebuilt incrementally and independently
audited in `.analysis/ecl-boss-focus/dec09-followup-checkpoint/`.
The owner is incomplete: the reviewed Fog cleanup or double-cookie
handler comparison fails. Next, use a fresh owner-gated C2 trace on this
specific committed decoder, and investigate why the real typed local
objects cannot be colored into the original slots. Do not add filler,
dummy locals, artificial volatile reads or assembly, or modify the
strict comparison gate.

## 2026-12-09 — independent spell lifetime, movement Z and vector coloring

The sole active function remains EnemyData::ecl_run_over_300
(0x0041DCB0). Two source commits were retained:

- `4a73a14`: remove the combined laser/spell aggregate and give the
  existing 0x48 decoded-name array a genuine case-local lifetime. This
  preserves the existing capacity, not a proof of the original capacity.
  The intermediate owner has exactly 21408 bytes, 0x478 frame, -0x484
  EH handler operand, 530/702 matching resolved opcode entries, and
  30/174 matching distinct dispatch entries. SPELL sequence ratio improves
  to 0.94286. Default opcodes repeat the same entry, so the 530 count must
  not be mistaken for a count of exact case bodies.
- `0f66646`: replace the artificial volatile Z store in MOVE_POS_3D /
  MOVE_POS_3D_REL with an ordinary float assignment. The normalized
  416/417 sequence now agrees in its entire 150-byte case, and the
  positioned ANM case returns to the target 337-byte span with improved
  normalized sequence. No other normalized case ratio regresses relative
  to the preceding committed source. The resulting complete owner is
  21392 bytes with 37/702 matching resolved entries (18/174 distinct).
  These table/size changes are a disclosed layout tradeoff, not exactness.

Both source commits have fresh incremental builds and focused audits.
The current strict audit is incomplete because Fog cleanup reads
EBP-0x43c rather than -0x420. Frame 0x478 and EH handler displacement
-0x484 agree. The full remap bytes agree. The latest report is
`.analysis/ecl-boss-focus/dec09-scope-z-final/audit.json`.

A fresh owner-gated C2 trace of 0f66646 is stored under
`.analysis/ecl-boss-focus/dec09-scope-z-trace/`. It captures 196
colorElemental calls and paired returns, one final allocation, and the
actual committed source/input hashes. The debugger and normal link
have the same owner size and first 24 prologue bytes; complete
byte equivalence of those two images was not asserted.

| Object | Candidate EBP slot | Target EBP slot |
| --- | ---: | ---: |
| Separate 0x48 spell_name | -0x58 | -0x90 |
| Typed laser scratch | -0x3dc | -0x408 |
| etOffsetRad Float3 | -0x64 | -0x448 |
| laserOffset / laserTrajectory Float3 | -0x448 | -0x448 |
| CameraSky | -0x3f8 | -0x484 |
| Fog cleanup allocation | -0x43c | -0x420 |

The -0x64 color is shared by _offset and _bezier_2. It occupies
12 bytes between the spell array and the laser scratch. This explains
the remaining 12-byte scratch gap when the separate spell array is
increased to the independently plausible 0x80 scorefile-name extent.

The controlled direct call of the existing enemy_ecl_sincosmul helper
(with no helper-body or ASM change) instead moves the radial temporary to
-0x45c, removing that high 12-byte color. Combining the direct call with
a separate 0x80 spell array gives BOTH original scratch/name bases
(-0x408/-0x90). However the frame grows to 0x4b0, the Fog pointer
becomes -0x468, and the EH handler displacement becomes -0x4bc.
The owner size is 21440 and the audit is incomplete. This is a useful
layout experiment, NOT a retained source solution. Its source and
measurements are in
`.analysis/ecl-boss-focus/dec09-vector-call-lifetime/direct-score-name.cpp`
and `direct-score-name.json`.

Other measured and rejected controls include named Fog result, case-local
position/rotation, HUD-name capacity and declaration order, CameraSky
reference/temporary/assignment, alternate ANM script/result forms,
explicit shared Float3, and direct-call/radius-local variants. All source
snapshots and focused audits are retained in the corresponding
dec09-natural-scope-controls, dec09-sky-scope-current,
dec09-alternate-argument-current, dec09-movement-z-current,
dec09-shared-vector-lifetimes and dec09-vector-call-lifetime directories
under .analysis/ecl-boss-focus. No synthetic stack padding or new ASM
was introduced. Continue the same owner; investigate the other stack
colors around the now-understood scratch/name layout without weakening
the strict EH review.

## 2026-12-09 — ordinary origin and field reads

The active owner is still EnemyData::ecl_run_over_300 (0x0041DCB0).
Commit `985dcb4` restores ordinary float-field reads of the absolute
origin marker in the line, infinite and curve laser cases. The original
instruction sequences through the EX copy now agree (apart from local
slots and linked addresses). Normalized case diagnostics improve:
702 0.67114 -> 0.74172, 703 0.64596 -> 0.71166,
711 0.67153 -> 0.74820. None of the other distinct case ratios regress.
The common packed XY store remains unresolved. The full owner grows
from 21392 to 21428 bytes, against the original 21408. This is a
source/normalized-sequence improvement with an extent tradeoff.

Commit `0d98ddf` removes two additional unnecessary volatile reads
(ANM_SELECT context and MOVE_RESET relative X). The complete linked
owner bytes are identical before and after the combined change,
SHA-256 25bed8582106b459b3f0beb7c10178cc969de3b86f676146cf60b9f3c7e8ea81.
This is a byte-preserving source cleanup, not an increase in binary
matching. Both commits were incrementally built and audited.

Fresh final audit: `.analysis/ecl-boss-focus/dec09-ordinary-origin-final/`.
The owner remains incomplete at the reviewed EH parent. The frame
0x478, handler operand -0x484 and all 702 remap bytes agree; Fog
cleanup reads EBP-0x43c rather than EBP-0x420.

### New controlled layout evidence

The fresh direct-sincosmul / separate 0x80 name trace under
`.analysis/ecl-boss-focus/dec09-true-name-stack/` starts from the
ordinary-origin checkpoint. It records 199 paired color events and
one final allocation. Both target scratch/name addresses are reached,
but the 21472-byte candidate has a 0x4b0 frame, Fog pointer -0x468
and handler operand -0x4bc. The relevant colors are:

| Object | Candidate EBP slot | Target EBP slot |
| --- | ---: | ---: |
| spell_name (0x80) | -0x90 | -0x90 |
| laser scratch (0x378) | -0x408 | -0x408 |
| CameraSky (0x1c) | -0x424 | -0x484 |
| etOffsetRad / Bezier vector | -0x494 | -0x448 (etOffsetRad) |
| laserOffset / trajectory vector | -0x474 | -0x448 |
| hidden Fog allocation | -0x468 | -0x420 |

There are also ten separate unnamed four-byte colors at -0x498
through -0x4bc. These are observed compiler slots; their individual
source lifetimes are not yet fully identified. Do not assume all of
them are AnmId return buffers. Reducing the frame by the required 56
bytes while relocating the sky object and preserving both high
scratch bases remains the central layout problem.

The joined-vector, copy-first, scalar XY and origin-reference variants
did not reproduce the common store with a better overall candidate.
The grouped ordinary-marker change was the retained control. Typed
LifeMarker reference/record/maximum variants, naming all ANM return
objects, isolated ABS result forms and the other volatile controls
were built and measured; none justified retention beyond the two
source commits above. In particular, naming all ANM return objects
moves the Fog cleanup pointer to -0x450 or -0x47c; naming only the
ABS result also moves it four bytes away from the target. The
direct-score layout and these rejected variants remain as ignored
source snapshots and focused reports in dec09-origin-vector-join,
dec09-origin-individual, dec09-life-marker-typed,
dec09-true-name-stack, dec09-named-anm-results-current,
dec09-abs-result-current and dec09-ordinary-field-access.
The next investigation should attribute the individual low unnamed
colors to actual source temporaries before proposing further changes.

## 2026-12-11 — alternate ANM receiver and interpolation checkpoint

Keep EnemyData::ecl_run_over_300 (0x0041DCB0) as the sole active
owner. Starting at c6476e9, commit 13f1f0e restores the original
receiver argument in both ANM_PLAY_ALTERNATE calls to create_vm_front.
The candidate callee does not use that argument; the retail call-site
argument is the evidence. Opcode 316 improves from normalized 0.89320
(220 bytes) to 0.91262 (219 bytes, target 212). Matching resolved
entries rise from 52 to 60 of 702, and distinct matching entries from
33 to 35 of 174, without loss of any previously matching case offset
or regression in another normalized case ratio. There are still 147
normalized matching sequences, not 147 exact cases. The owner extent
remains 21412 bytes. See dec11-alternate-receiver under the existing
ignored .analysis/ecl-boss-focus evidence directory.

Commit b3a485d expresses velocity interpolation goals directly using
ordinary conditional expressions, preserving the sentinel comparisons
and the order of ECL argument reads. The complete linked owner is
byte-identical before and after this change, SHA-256
9660a274faf3ec303dca459f06b5b9222931dcb3749bb0367e518f48556fd950.
See dec11-vel-goals-retest for both builds and hashes. This is a
byte-preserving source cleanup, not additional matching credit.

Controlled alternatives were built and measured. Explicit shared
movement state (dec11-movement-shared-state) moves the saved Fog
pointer to -0x428 but changes the frame to 0x47c and EH operand to
-0x488. The direct movement tail (dec11-curve-direct-current) improves
434 to 0.99371 but regresses 601 to 0.86364. A named ABS animation
result (dec11-abs-named-result) improves 308 but increases the extent
to 21556 and regresses the movement sequences. Ordinary beam origin
and the combined alternate-branch changes can reach the target extent
without improving the complete owner. The final dirty line-origin
components experiment (dec11-line-origin-components) also reaches
21408 bytes but shifts the Fog slot to -0x448 and regresses 702 to
0.64430. The complete experimental source and audit are retained;
the verified input source was restored and rebuilt. Do not infer
exactness from extent equality or a normalized diagnostic alone.

The fresh retained report is dec11-retained-final/audit.json. Extent
21412 versus 21408, frame 0x478, handler operand -0x484, all 702 remap
bytes equal, Fog cleanup -0x43c versus target -0x420. The focused
strict audit remains incomplete at the reviewed EH parent, and no
Factory acceptance was submitted. Further work must establish the
lifetimes of the hidden allocation/animation result slots and shared
movement-tail state rather than force stack offsets. No ASM, padding
or oracle changes were introduced by these experiments.

## 2026-12-11 — ellipse goal construction and natural timer linkage

The sole active owner remains `EnemyData::ecl_run_over_300` at
`0x0041DCB0`. Commit `8167ce3` separates the five parsed ellipse arguments
from the final two-dimensional goal objects. Constructing the goal pairs
with sentinel fallbacks, then invoking the existing `InterpFloat2::start`,
reproduces the target's fallback evaluation and nearly all of opcode 421.
The saved Fog allocation moves from EBP-0x43c to EBP-0x428 while the
0x478 frame and -0x484 handler operand remain unchanged.

The last extra load in opcode 421 came from the forced linker root for
`InterpFloat2::reset_timer`. Ghidra function context confirms its sole
original caller is the active ECL owner. Commit `842524a` gives that
unchanged body natural linkage. The 63-byte timer reset remains raw exact
in the focused audit, while opcode 421 reaches the original 780-byte span
and matching normalized instruction sequence. Commit `0fbe338` applies
the same justified linkage correction to `InterpStrange1::reset_timer`,
also independently confirmed to have the ECL owner as its only original
caller. Its 63-byte body remains raw exact, and opcode 401 retains EDX
across the reset and reaches the target 476-byte span (normalized 0.97980).
The remaining position-tail instruction differences are scheduling and
shared-tail layout, not a missing timer operation.

| Diagnostic | Starting checkpoint | Retained | Target |
|---|---:|---:|---:|
| Owner bytes | 21412 | 21412 | 21408 |
| Frame | 0x478 | 0x478 | 0x478 |
| Fog saved slot | -0x43c | -0x428 | -0x420 |
| Handler operand | -0x484 | -0x484 | -0x484 |
| Matching resolved dispatch entries | 60/702 | 54/702 | 702/702 |
| Distinct matching dispatch entries | 35/174 | 34/174 | 174/174 |
| Normalized matching case sequences | 147 | 148 | 174 |

All remap bytes still match. The dispatch-offset tradeoff is disclosed;
no other normalized case ratio regresses relative to the starting source.
Opcode 702 improves from 0.74172 to 0.75497. The final focused audit of the
wrapper, active owner and the two directly affected timer resets reports
three exact controls and the incomplete ECL owner. See
`.analysis/ecl-boss-focus/dec11-ellipse-and-position-final/`. No Factory
acceptance has been submitted.

Controlled source variants are retained in the corresponding dec11
analysis directories. The explicit shared ANM tail altered the frame;
member-id assignment and a named Fog allocation result did not improve
the owner. The direct curve tail moved Fog back to -0x43c. The direct
position goal/mode construction changed a laser case without improving
the position case. Removing the active owner's forced linker root alone
left the case diagnostics unchanged. These source trials were measured
and rejected, not left in the worktree. The next unresolved structural
lead remains the actual hidden ANM-return, spell-name and laser-object
lifetimes; continue to use the original call graph where it explains
register preservation, and do not alter the strict gate to fit a
candidate or manufacture a frame with filler.

## 2026-12-11 — context-reset receiver and case-local source

Keep `EnemyData::ecl_run_over_300` (`0x0041DCB0`) as the sole active
owner. The original `SptInf::reset_run_context` has four callers, including
this ECL owner. Its complete 196-byte body preserves ECX. The forced
linker root prevented the ECL caller from exploiting that register lifetime.
Commit `e16438d` retains the unchanged body through natural linkage.
Opcode 802 (`bossesInterrupt`) loses the extra ECX reload, matches the
original 140-byte span, and reaches normalized 1.0. The apparent regression
for opcode 341 is only a trailing compiler alignment NOP after `ret`.
The focused before/after audit covers all four original callers and the
reset owner: the three locally exact controls remain exact, and the two
incomplete owners remain incomplete. See
`.analysis/ecl-boss-focus/dec11-context-reset-link/`.

Commit `a148d77` scopes the positioned animation vector and rotation to the
only case that uses them and expresses the speed-interpolation sentinel
fallbacks directly. The complete linked ECL owner is byte-identical before
and after this source change, with SHA-256
`7a8ed303430622e9b9d3bada26dad74875d11af405d1de526a455a9eb1c0c52c`.
See `dec11-scoped-position-speed` for both builds and hashes. This is a
natural source cleanup, not matching credit.

The new controlled name-capacity and vector-call trials confirm that a
0x40-byte name array can place the Fog allocation at -0x420, but shrinks
the frame to 0x470 and moves the handler operand to -0x47c. The 0x80-byte
array with the direct radial-offset call gives the original spell-name
and laser-scratch bases (-0x90 and -0x408), but grows the frame to 0x4b0.
Neither capacity is established by this evidence alone. See
`dec11-spell-vector-stack`. The laser pair-construction trials can move
Fog to -0x41c, but regress several complete case sequences. The alternate
animation result, life-marker, curve-tail, ordinary-field and getter-linkage
experiments likewise did not justify further retained source changes.
The complete experimental source, build and measurement files are under
`.analysis/ecl-boss-focus/dec11-*`; the source of every rejected trial was
restored. Do not confuse a matching isolated stack slot with a matching
exception graph.

The retained build and focused report are in
`.analysis/ecl-boss-focus/dec11-context-and-scoped-final/`. The owner is
21412 bytes (target 21408); the frame 0x478 and handler operand -0x484
match, the Fog saved slot is -0x428 (target -0x420), all 702 remap bytes
match, and 54 resolved entries (34 distinct case starts) agree. The
focused eight-owner audit reports six locally exact related controls and
two incomplete owners, including the active owner. No Factory acceptance
was submitted. Continue investigating actual temporary lifetimes and
shared stack colors; do not switch owners or weaken the strict gate.

## 2026-12-11 — typed laser origin and interpolation mode order

Keep `EnemyData::ecl_run_over_300` (`0x0041DCB0`) as the only active
owner. Commit `2794a43` constructs the line-laser origin as an ordinary
`Float3` with its original zero Z coordinate for the absolute-origin
path, then copies it into the parameter record. This removes the
intermediate three-dimensional addition followed by a Z overwrite.
Opcode 702 shrinks from 455 to 447 bytes (target 441) and its
normalized diagnostic improves from 0.75497 to 0.76000. Opcode 703
also improves from 0.71166 to 0.72393. Opcode 802 retains its normalized
operation sequence when automatic loop-alignment NOPs are omitted;
its measured span grows by two bytes. This is a diagnostic tradeoff,
not an exact case claim.

Commit `b31788a` reads the position interpolation mode, clears the
per-axis flag, and writes the mode in the order observed in the target.
It also uses the named `INTERP_STRANGE_PER_AXIS` mask in the curve case.
The curve-laser normalized sequence improves from 0.74820 to 0.76259;
no case ratio decreases relative to `2794a43`.

The final incremental build and affected-owner audit are preserved in
`.analysis/ecl-boss-focus/dec11-line-and-mode-final/`. The owner has
21404 bytes versus 21408, frame 0x478, Fog slot -0x428 (target -0x420),
handler operand -0x484, and identical 702-byte remap. 54/702 resolved
entries agree, representing 34/174 distinct entries. 148 case
instruction sequences agree under diagnostic normalization. Six related
owners remain locally exact; the active owner is still incomplete at
the reviewed EH parent. No acceptance receipt was submitted.

New controlled evidence: moving the laser parameter objects into four
force-inlined source helpers still forms the address-taken interference
clique, with frame 0xe7c (`dec11-inline-laser-lifetimes`). Unwrapping the
ANM front-creation helper into its public callee did not improve the
active owner and lost that callee's local strict match
(`dec11-front-return-lifetime`). The ANM conditional-result, typed
common-tail, movement early-return, difficulty default and ordinary
field-write controls did not justify retention. Their source snapshots
and measurements remain in the corresponding ignored dec11 directories.

A useful but rejected layout control is `dec11-laser-other-origin/beam.cpp`:
the typed beam-origin vector yields 21408 bytes and 575/702 resolved
entries (77/174 distinct), but the beam case itself regresses from
0.76336 to 0.50769 and opcode 416 changes. The Fog slot remains -0x428.
Do not retain this solely for its matching extent or inflated dispatch
count. The subsequent typed XY variants in `dec11-beam-xy-pair` also
fail to improve the beam body. The original common XY store and the
shared ANM return/Fog lifetime are still the main structural issues.
No new ASM, padding or oracle modification was introduced.

## 2026-12-11 — typed Fog fields and explicit-return control

The sole active owner is `EnemyData::ecl_run_over_300` (`0x0041DCB0`).
Commits `8643d47` and `4cf4e53` recover the actual `Fog *` and
`ZunAngle` members of `EnemyFog`, removing the corresponding casts at
creation, deletion, and wave-angle accesses. The complete ECL owner is
byte-identical to the line-and-mode checkpoint, SHA-256
`300a1f4125dfa008c1434f6abca6b5c1ccc6fdd0545899d4947b38b42eef0df4`.
The directly affected constructors, destructor and fog update still
pass their local strict comparisons. This is source type recovery, not
additional matching credit.

The explicit-output-pointer ANM API experiment was built and audited.
It does reduce the owner frame, but to the wrong 0x464 value, with
21436 bytes, only 13 matching resolved dispatch entries, and Fog at
-0x428. The previously locally exact `create_vm_front` and
`ecl_anm_set_sprite` fail their strict comparisons. This is evidence
against replacing the existing C++ class return with an explicit
output parameter merely to coalesce temporary slots. The experimental
source and audits remain in `dec11-explicit-front-output-object` and
`dec11-fog-delete-lifetime`; the natural class-return API was restored.
The follow-up recovery call timed out at the client, but the live
worktree and final incremental build were independently verified.
Other measured controls (ANM assignment helper, receiver arguments,
ordinary angle goals, string-copy lifetimes and beam components) did
not improve the retained owner as a whole.

Final report: `.analysis/ecl-boss-focus/dec11-typed-fog-final/audit.json`.
Six related local strict controls are exact; the main owner remains
incomplete at the reviewed EH parent. Extent 21404 versus 21408, frame
0x478, handler operand -0x484, Fog slot -0x428 versus -0x420. All 702
remap bytes agree; 54 resolved entries and 34 distinct starts agree.
There are 148 matching normalized case sequences, not 148 exact cases.
No Factory acceptance has been submitted. The next structural problem
remains coalescing genuine class-return temporaries and reproducing the
shared positioned-ANM tail while retaining natural source and the
complete target frame. Do not change the Oracle or switch owners.

## 2026-12-11 — typed spell life flag checkpoint

Commit `1d91914` recovers the named bitfields of the life flag word at
`EnemyLife+0x18`, removing the separate ECL-only cast for SPELL_MODE.
The complete ECL owner remains byte-identical to the typed Fog checkpoint
(SHA-256 `300a1f4125dfa008c1434f6abca6b5c1ccc6fdd0545899d4947b38b42eef0df4`).
Using the bitfield directly for SPELL activation too is semantically
natural, but the measured variant moves the current-life load before the
flag write, unlike the original. The existing volatile write remains
unresolved; the candidate bitfield variant and focused audit are retained
under `dec11-life-flag-union/` rather than claimed as a matching advance.

The separate goal and in-place fallback trials in
`dec11-speed-goal-distinct-lifetime/` did not improve opcode 445 or the
complete owner. The explicit typed ANM output API trial coalesced several
return objects, but changed the frame to 0x464 and lost the local strict
matches of 0x426160 and 0x423260. The combined scoped-Fog experiment was
also measured; all those changes were restored and the two related
strict matches reverified. See `dec11-explicit-front-output-object/`,
`dec11-fog-delete-lifetime/`, and `dec11-output-api-rollback/`.

The retained incremental report `dec11-life-flags-final/audit.json`
checks the active owner and nine affected/directly related controls:
eight are locally exact and two remain incomplete. The active owner
is still 21404 bytes versus 21408, frame 0x478, saved Fog slot -0x428
versus -0x420, handler -0x484, 54/702 resolved and 34/174 distinct
matching dispatch entries, and 148 normalized matching case sequences.
No new matching credit or Factory acceptance is claimed for this
byte-preserving type correction. Continue the original function.

## 2026-12-11 — typed flag members and ANM copy semantics

`7f86a77` moves the spell text-placement bitfield into Spellcard;
`599035e` exposes the existing EnemyFlagsLow layout as a member of
EnemyData. These replace the dispatcher's unrelated-pointer casts without
changing the 21404 linked owner bytes. The related strict controls retain
their local exact results. The earlier life-flag checkpoint `1d91914`
already establishes the same byte-preserving result for SPELL_MODE.

A user-defined AnmId copy assignment preserves the six checked ANM
controls but changes the scheduling of several ECL cases without fixing
Fog. A user-defined copy constructor changes the by-value call behavior,
loses the strict matches of 0x423260 and 0x46f2e0, increases the active
owner to 21516 bytes, and changes the frame to 0x470. Both trials are
rejected; the original class definition and six exact controls were
restored and rebuilt. See `dec11-anmid-copy-semantics/` under the ECL
analysis directory. The positioned front-list helper value/branch
variants and angle-result expression variants likewise do not improve
the complete owner. Preserve their measurements in
`dec11-front-position-value-forms/` and `dec11-angle-result-expression/`.

The final focused audit in `dec11-typed-enemy-flags-final/` reports fifteen
locally exact related controls and the incomplete active ECL owner. Its
SHA-256 remains `300a1f4125dfa008c1434f6abca6b5c1ccc6fdd0545899d4947b38b42eef0df4`.
The next structural task remains reproducing the compiler's original
shared return-object and stack lifetimes, rather than adding arbitrary
local storage. The 26 differing normalized case sequences and the
reviewed EH graph still prevent exactness. No Factory receipt was submitted.

## 2026-12-11 — local curve interpolation and read-only sky goal

The active owner remains `EnemyData::ecl_run_over_300` (0x0041DCB0).
Commit `d1c6295` expresses the non-null, read-only `CameraSky` goal as
`const CameraSky &`. Original function context confirms that the only
callers of `StageInner::set_sky_interp` are this owner and `run_std`;
the function only reads the goal. Its complete 191-byte local strict
comparison is unchanged, and the ECL owner is byte-identical to the
preceding checkpoint. The `run_std` audit remains incomplete because
one linked field lacks an independent binding.

Commit `34cfc0a` removes the explicit movement-finalizer label and four
function-scope temporaries, restores the two mode getter / per-axis
flag / mode-store sequences, and resolves the curve position member
only when it is needed. C2 merges the ordinary case tails. Opcode 434
now differs by just the EDX reload within its contiguous diagnostic
span; opcode 556 now uses the original ECX source cursor in the
inlined string-copy loop, differing only in automatic alignment NOP
encoding and layout. The original source of 556 was not changed.

| Diagnostic | Before | Retained | Target |
|---|---:|---:|---:|
| Owner extent | 21404 | 21420 | 21408 |
| Frame | 0x478 | 0x478 | 0x478 |
| Fog saved slot | -0x428 | -0x428 | -0x420 |
| Handler operand | -0x484 | -0x484 | -0x484 |
| Resolved matching entries | 54/702 | 37/702 | 702/702 |
| Normalized case 434 | 0.96154 | 0.99371 | 1 |
| Normalized case 556 | 0.33333 | 0.88889 | 1 |
| Normalized case 702 | 0.76000 | 0.78667 | 1 |
| Normalized case 711 | 0.76259 | 0.74820 | 1 |

This is a source-structure and instruction-sequence improvement with a
layout tradeoff, not an exactness claim. All 702 remap bytes agree;
148/174 normalized case sequences and 18/174 distinct starts agree.
The retained incremental build, SHA-256, diagnostics and 11-owner audit
are in `.analysis/ecl-boss-focus/dec11-curve-and-sky-final/`. Eight related
controls are locally exact, and the ECL owner, `run_std`, and laser
allocator remain incomplete. No acceptance receipt was submitted.

Rejected controls remain under `dec11-laser-allocator-common-site`,
`dec11-readonly-laser-parameters`, `dec11-sky-natural-link`,
`dec11-infinite-ctor-natural`, `dec11-member-interp-tail`,
`dec11-direct-curve-member-lifetime`, `dec11-direct-curve-origin-followup`,
and `dec11-curve-receiver-scope`. Making the allocator and virtual
initializers read-only does not remove the four independent objects'
interference clique: the frame still grows to 0xe7c. Reusing an explicit
common allocator call also regresses the case bodies. Moving the curve
position receiver to after the second mode getter loses the recovered
ECX string-copy loop. All these variants were restored. Continue the
same owner, with the original shared return and scratch lifetimes as
the primary structural problem. Do not weaken the strict gate or add
filler to force the frame or case offsets.

## 2026-12-11 — typed operands and current ANM return colors

The active owner remains `EnemyData::ecl_run_over_300` at 0x0041DCB0.
Commit `9f9df87` removes the transform-field macro and accesses the
selected `BulletEx` through a reference. The separately indexed `c`
field is retained: rewriting it through the reference changes the
original address calculation and the surrounding case layout.
Commit `5d82b22` exposes the inline instruction string operand as a
read-only character pointer and makes the stored transform subroutine
name const-correct. The directly affected `0x413860` and `0x41aa70`
consumers pass their focused strict comparisons.

The complete linked ECL owner is unchanged by both commits. The
owner-gated C2 trace in
`.analysis/ecl-boss-focus/dec11-current-curve-stackpack/` recorded 202
paired color calls, 202 elements and 29 colors. Its debugger-linked
owner and the final ordinary incremental owner both hash to
`258d225d5469bdb9b524d9a6a0370815d6a02054376d587b14a9e5ce4903b974`.
The trace therefore describes the retained owner, not an older
experimental binary.

| Candidate slot | Observed use | Original slot |
|---|---|---|
| -0x464 | 338 front-list insertion result | -0x420 |
| -0x468 | 307 front-list insertion result | -0x420 (shared tail) |
| -0x46c | 314 animation creation result | -0x420 |
| -0x470 | 308 absolute animation result | -0x40c |
| -0x474 | 315 front-list insertion result | -0x420 |
| -0x478 | 306 main animation result | -0x420 |
| -0x47c | 318 reset animation result | -0x420 |
| -0x480 | 313 selected animation result | -0x420 |
| -0x484 | 316 nonnegative alternate result | -0x420 |
| -0x428 | Six co-colored four-byte temporaries, including 316 negative branch and Fog cleanup | -0x420 |
| -0x418 | 339 named animation result | -0x414 |
| -0x3f8 | CameraSky | -0x484 |
| -0x3dc | Laser scratch union base | -0x408 |
| -0x58 | SPELL name destination | -0x90 |

The nine unique anonymous return slots each advance the running color
offset by four bytes; the six co-colored elements at -0x428 only
advance it once. This is a measured stack allocation distinction, not
an inference that every anonymous symbol represents an ANM result.
The subsequent direct case-local named-result, const-reference and
member-id experiments (`dec11-case-local-anm-copy-result`) change
this allocation but enlarge the frame to 0x47c or regress case
instructions. The explicit output API remains rejected. The next
structural investigation must explain why the first nine return
objects cannot share a color while the six other temporaries can,
without changing the already-matching return ABI or inventing storage.

The other sky-temporary, alternate-script, positioned-effect helper,
shooter constructor, and constructed-record-reference experiments
are preserved in their dec11 analysis directories. None justified
retention. The final incremental nine-owner audit in
`.analysis/ecl-boss-focus/dec11-typed-operands-and-stackpack-final/`
reports eight locally exact related controls and the incomplete active
owner. Extent 21420/21408, frame 0x478, Fog -0x428/-0x420, handler
-0x484, remap 702/702, resolved entries 37/702, normalized sequences
148/174. No new binary matching credit or Factory acceptance is claimed.

## 2026-12-11 — typed difficulty and interpolation modes

`4b2f875` replaces the difficulty argument macros with typed C++
expressions in the two affected opcode arms, preserving argument order.
Choosing the argument index first instead changes the compiled case
bodies. `d886c86` retains the actual `InterpMode` type throughout the
six remaining interpolation mode lifetimes. Both commits preserve the
complete owner hash from the preceding checkpoint.

The `dec11-posvel-mode-bitfield` and `dec11-posvel-reset-order` controls
model the four low motion bits as a real bitfield. Replacing the existing
volatile reset access lets the optimizer move the absolute velocity Z
store after both mode clears. The ordinary vector-copy, reference,
constructor and component-store variants do not restore the target order.
The header and all rejected source variants have been restored. This is
not evidence that the retail mode field was necessarily volatile.

Final affected-owner evidence: `.analysis/ecl-boss-focus/dec11-typed-modes-final/`.
The owner is 21420 bytes, frame 0x478, Fog slot -0x428, handler -0x484;
37/702 resolved dispatch entries and 148/174 normalized sequences match.
Eight directly related controls remain locally exact; the selected owner
is incomplete. Continue investigating the distinct ANM return colors and
Fog/CameraSky lifetimes rather than repeating the rejected bitfield or
index-first variants. No Factory acceptance has been claimed.

## 2026-12-11 — return interference and retail-sized spell buffer

The owner remains `EnemyData::ecl_run_over_300` (0x0041DCB0). The
owner-gated C2 observations in `dec11-return-color-interference/` are
from the preceding 9c55226 source, not the new buffer-size checkpoint.
The corrected trace filters on both the StackPack and tagFUNC identities
and captures 202 elements at each of the three phase entries. The initial
and pre-ComputeLiveOnDef interference rows are empty. At ColorStackElements
entry, vertices 27, 28, 152 through 161, 199, 200 and 201 all contain each
of the other vertices in this selected set. These are the named and
anonymous ANM return objects, CameraSky, spell buffer and laser scratch.
The anonymous return rows contain 37–39 bits, the sky row 38, the spell
buffer row 43 and the scratch row 174. ComputeLiveOnDef therefore creates
the mutual interference before final color selection. Do not equate this
observation with proof of the upstream escape-analysis cause. The earlier
ungated samples and failed second-argument decoder are excluded evidence.

`131d813` restores the SPELL destination to 0x80 and uses the typed string
operand accessor. Its original destination begins at EBP-0x90, exactly
0x80 bytes below the GS cookie at -0x10; no other case accesses the
intervening range, and the pinned reference uses the same capacity.
The scorefile name array also has this extent. These facts support the
capacity reconstruction, although the original declaration is not present.
The previous 0x48 array reduced the candidate frame by compensating for
other excess temporary storage. Retain the source-level buffer capacity
rather than undersizing it to make the frame appear close.

`45b0218` removes the radial offset function-pointer wrapper and calls the
existing per-object-file helper directly. Its locally strict body remains
exact; no new assembly or padding was introduced. The four laser object
bases now agree with the target, as does the SPELL name destination.

| Object or diagnostic | Prior | Retained | Target |
|---|---:|---:|---:|
| SPELL name | -0x58 | -0x90 | -0x90 |
| Infinite laser | -0x3dc | -0x408 | -0x408 |
| Line / curve | -0x3bc | -0x3e8 | -0x3e8 |
| Beam | -0x3b8 | -0x3e4 | -0x3e4 |
| CameraSky | -0x3f8 | -0x424 | -0x484 |
| Fog cleanup | -0x428 | -0x454 | -0x420 |
| Handler operand | -0x484 | -0x4bc | -0x484 |
| Frame | 0x478 | 0x4b0 | 0x478 |
| Extent | 21420 | 21452 | 21408 |

The retained change trades overall frame/extent closeness for a natural
source capacity and five correct object bases. It is not a complete-body
matching improvement: 147/174 normalized sequences and 37/702 resolved
entries match, versus 148/174 and 37/702 before. The focused nine-owner
comparison in `dec11-buffer-and-return-colors-final/` reports eight
locally exact controls and the incomplete active owner. The earlier
smaller-frame checkpoint remains in Git. No acceptance is claimed.
Continue with the distinct return-object interference; do not compensate
for it by reducing the name capacity or adding artificial storage.

## 2026-12-11 — typed laser record references and ANM argument controls

The four laser arms now name the active record after its placement
construction. They retain the same shared storage and field accesses, rather
than using the placement-new return pointer as a second object identity.
The latter trial regresses the infinite-laser body (500 to 415 bytes against
480, normalized ratio 0.33129), so it is not retained. The named member
references preserve all four case lengths and normalized instruction sequences,
the 21452-byte owner, 0x4b0 frame, 702 remap bytes and 37 resolved entries.
The normalized score change in SET_DEATH is only the commuted base/index of
`[ecx + edi + 0x44d7]`, with the same address and instruction length.
The focused audit in `dec11-web-takeover/alias-params-audit.json` reports
nine locally exact related controls and the incomplete ECL owner.

The inherited zero/integer third-argument experiment is preserved under
`dec11-unused-front-argument-global/` and `dec11-web-takeover/`. The null
argument control loses the previously matching 0x423260 caller. Restore
its original caller value, not an invented zero. The direct-member-body
experiment for 0x426160 also loses one byte (stack allocation 0xc instead
of 0x10), so the forceinline helper is restored. A named receiver in
ANM_PLAY_ABS produces a different register allocation and is not retained.
No new exact owner or Factory acceptance is claimed.

## 2026-12-11 — common infinite-laser origin writeback

Use the selected shooter reference for the parameter copy in all three
applicable arms. For infinite laser creation (703), select the real Float3
position from the absolute or relative origin and assign it to the active
record once after the branch. The previous two writes and explicit zeroing
obscured that common destination. This is an ordinary typed vector local,
not padding or an artificial stack-slot control.

The retained build reduces the owner from 21452 to 21440 bytes (target
21408). The 703 span falls from 500 to 492 bytes (target 480); normalized
similarity rises from 0.71166 to 0.75309. Opcode 711 improves from 0.74820
to 0.76259. The normalized sequences and spans of 710 and 802 now agree
with their originals. Opcode 341's score decreases to 0.96 only because
of a compiler-generated three-byte alignment NOP after its return.
There are 148/174 matching normalized sequences and 37/702 resolved
entries, with all remap bytes matching. Frame 0x4b0, Fog cleanup -0x454,
and handler operand -0x4bc remain unresolved.

The focused fifteen-owner audit in `dec11-web-takeover/infinite-retained-audit.json`
reports fourteen locally exact related owners and one incomplete owner
(0x41dcb0). The matching 317-byte sprite caller (0x423260) now uses the
actual AnmId reference and intangible bitfield (`93703f5`). Its change
does not alter the ECL diagnostics. A named ANM return in opcode 308
improves its own normalized sequence but grows the overall frame by four
bytes, so that experiment is rejected. PosVel::step operand reversals
still canonicalize to the same 696/700-byte result. Preserve the
rejected source controls and reports in the ignored takeover directory.
No new fully exact owner or Factory acceptance is claimed.

## 2026-12-11 — lower ECL floating comparisons

The ordinary comparisons in `EclRunContext::ecl_run` express the ordered
floating equality and unordered-or-unequal comparison seen in the target,
rather than the SSE comparison intrinsics that produced packed mask results.
Named real sin/cos results also remove the old volatile sine temporary.
The normalized sequence scores of 60 and 62 rise from 0.62338 to 0.77922;
80 reaches 0.95455 and its 89-byte target span. Opcode 79 grows by three
bytes and its score falls slightly. The aggregate case diagnostic rises
from 60.57314 to 61.15561 across 67 dispatch groups, but the lower owner
shrinks from 6958 to 6942 bytes (target 7046). This is source recovery,
not an exact extent improvement. The upper owner retains all its case
scores, spans, frame and entry offsets. The focused 27-owner audit reports
23 exact and four incomplete. See the retained measurements under
`dec11-web-round3/lower-best-*`; no exact owner is newly closed.

## 2026-12-11 — recover separate lower-interpreter float result paths

The SET and SETF arms now store and convert the actual `EclStackItem` word
(`ed7af06`); both interpreters retain their preceding diagnostic results.
The target's multiply/divide and sine paths have distinct result stores.
Keep their computed floating word and tag write explicit, with the two
real stack cursor advances. Combining them with the scalar push helper
again merges the separate paths. The retained lower owner grows from
6942 to 7010 bytes (target 7046). Of the 67 normalized contiguous dispatch
spans, 33 now agree instead of 28; all 94 remap bytes agree. Opcode 55
occupies the original 172 bytes, and opcode 79 occupies the original 119
bytes with score 0.96296 (previously 89 bytes and 0.73469). Opcode 73
has a longer shared-tail span and a lower diagnostic score. These are
layout diagnostics, not strict matches. The upper ECL case diagnostics
are unchanged. The 27-owner incremental audit remains 23 exact and four
incomplete (`dec11-web-round4/word-retained-audit.json`). The separate
rotation, resource-loader, and upper laser XY controls are archived in
that directory; none justified retention.

## 2026-12-12 — shared tail across upper ECL opcodes

`diffF` (536) is not missing its Easy assignment. Its nested table's
Easy entry points into the candidate `angleToPlayer` (623) tail, at the
`push 0` before `get_float_arg_ptr`. The target's Easy entry is
`0x004207F3`, inside 536; the corresponding writeback in 623 starts at
`0x00422638`. Both target paths use `EBP-0x420`, so a matching stack slot
alone does not explain the candidate's shared tail. It accounts for the
missing 26 bytes in 536's contiguous span (163 versus 189); those bytes
still execute from the shared block. Changing the Easy arm to `return 0`
was neutral. Reusing the Y delta for the angle or binding the output to a
reference did not separate the tail. A four-operand record changed branch
alignment (65 rather than 52 matching main-table entries), but kept the
shared tail and regressed several normalized cases, including 338 and 601.
Track the live result across the destination getter instead of changing
which difficulties select a given operand.

In the original 308 and 339, `push ecx` after `get_int_arg(1)` does not
prove that the third front-creation argument is a context pointer. The
172-byte exact getter `0x00473C90` overwrites ECX: the immediate and
nonnegative-local paths leave the operand index there, the stack path
uses it for the decoded value, and the global path tail-calls with a
new receiver. The 224-byte creation owner `0x00426160` does not read its
third explicit argument and returns with `ret 0x10`. Capturing a real
context pointer for 339 instead made the candidate hold it in ESI and
grew the arm from 148 to 164 bytes. Neither that change nor the 308
receiver/copy forms was retained.

The line-laser XY controls preserve the real position calculation, but
neither member stores nor the paired copy reproduce the original shared
pack after the Z store. The ordinary beam condition and both line trials
also change neighboring case schedules. Keep the retained laser source.
The compared source variants, full case diagnostics and build logs are in
`.analysis/ecl-boss-focus/dec12-sol-upper/`.

Commit `483b974` uses the existing intangible and active-spell bitfields
in `flagSet` and `spellEnd`. It preserves the case diagnostics: owner
21424/21408, frame 0x4b0/0x478, saved Fog slot -0x454/-0x420, all 702
remap bytes and 52 matching resolved entries. The 13-owner incremental
audit (`typed-visibility-audit.json`) retains ten exact and three
incomplete results. The upper owner remains incomplete at EH validation.

## 2026-12-12 — stack slots and the original EH comparison

The EH review now requires the original Fog allocation and cookie
displacements on both sides (`d0abff4`). The old candidate-only values
`-0x424/-0x47c` described a December 7 experiment; they would reject
a correctly rebuilt `-0x420/-0x484` handler. The focused mutation test
accepts the original displacements in a linked test fixture and rejects
the old values and malformed state, size and call operands. The ordinary
source still emits the wrong displacements; the overlay is test-only.

In 306, 313, 316 and 318, the stack-return convention can reuse one
real `AnmId` slot. Explicit placement construction in the same slot
replaces five distinct call-result sites with `EBP-0x448` and shrinks
the frame from `0x4b0` to `0x4a0`, but adds five placement cleanup
states. Assigning into a shared local instead leaves the hidden return
temporaries separate. A typed placement control with no matching
placement delete keeps one EH state, but still misplaces the Fog and
stage-sky locals and grows the body. Extending it to the three play
arms reaches `0x49c`, not the target `0x478`. None of the placement
source is retained. Trace how the real result lifetimes reach C2's
interference graph; do not turn these controls into a new allocation API.

The original `etOn` call leaves protection-range bits in ECX on entry
to `shoot_bullets`. Both laser callers also omit the receiver, but the
exact `Bullet::run_ex` caller explicitly loads ECX from the global
manager. Keep the current member signature until the call-site-specific
LTCG difference is understood. Repeating the global access in `etOn`
did not recover the original register schedule.

The restored build reproduces the retained raw `.text` and `.reloc`
sections and upper case report. The 19-owner local comparison reports
15 exact and four incomplete, including the unchanged upper interpreter
and laser allocator. See `.analysis/ecl-boss-focus/dec12-sol-eh-layout/`
for the verified build and the rejected source and branch comparisons.

## 2026-12-12 — front-list VM completion and dispatcher layout

Commit `0c7369f` splits front-list VM completion from position setup.
The target's ordinary ANM play case (307) writes rotation in each
position arm before it jumps into the positioned play case (338) at
`0x0041E0CD`, where the Z store and first VM run begin. Keeping the
rotation write with each position arm and inlining the common locked
completion reduces the linked owner from 21424 to the target's 21408
bytes. Both table offsets now agree (19976 and 20672). The remap is
unchanged and 75 of 702 resolved entries agree, up from 52; 15 distinct
entries previously at the right offsets move away from them.

The two ANM entry offsets are unchanged. The ordinary case shrinks
from 203 to 195 bytes against 194; it still duplicates the first VM
run, and its normalized score regresses. The positioned case keeps its
337-byte span and prior sequence. The rotate case shrinks by ten bytes,
and the prewarm loop gains eight. The retained frame remains `0x4b0`
and the saved Fog pointer remains `-0x454`. The strict comparison
still stops at EH; the correct extent and table positions are not an
exact match.

An explicit shared Z write with a typed XY copy also reached 21408
and reduced the frame to `0x4a0`, but C2 moved the shared tail into
307, after 338, whereas the original tail lives inside 338. Swapping the
case order moved both entry blocks. Calling the completion helper with a
separate Z scalar grew the owner again, and the line/infinite laser SDK
add and planar-origin trials lost instruction matches. Retain the tested
source in `0c7369f`, not those controls. The final 24-owner audit
preserves every prior verdict, extent and matched count (20 exact, four
incomplete). The current build, case reports and rejected sources are
under `.analysis/ecl-boss-focus/dec12-sol-laservectors/`.

## 2026-12-12 — planar scratch recovered from the C2 frame

An owner-gated trace of `0c7369f` reproduces the ordinary build's complete
21408-byte owner and all 373 owner PE relocations. It captured 202 paired
color events. The post-liveness graph places the 12-byte hitbox size
and radial offset in the same interference clique as the sky, spell
name, laser scratch and the anonymous ANM result temporaries. The two planar
inputs are distinct candidates at `-0x450` and `-0x498`; both target
cases address `EBP-0x448`.

The hitbox arm now supplies a real `Float2` (`4e34aba`). The bullet
consumer reads the same two float subobjects from either 2D storage or
the 3D buffer that the bomb callers also pass to LaserManager. The
laser manager really copies all 12 bytes, so its interface is unchanged.
The separate `memcpy` control spills the widths and expands the
283-byte bullet consumer to 297; addressing its two original float
subobjects preserves the complete comparison. The radial offset also
uses `Float2` (`30e896a`); its private helper's exact 32-byte body only
writes X and Y. The source-derived private symbol changes, not the
target witness or byte checks.

Sharing the planar object across these mutually exclusive cases
(`6cf26b3`) removes eight frame bytes: `0x4b0` becomes `0x4a8`,
still above the original `0x478`. Both calls use the new common slot
`-0x47c`, and the Fog cleanup pointer moves away from its original
`-0x420`, to `-0x458`. The 21408-byte extent, both table offsets
and 75 matching resolved entries survive. Including the laser
position and trajectory temporaries in a larger union regresses their
case sequences and grows the frame; keep their independent 3D values
for now. Reordering the scratch declarations or negating the Fog
guard is neutral. The 35-owner final comparison preserves 28 exact,
six incomplete and one mismatch. The upper owner remains incomplete.
The trace, rejected sources, and `final-audit.json` are in
`.analysis/ecl-boss-focus/dec12-sol-stacktrace/`.

## 2026-12-12 — packed sky moves below the ANM temporaries

The last explicit argument of `create_vm_front` is unused. In `anmPlayAbs`
and `anmPlayPrewarm` we no longer pass the unrelated context or receiver
pointers (`6182c66`). The two `push 0` instructions are not the original
`push ecx`, but the 21,408-byte extent and both table offsets survive, and
83 of 702 resolved entries agree instead of 75. The other callers retain
their existing values. The 37-owner audit retains 29 exact, seven
incomplete and one mismatch.

`CameraSky` now stores its interpolation channels as a `D3DXVECTOR4`
and its render color as `D3DCOLOR` (`64901c1`). The constructor and the
addition operator still narrow the individual channels into consecutive
bytes; the renderers consume the same packed color directly. Neither
representation change alone moved the ECL sky object. Together they
move it from `EBP-0x424` to `EBP-0x4b4`, below the ANM result objects,
as in the target. The Fog cleanup moves from `EBP-0x458` to `EBP-0x43c`
(target `EBP-0x420`), while the ANM return objects move up by `0x1c`.
The overall frame is still `0x4a8`. The sky is now `0x30` bytes below its
target address `EBP-0x484`, the same excess as the frame. Keep the laser
and spell bases, and reduce the distinct ANM result lifetimes above the
sky rather than moving the sky back to the front of the scalar region.

The 129-owner incremental audit covers the ECL scope and represented
Stage, Supervisor, ANM draw and popup consumers. Every verdict, owner
extent and matched-byte count is unchanged (108 exact, 19 incomplete,
two mismatch). The complete ECL extent, remap, dispatch diagnostics and
case instruction sequences are unchanged by the sky type change apart
from stack and linked addresses. The exact 522-byte `draw_sprite_fog`
requires reading the typed color directly; retaining its old pointer
cast dereferences the color as an address. The strict interpreter result
is still incomplete because its Fog cleanup and cookie operands differ.

Evidence is in `.analysis/ecl-boss-focus/dec12-sol-front-out/`, with
`sky-scope.txt`, `sky-base-full-audit.json`, `sky-typed-final-audit.json`
and `sky-typed-final.json`. The no-alias sky-control did not alter the
interpreter. Explicit integer-pointer results reduced the old frame to
`0x494`, but lost the exact `create_vm_front` leaf and the target extent;
those source variants are not retained. The allocator's default
initialization, typed case-local objects and explicit default return
left its owner at 248 bytes versus 252. Scalar and planar laser-position
controls did not reproduce the shared packed stores.

With the packed sky in place, constructing the five main/reset/alternate
ANM results in one initially inactive union member lowers the frame to
`0x498` and keeps the 21,408-byte extent. It loses eight resolved entries,
changes four ANM spans and moves the Fog cleanup four bytes away from its
target. Sharing the insert and absolute-play results as well reaches
`0x490`, but shrinks the owner to 21,360 bytes. Neither control is retained.
The variants and verified restoration are in
`.analysis/ecl-boss-focus/dec12-sol-packed-returns/`.

## 2026-12-12 — explicit insert result and shared positioned ANM tail

A C2 link of the packed-sky baseline reproduced all 21,408 owner bytes
and 373 owner relocation offsets. It recorded 201 paired stack-color
observations. Nine four-byte result objects occupy distinct slots from
`EBP-0x478` through `EBP-0x498`, immediately above the 28-byte sky. All
nine interfere with one another in the coloring graph. See
`.analysis/ecl-boss-focus/dec12-sol-packed-trace/frame-slots.txt`.

`87b204e` exposes the ID output word of `insert_in_world_list_front`.
The leaf still matches all 172 bytes. A default-constructed `AnmId`
output temporary added a zero store in its callers; a plain `i32`
receives the ID without preinitialization. In `create_vm_front`, the
script argument is no longer needed after `copy_vm`, and its incoming
slot at `EBP+0xc` holds the insertion ID. Using a separate local instead
changes three bytes in the otherwise matching 224-byte wrapper.
`create_managed_child` and `restore_snapshot_vm` also retain their full
local matches.

With that output contract, `c3832cb` shares one insertion slot across
307, 315 and 338. Both position arms in 307 now jump into the Z store
in 338 at owner offset `0x41f`, the same position as the target
`0x0041E0CF`. The full 21,408-byte extent and both table offsets still
agree, with **562/702** resolved entries instead of 83. The frame drops
from `0x4a8` to `0x49c`, still 36 bytes too large. The sky moves to
`EBP-0x4a8`, also 36 bytes from its target slot. The saved Fog
pointer is still wrong (`EBP-0x440` versus `EBP-0x420`), and the two
position arms in 307 are emitted in the reverse order.

The 98-owner comparison retains 88 exact, seven incomplete and three
mismatch. The full upper interpreter still fails the EH parent check.
See `retained.json`, `scope.txt`, `retained-audit.json` and the restored
recheck in `.analysis/ecl-boss-focus/dec12-sol-insert-out/`.

Exposing the *outer* `create_vm_front` output coalesced more slots and
reached frame `0x48c`, but moved its lock check past the output copy,
changed the insertion call schedule, and lost that leaf's strict match.
See `dec12-sol-create-out/` under the same analysis root. The union
placement control for the five set/reset/alternate results reached
`0x488` without changing the leaf; it grew the interpreter by 16 bytes
and lost most of the recovered dispatch positions. Neither was retained.
Use the shared tail as the new baseline and resolve the remaining return
and Fog lifetimes without discarding the exact leaves.

## 2026-12-12 — color map after recovering the positioned tail

The current C2 trace reproduces the ordinary link's 21,408 owner bytes
and 373 relocation positions. It has 199 paired coloring observations,
two fewer than the packed-sky baseline. The shared insertion word is at
`EBP-0x438` (target `-0x420`). Five distinct four-byte return temporaries
remain at `-0x47c` through `-0x48c`; they still interfere with each other
and the sky. The `-0x440` color used by Fog is already shared by six
four-byte temporaries, including the negative branch of 316. Reducing
large or late colors alone need not move this earlier color. The
color trace is under `.analysis/ecl-boss-focus/dec12-sol-current-colors/`;
`dec12-sol-slot-map/stack-uses.txt` maps stack operands in aligned
instruction sequences to their target counterparts.

The rotate case (315) has a separate target order: copy the position,
clear the initial rotation, then run and insert the VM. Expressing that
order matches the normalized sequence and its 332-byte span, and
keeps both 307 branches entering 338. It grows the frame by four bytes
and shifts other cases. In particular, case 560 emits a short jump where
the original uses a near jump. The final four targets move three bytes
earlier, including the common return used by most unimplemented opcodes.
That accounts for most of the drop from 562 to 81 matching remap
entries. Swapping the null arm or adding an explicit return to 560 or
340 does not recover the better layout. Keep the original source
checkpoint while tracing the remaining five return objects.

Fog placement allocation and a scoped deleter both introduce different
cleanup bodies. The scalar union with stage-fog or radial operands and
the tested line/beam XY prefix copies do not improve the full owner.
The rejected sources and their case reports are in
`.analysis/ecl-boss-focus/dec12-sol-slot-map/`. The retained read-only
instruction and position types (`4dae473`) reproduce all owner bytes
and relocations, and `final-audit.json` retains the 98 scoped results.

## 2026-12-12 — typed interpolation and the matching Fog cleanup

`9948994` passes `InterpMode` to `InterpFloat::start` and writes the
actual interpolation fields instead of using volatile integer casts.
Opcodes 409 and 421 retain the target's mode-before-duration stores. The
frame drops from `0x49c` to `0x48c` without changing the owner extent or
resolved table entries. The before/after C2 traces each have 199 elements.
The ANM returns, sky and spell buffer lose 13 interference edges each,
including the six radial/ellipse pairs. C2 reuses earlier colors without
eliminating any of those objects. The same six temporaries that shared
Fog's slot move from `EBP-0x440` to `EBP-0x42c`. See
`.analysis/ecl-boss-focus/dec12-sol-interp-colors/`.

`b18fa3a` gives the front-list replacement and positioned play cases
one typed result slot. Reading the newly constructed `AnmId` through the
placement expression's returned pointer preserves `[eax]` at the copies;
reading the named member directly adds four bytes at several sites.
Standard placement adds five inert delete states in this compiler. The
retained nonallocating overload for the handle slot leaves the original
one-state cleanup graph and both branches of 307 still enter 338.

The retained 21,408-byte owner has a `0x480` frame and its Fog cleanup
reads the original `EBP-0x420`. The complete 18-byte action agrees,
including the independent sized-delete binding. The 58-byte action and
handler group has one remaining byte difference: the handler cookie is
at `EDX-0x48c` instead of `EDX-0x484`. The owner remains incomplete.
Four fewer distinct dispatch starts match (62 instead of 66); the raw
remap-weighted count drops from 562 to 81 chiefly because the common
return moves three bytes when 560 takes a short jump. The extent and
both table offsets remain correct. The 98-owner restore preserves 88
exact, seven incomplete and three mismatch. See
`.analysis/ecl-boss-focus/dec12-sol-last-frame/restored-audit.json` and
`restored-eh.txt`; the reproduced 194-element color trace is in
`dec12-sol-fog-exact-colors/`.

The ellipse-time arm is a lead on the last eight frame bytes. Grouping
each initial/goal `Float2` pair restores all eight original components
at `EBP-0x45c` through `-0x438` in opcode 421 and preserves its 780-byte
normalized sequence, but over-corrects the frame to `0x470`. It moves
Fog to `-0x418` and co-colors the sky earlier than the ANM position.
Grouping both pairs into one record instead gives a `0x47c` frame but
misplaces the pairs and keeps Fog at `-0x418`. Neither is retained.
See `both-pairs.json` and `pairs-one-record.json` under
`.analysis/ecl-boss-focus/dec12-sol-last-frame/`. Preserve the Fog action
and recover the remaining positions through real local lifetimes.

## 2026-12-12 — rotate initialization and four-byte frame controls

`9409d84` separates VM preparation from the initial position and rotation
writes in `anmPlayRotate`. Opcode 315 now matches the target's normalized
332-byte instruction sequence. Both branches of 307 still share the Z
store in 338. The 21,408-byte owner, the frame (`0x480`), the Fog action
(`EBP-0x420`) and both table offsets survive. The 98-owner restore in
`.analysis/ecl-boss-focus/dec12-sol-frame-reconcile/restored-audit.json`
retains every earlier verdict, extent and matched-byte count. The one
remaining byte difference in the EH group is the first cookie operand.
The full interpreter has additional differences and is not exact.

Grouping the 409 circle-time goals into one pair preserves its 507-byte
sequence and exact Fog action, but produces a `0x474` frame. It places
the sky too early and the ANM position too late. Giving the two planar
opcodes independent `Float2` objects in that control changes the frame
to `0x47c`; both the ANM position (`EBP-0x46c`) and sky (`-0x488`) are
then four bytes too low, but the two planar objects do not coalesce as
in the original. The owner-gated trace in `dec12-sol-four-byte-trace/`
reproduces all 21,408 bytes and 373 relocation positions of this trial.
Its frame map places the two planars at `EBP-0x440` and `EBP-0x458`,
not their common target `-0x448`. The copied `this`, front-list result
and name key step also occupy different earlier colors than the target.

Passing the definitely present position in 338 by value or reference
moves the actual position local into an earlier color, but cuts twelve
bytes from the frame and does not recover its stack address. The
retained source keeps the pointer form. The new traces identify which
objects move; grouping the Béziers, restating the dispatch receiver or
splitting the spell cipher state did not recover `0x478` with the real
Fog action. The split-planar trace is a diagnostic, not a source template.

## 2026-12-12 — complete EH graph and the dispatch frontier

`9697470` holds the positioned animation's translation and rotation in
one `FrontVmPose` and the circle-time opcode's radial goal and initial
value in one pair. Together these recover the `0x478` frame without
moving the Fog pointer from `EBP-0x420`. The unmodified linked image
passes the parent-scoped check of the 58-byte cleanup/handler, 44-byte
unwind metadata, external bindings and relocation sites. The strict
upper-interpreter comparison now reaches switch ownership and rejects
the case mapping. The other 97 rows in the focused replay are unchanged.
See `.analysis/ecl-boss-focus/dec12-sol-transform-shape/final-audit.json`.

The owner is still 21,408 bytes with table offsets 19,976 and 20,672.
The remap agrees; 62 distinct starts and 81 of 702 remapped entries
agree. The parent body has further differences: for example, the ANM
position is at `EBP-0x448`, not target `-0x468`, even though both cookie
operands and the sky position match. Inverting 307's position arms
puts the null branch first, but the compiler reuses the tested null
register for the zero stores. That shrinks the arm to 184 bytes instead
of the original 194. Grouping the `diffF` operands into pairs does not
separate the Easy writeback from `angleToPlayer`. Neither change is
retained. Use `final.json` to compare start and span differences
independently: 445 and 536 are too short, the four laser creators too
long, and the short 560 jump moves the common return three bytes.

`.analysis/ecl-boss-focus/dec12-sol-verified-frame-trace/frame-slots.txt`
records the new coloring. The debug link reproduces all 21,408 parent
bytes and 373 relocation positions of `9697470`, with 193 observed
color entries and returns. `_pose` and the circle-time `_radial` are
both 16-byte locals and coalesce at `EBP-0x448`. `_planar` sits at
`-0x458` and `_front_list_id` at `-0x44c`; the target uses `-0x448` and
`-0x420` for those roles. Reversing the pose members keeps the frame
but does not move either of those colors. Reapplying both ellipse
pairs keeps their normalized opcode but moves Fog and the sky. The
matching EH layout does not imply that the other locals are placed
correctly.

## 2026-12-12 — positioned play, speed flow and the common return

`5961815` chooses the default or supplied ANM position before the
common rotation and completion calls. The original 194-byte and
337-byte sequences of 307 and 338 now match after normalizing stack
slots and instruction operands. Both branches of 307 enter 338 at
owner offset `0x41d`, setting the receiver before the Z store. The
interior stack addresses still differ, and 315 keeps its 332-byte
sequence but starts two bytes earlier than the target.

`4c569e5` keeps the timed speed goal separate from the decoded argument.
Mode 7 defaults to zero on a missing speed; other modes fall back to
the current speed. This recovers the 283-byte 445 sequence and every
stack operand. Its remaining local encoding differences are the
equal-valued sentinel's address and external calls or jumps to the
common return. Selecting a single position for the infinite and curve
laser parameters recovers their 480- and 394-byte spans. Their XY packs
and field schedules still differ; the combined source reduces the
sum of case span errors from 152 to 90 bytes without moving the tables.

`4112032` snapshots the initial movement vectors before writing the
interpolation modes. In combination this removes the extra alignment
from 502, recovers the spans and normalized sequences of 503 and 527,
and produces the target's five-byte near jump in 560. The entire jump
encoding and common-return offset match. 63 distinct starts and
559/702 resolved entries agree, up from 59 and 78; most of the weighted
increase is the common return. The altered 434 span is nine bytes too
long rather than six too short. The 98-owner replay preserves 88 exact,
seven incomplete and three mismatch, including the still incomplete
upper interpreter. See `dispatch-final.json` and
`dispatch-final-audit.json` under
`.analysis/ecl-boss-focus/dec12-sol-dispatch-refine/`.

The `angle-vector-latest` control gives `angleToPlayer` a planar input
and separates the 536 Easy tail, recovering its 189-byte sequence.
It moves the Fog pointer to `EBP-0x430` and regresses 623, so it is not
retained. Use that control to study how the angle result is colored,
not as the next source baseline.

## 2026-12-12 — velocity goals and writeback ownership

`7f0d53a` separates the requested speed from the interpolator goal in
`moveVelTime` (405). The constant-velocity arm now emits the original
sentinel comparison, conditional stores and shared continuation. The
normalized sequence improves from 0.906 to 0.959, but the arm is still
777 bytes against 773; the nonconstant angle path and stack operands
differ. The earlier matches for 307/338 and 445 survive. Case 503 loses
two bytes; the near return and 559 resolved entries still agree. The
98-owner replay preserves all verdicts, extents and matched counts.

Making the three nonconstant angle sources explicit achieves the
773-byte span. In the `velocity-move3d-y-ordinary` control the only
normalized 405 difference is the XMM register used to copy the fallback
speed. The control still has stack differences, changes 502/503
padding, and returns to a short jump in 560. Do not count that local
sequence as an exact owner. The 401/434 controls that take the initial
position after the mode store merge the pointer reload and remain six
bytes short in 434, rather than recovering the original shared tail.

`angle-direct-return` recovers the 189-byte span of 536 **by moving the
shared writeback to 536**: 623 ends with a backward jump to its Easy
arm. The spatial-input 623 control actually breaks the sharing and
preserves the Fog slot, but reorders destination lookup and the angle
calculation. Neither control is retained. The goal is to recover the
separate paths, not move the shared block to the other case.

All controls, and `speed-final.json` and `speed-final-audit.json`, are in
`.analysis/ecl-boss-focus/dec12-sol-diff-tail/`.

### Position and curve continuation

In the original, 434 loads the member displacement into EDX before
writing the Y mode and jumping to 401. The shared block starts with the
XY load of `initial` through `[edx+edi]`. The retained candidate jumps
past that load: 434 loads both XY and Z itself, leaving its arm nine
bytes too long. The earlier post-mode control jumps to 401's EDX reload
instead, leaving 434 six bytes too short. The missing distinction is where
the address calculation ends and the shared copy starts.

Sharing just the two scalar goal declarations across 401/434 does not
change either arm. A shared `Float2` changes both arms without moving the
continuation to the required point. An explicit common source label after
401 instead moves the native tail to 434, with either goal representation.
Moving the position snapshot after the mode store in just one of the
arms separates their copies: 434 grows to 397 bytes in both controls.
These variants retain the EH frame but are not improvements. See
`.analysis/ecl-boss-focus/dec12-sol-movement-join/` for source trials and
linked case reports.

### Laser creator input and writeback schedule

In the original 702, 703 and 711, the origin comparison precedes the
transform copy. After `rep movsd`, the code reads the Y offset once and
branches. The two arms write Z separately and meet at the packed XY store.
The retained 703/711 source compares after the transform copy instead.
Using indexed offsets in place of the named `Float3` reference restores
most of the pre-copy schedule but increases each arm by 12 bytes. Giving
both arms a copy in the source also produces one native `rep movsd` after
the comparison, now reloading `this` at the original `EBP-0x42c`. It does
not restore the pre-branch Y load or either position writeback path.

The `infinite-timed-fields` control recovers much of 703's parameter-store
schedule without changing its 480-byte span, but shifts earlier blocks
and shortens 560's exit jump. Combining it with the post-mode 401/434
snapshot restores the owner extent and tables, not the near exit. Explicit
planar byte copies emit two scalar transfers, while reconstructing a
`Float3` rejoins the Z paths that the original keeps separate. None of
these variants replaces the retained checkpoint. See
`.analysis/ecl-boss-focus/dec12-sol-laser-origin-pack/`.

## 2026-12-12 — writeback and origin follow-up

Changing 623's destination to a reference, passing an output reference to
its calculation helper, or evaluating the result in the destination index
did not split its writeback from 536. Two forms (planar member result and
direct result) recover 536's normalized 189-byte span, but shift 623 and the
tables and leave only 39 of 702 resolved entries at their original offsets.
Binding the Easy destination or naming the Easy/Normal pair in 536 also
leaves the shared tail. Test a real difference in how the two opcodes own
the result before trying more types for the same destination.

Referencing both 401 and 434's snapshots shortens 434 from 389 to 374 bytes
(target 380), and the equal total extent hides a lost near jump at 560. In
441, preserving a separate goal scalar does remove several stack reloads,
but produces a 502-byte arm against 531 and grows the frame to `0x47c`.
The 703 controls with an explicit common Y read and shared copy produce
486–518 bytes (target 480); the retained 480-byte arm still has the wrong
ordering described above. None of these trials replaces the baseline.

Trial source, logs and the baseline are in
`.analysis/ecl-boss-focus/dec12-sol-writeback-types/`; large rejected reports
are in the [evidence archive](../ARTIFACTS.md). After normal incremental
rebuild, `.analysis/handoff-ready-20261212/upper-ecl.json` reproduces the
pre-trial diagnostic byte for byte. The scoped strict audit still stops at
the reviewed switch mapping.

## 2026-12-12 — separating the angle writeback

The `angle-copy` control in `.analysis/ecl-upper-origin-next/` copies the
computed angle's four bytes to the decoded destination. C2 places the
angle spill between setting up `get_float_arg_ptr(0)` and calling it,
matching the original order and `EBP-0x420` slot. The original stores a
float after the call; the control loads and stores the word through ECX.
Easy no longer enters 623, so 536 recovers its 189-byte span and keeps
its own four destination writes. Its Normal and Hard spill slots still
differ. This is a result-type control, not the source fix: the 623 tail
is four bytes short, and the full owner grows to 21,436 bytes.

An explicit `return 0` in 623 also recovers the 189-byte 536 span, but
only by moving the shared writeback to 536. Updating the input deltas
in place really separates the stores, but moves the destination lookup
before `atan2` and changes the Fog slot. The word copy isolates the
remaining question: keep the spill inside the destination call setup
while retaining the subsequent floating load and store.

## 2026-12-12 — line-laser writeback and movement controls

`607c3c1` reads each sound ID before publishing the preceding vector
component in opcode 702. This recovers 94 consecutive bytes from
`0x421a63` through the last distance store, before the allocator call.
The earlier origin calculation and flags store still differ. The
following opcode starts, common near return and EH graph are unchanged.
The 98-owner ordinary audit preserves the previous results, extents,
byte-difference reports and linkage identities. See `retained-audit.json`
and `retained-upper.json` in `.analysis/ecl-upper-origin-next/`.

The `velocity-update-speed` control updates the decoded speed only on
fallback before selecting the interpolation goal. With separate decoded
and goal angles, opcode 405 has the original 773-byte span and matches
all normalized instructions, including the fallback load into XMM0.
The stack slots and entry still differ, and 560's near exit shortens.
The `motion-helper-with-mode` control shares position setup after writing
the selected mode. It recovers the original order of the Z load and store
in 401, but 434 joins six bytes too early, at 401's member-offset reload.
The original loads the offset in each arm before writing its mode and
joins at the first XY load.

Grouping the selected interpolator and movement member as a
`PlanarMotionTarget` reaches that first XY load from 434. Both the
by-reference and by-value `motion-packet` controls reload the member
before the Y-mode store. They also load the requested Y float there,
which the original leaves in 401 after the join. That extra load adds
eight bytes to 434; its interpolator selector also substitutes two LEAs
for the two immediate offsets and the shared add. Making the selector
an explicit pointer-to-member restores the offset-and-add sequence, but
C2 then merges the zero-duration exits and moves the shared join back
to the member reload. No control keeps 560's near exit. See
`packet-and-timing.log`, `packet-refinement.log` and the
`motion-packet-*-with-sfx.json` case reports.

Staging just the final sound and geometry fields in 703 or 711 restores
part of each parameter tail without changing that arm's length. In both
controls, 527 changes its boss-bar address calculation and 502/503 gain
alignment bytes. The whole owner grows by 16 bytes and the near exit
shortens. See the `*-sfx-only-with-sfx.json` reports and `split-and-sfx.log`.

`2d23123` stages the two laser tails together, names the boss-bar receiver
and index, and snapshots the X and Z shot offsets in the relative arm of
601. The linked 703 and 711 tails now agree for 53 bytes at `0x421c58`
and 70 bytes at `0x421f49`, respectively, before the next call. The 94
matching bytes in 702, all case start offsets, the EH graph and the raw
near jump in 560 are unchanged. The relative vector arithmetic in 601
still needs its original register schedule; its X addition uses the other
operand order in this build. The complete 98-owner comparison reproduces
all previous results and binding identities. See `laser-pair-retained-*`
in `.analysis/ecl-upper-origin-next/`.

## 2026-12-13 — line-laser flag writeback and angle controls

Writing the line flags after reading the second geometry parameter extends
702's raw matching tail from 94 to 100 bytes (`0x421a5d` to the allocator
call). The flag load and mask still differ. The ordinary relink changes
only the 59-byte scheduling region in 702 and preserves all 373 relocation
offsets, the EH graph, and the previous dispatch mappings and case starts.
The 127-owner replay reproduces all prior verdicts and 2,929 bindings; the
lower interpreter's bytes and relocations are unchanged. See
`.analysis/ecl-upper-distinct-writes/retained-*`.

Publishing angleToPlayer through a scalar SSE load/store separates Easy
from 623 and restores the 189-byte 536 span. The intrinsic form also
changes the prologue and Fog cleanup and displaces every primary dispatch
destination. Plain scalar helpers and an early return in Easy leave the
old shared tail. Splitting the planar copy after both motion mode stores
still sends 434 to 401's member reload, six bytes before the target join.

### Absolute and prewarm front-list handles

A named result makes 308 push the handle from its caller slot rather
than through EAX. That grows the arm from 70 to 74 bytes (target 73).
Reusing the prewarm VM pointer's storage moves both values to
`EBP-0x44c`, not the original `EBP-0x40c`, and shortens 560's exit.
Keep the direct 308 call until the slot and argument layout can be
recovered together.

The read-only C2 relink reproduces the 21,408-byte owner and all 373
relocation offsets. `MscSetDeadParamMap` leaves `create_vm_front`'s map
at zero; the calling-convention-change eligibility bit is clear. All
seven front-list calls in the source reach the caller scan with a zero
removal mask, although the same pass removes arguments at other calls.
This explains why the local build retains its explicit null argument;
it does not identify the original value of ECX. See
`.analysis/ecl-upper-front-results/observer/dead-args.jsonl`.

### Timed velocity speed fallback

Updating the requested speed on fallback in the nonconstant branch makes
405 use XMM0 for both the load and its spill. The six bytes at
`0x41f1a7` now agree; the spill still uses the candidate's stack slot.
Only two bytes in the complete owner change. The frame, EH graph,
dispatch, and laser tails reproduce the previous checkpoint.

Separating the requested and corrected angle recovers the 773-byte
span in a control, but changes earlier layout and shortens 560's near
exit. The retained source keeps the 777-byte arm. Its focused replay in
`.analysis/ecl-upper-front-results/retained-audit.json` preserves all
127 results and 2,929 binding identities; the lower interpreter's
complete bytes and relocation offsets also reproduce.

### Floating writeback merge and laser scheduling

In the baseline C2 relink, the Easy writeback in 536 and the angle
writeback in 623 keep distinct destination calls and stores through SSA
tail merging and stack packing. Both sequences reach `dop2_FinalFlowOpts`
(`c2.dll+0xe22ff`). Its `FgDoCommonTailMerge` compares store, reload,
call, receiver move and index push backward and accepts all five. The
reloads name different locals but use the same allocated stack word.
The linked Easy entry points at 623's index push. The original 623 spills
the angle between the receiver setup and the call, so the two sequences
are not identical there. Recover that schedule while keeping the float
reload and store, rather than changing the difficulty switch.
The focused relink reproduces all 21,408 owner bytes and 373 relocation
sites. In `.analysis/ecl-upper-float-join/observer/phases.jsonl`, the five
Easy tuples disappear on return from final flow.

Publishing a `ZunAngle::value` emits the same complete body. Re-reading a
word copy as a float also leaves Easy shared. Performing the copy after
resolving the destination, or reusing the planar delta's Y field for the
angle result, separates the writes but produces a 21,436-byte owner, with
only 39 original dispatch destinations and a short exit in 560.

Naming the line laser's offset reference also gives a misleading size
match: the arm reaches 441 bytes by losing both six-byte slot spill and
reload instructions that the original has. Splitting 703's flag load,
mask and store preserves dispatch offsets and restores the operand order
of 702's relative X addition, but reverses that addition in 703 and 711
and moves the 703 receiver setup. Neither control supersedes the previous
source. The case and raw-byte reports are in
`.analysis/ecl-upper-float-join/`.

### Velocity layout and the 560 branch estimate

Keeping the initial angle and speed in a pair, and keeping requested and
corrected angles separate, restores the 773-byte sequence for 405 without
lengthening 416. All 160 instruction starts and 26 internal branch
relations in 405 agree. Five local slots still differ, and the branch
from 560 to the common return is short. The 502 and 503 loop pads grow
by a total of four bytes, which absorbs the earlier four-byte reduction.

The shortened 560 exit is decided using a provisional distance.
`EncLengthenBranches` at `c2.dll+0x16b8d0` reaches this branch with both
builds at provisional end offset `0x4d73` and a forward-label estimate
of `0x4af7`. Earlier branches have grown by 766 bytes in the baseline
and 762 in the control. Adding that growth to the label estimate gives
130 versus 126 bytes; only the former exceeds 127. The next pass sees
117 bytes in both but does not undo the baseline's expansion. A source
change to 560's return expression alone therefore need not affect its
encoding. Look for the remaining true differences in earlier branch and
loop layout. The two read-only relinks reproduce their ordinary bodies
and all 373 relocation offsets. The traces and case reports are in
`.analysis/ecl-upper-motion-lifetimes/`.

Grouping just the requested speed and angle, without changing 405's
branches, puts the saved enemy receiver at the target `EBP-0x42c` and
matches spill slots in 412 and 609. The same change
reverses the relative X addition in 703 and 711; scalar inputs in those
arms keep the 601 order but do not recover both laser adds. Keeping the
request fields directly instead of binding references leaves the old
spill allocation. No request-pair control is retained.

The direct retail `create_vm_front` calls provide a separate check on
the third stack word. All eight use `push ecx`, but ECX is not uniformly
`this`: opcodes 306 and 313 push the enemy manager before loading its
ANM file, while the sprite setter and player options
pass the already-loaded file. The 308/339 pushes follow the argument
getter, which clobbers ECX. This does not justify using a common
receiver argument there. See `front-callers.txt` in the same directory.

### Beam timing and position writes

`3d0f8cf` captures the shooter's start timing after normalizing the angle
in opcode 713 (`laserBeamOn`), then writes it after reading the distance.
C2 keeps the timing in EAX until the ID argument is pushed. The retained
sequence matches 50 raw bytes at `0x421dbf` and the following five-byte
call to the exact 18-byte `EnemyData::get_int_arg` owner. The timing load
itself is still late. The schedule changes 58 non-link bytes inside the
upper owner, correcting 47 without introducing new differing offsets.

The candidate beam arm is still 360 bytes against 356, and enters four
bytes early; its writeback tail now lines up with the target. In the
position block the target adds X and Y within each branch, commits Z
separately, then joins at `unpcklps` and a packed `movq`. Byte-copying the
scalar pair writes two integers via stack temporaries instead and grows
the arm to 384 bytes. The SSE branch control gets a single packed write,
but shares the Y addition at the join and grows the frame to `0x47c`.
Copying its relative Z as bytes recovers the float spill, integer reload
and integer write, but uses `EBP-0x420` rather than `EBP-0x440` and
shortens 560's exit. Match the branch-local arithmetic and original
stack lifetimes before replacing the scalar position helper.

The scoped replay in `.analysis/ecl-beam-inputs/` reproduces all 129
results and 2,929 bindings. With linked fields resolved, only the beam
scheduling region changes. The 21,408-byte extent, 373 relocation
sites, EH, dispatch and 560's exit reproduce, as do the complete lower
ECL body and both Player guards. The build took 16.84 s (298,036 KiB peak
RSS), and the audit took 30.82 s (158,652 KiB).

#### Where the beam's planar additions merge

The five floating additions (two per planar path and the relative depth
sum) survive `GoptSsaBasedTailMerge`, the later SSA optimization call at
`c2.dll+0x11f8fc`, and the `SsaOptimizeEnd` return at `+0x12046d`. At
`GlobalOptimize`'s return to the pipeline at `+0x1ae971`, the branches
select the addends, and two new additions with no source line follow the
common label. The depth sum still belongs to the relative path.
`OptFuncExpr` starts after this change. The focused read-only relink
reproduces all 21,408 owner bytes and 373 relocation offsets; the broader
probe timed out before relinking. See `.analysis/ecl-beam-flow/observer/`.

The extraction trace narrows the change to `SSAOptimizer::Execute` at
`+0x12051d`. `ExtractBinaryFromPhi` receives the two branch adds for X and
then the two for Y, through the return site at `+0xc2f2c`. It returns the
new operand reads consumed by the two syntheses at the join. All five
original adds still appear when `Execute` returns at `+0x120522`; the old
planar adds are gone by `GlobalOptimize`'s return. This is factoring of the
result PHIs, not motion of an entire tail. The replay resolves every moved
field in both ECL bodies and both Player guards. See `extract-calls.jsonl`,
`extraction.jsonl` and `extraction.observe.log` in the same directory.

Using scalar arithmetic for relative Y and lane operations elsewhere
keeps both X/Y pairs in their branches and produces the original packed
`movq` at `0x421d82`. Its beam extent and timing writeback agree with the
retained candidate. It nevertheless reverses the already-correct Y add
operands in 703 and changes 556's byte-store base/index encoding. Reversing
703's operands in source reproduces the mixed candidate byte for byte; an
explicit string copy loop changes 702 and 711 as well. Neither preserves
the previous schedules. Packing in each branch instead makes a 347-byte
beam arm and displaces the later switch entries. The scalar-to-SSE input
control restores 556's byte-store encoding without changing the beam arm.
Switching relative X back from `_mm_set_ss(value)` to `_mm_load_ss(&value)`
reintroduces the 556 difference; the X, Y and offset-Y load controls leave
it restored. All still reverse 703's Y operands (`+0x3e7e–0x3e7f` and
`+0x3e90–0x3e91`). Naming either Y operand before 703's branch also
changes 711, rather than isolating the Y add. A precise-float scope on the
scalar helper reproduces the baseline, and separate SDK-vector inputs grow
the beam arm to 394–402 bytes. Keep the scalar helper until a branch-local
form preserves 703. See `distinct-add-controls.log` and
`lane-guard-controls.log` in `.analysis/ecl-beam-flow/`.

The incremental restore in `.analysis/ecl-beam-flow/` reproduces both
complete ECL bodies, their relocation sets, all 129 scoped results and
2,929 bindings. The build took 28.40 s (293,352 KiB peak RSS), and the
scoped audit took 8.03 s (158,788 KiB).


## 2026-12-14 — narrow the MOVE_ANGLE_TIME dispatch offset

The flat shortest-angle branch (`angle - initial > pi`, then `initial - angle > pi`)
produced a 537-byte candidate case against the 531-byte target and left the
subsequent movement cases at +18 bytes. Reshaping it to the target decomp's
outer `angle - initial <= pi` branch with an inner `initial - angle > pi`
branch produces a 525-byte case. `MOVE_ANGLE_TIME` still begins at +12, but
`MOVE_SPEED`, `MOVE_SPEED_TIME`, `MOVE_CIRCLE`, `MOVE_CIRCLE_TIME`, `MOVE_ADD`,
`MOVE_ELLIPSE`, `MOVE_RAND`, `MOVE_BOSS`, and `MOVE_ENM` now begin at +6 rather
than +18. This removes 12 bytes of accumulated drift across the later movement
frontier; the case itself is still 6 bytes shorter than target and is not exact.

The incremental build is 21,404 bytes against the 21,408-byte owner. The 702-byte
selector/remap payload remains byte-identical, shifted from target offset
`0x50c0` to candidate offset `0x50bc`. The first dispatch still has 154/174
case-offset mismatches (20 exact); the other two small dispatch tables remain
unresolved. This is a real source/control-flow improvement, not an exact owner
claim. Next compare a retained `delta = angle - initial` local before the nested
branch to recover the remaining six bytes without regressing the laser cases.


## 2026-12-14 — restore the in-place angular displacement

The 441/443 path now reuses the decoded angle as the wrapped displacement
rather than introducing a separate delta. The target compares the difference
against pi first (COMISS followed by JBE), then tests the opposite difference.
The source restores that ordered greater-than test, including its unordered
floating-point behavior, and keeps the subsequent additions and subtractions
in their original order.

The local 441 span is 530/531 bytes, compared with the prior 525/531.
The original direction of the first comparison is restored. The final store
sequence still differs: the candidate uses the angle's memory operand for
the goal addition and stores the initial value early. The complete owner
remains 21,404/21,408 bytes and incomplete. The 702-byte remap is unchanged;
20/174 primary case starts agree. The mean absolute case-start displacement
increases from 6.74 to 7.57 bytes, so this is a local control-flow and
value-lifetime recovery, not an overall dispatch match. All 71 previously
passing owners in the 79-owner Enemy/ECL scope retain their local verdicts.

Rejected controls: the mode-first 405 rewrite produces a 781-byte arm (target
773); removing all three legacy angle self-stores without recovering their
natural lifetime produces a 488-byte 441 arm. Neither is retained.
Evidence: `.analysis/gpt-web-20261214-r42/`, particularly
`angle-inplace.json`, `angle-inplace-scope.json` and the baseline case report.

## 2026-12-14 — ordinary spell activation and restored complete extent

Set the existing `EnemyLife::spell_flags.active` member when starting
a spell instead of writing the flag word through a volatile cast. This
preserves the other bits, including pending kill. The original sets bit 0
at 0x421844, then loads current life and initializes the sevenfold counter.
The ordinary member assignment emits the same bit update, but schedules
the life load first. A typed enum mask and an inline begin_spell method
produce the same case diagnostics; retain the direct member assignment.

The complete candidate returns to 21,408 bytes and its primary table to
offset 19,976, with the unchanged 702-byte remap. The 502 and 560 case
spans recover 56 and 55 bytes respectively (previously 60 and 52).
The 416/417 span instead grows from 150 to 154; the spell case itself
retains 265 bytes but its normalized instruction score falls from 0.8936
to 0.8794. Mean absolute dispatch displacement rises from 7.57 to 8.30,
with 20 of 174 starts matching in both builds. This is a natural-source
checkpoint with an extent improvement and a dispatch tradeoff, not an
exact owner. The reviewed switch mapping still fails.

The final incremental 258-owner report under
`.analysis/gpt-web-20261214-r72/final.json` retains all 226 local exact
owners, 24 incomplete and eight mismatch. The only changed result
metadata is the upper interpreter extent and rejection reason. The
preceding turn-counter checkpoint removes the volatile increments in
both laser angle steps while retaining every scoped verdict and extent.
Other volatile-removal controls (curve angle reads, infinite laser
position updates, and the rising burst angle store) lose local passes
and are restored.

## 2026-12-14 — SDK vector addition for moveReset

The original 427 arm folds the relative coordinates into the absolute
position using three interleaved loads/adds/stores, each loading the
relative coordinate first. The existing SDK `D3DXVec3Add` with the absolute
position as output and relative position as the first input recovers all
three instructions per axis. Keep the existing subsequent reset order:
removing the old volatile flag access moves the final velocity Z write
after the flags. The retained 292-byte arm aligns all its instructions
with the target (previous diagnostic ratio 0.9444).

This changes global scheduling in the incomplete upper interpreter. The
416/417 arm returns from 154 to the target 150 bytes, and 549's normalized
instruction ratio reaches 1.0 (previously 0.6667). The 502 loop alignment
now adds four bytes and 560 takes the short instead of the near exit.
The full extent is 21,404 rather than 21,408; the primary table is four
bytes early. The primary remap remains unchanged, 20/174 starts agree,
and mean absolute start drift drops from 8.30 to 7.57. This is a local
source recovery with a complete-owner extent tradeoff, not exact credit.
See the r86 `move-reset-vector-old-flag-cases.txt` and `move-retained.json`.

## 2026-12-15 — upper ECL and boss-damage scheduling follow-up

The focused baseline for `EnemyData::ecl_run_over_300` remains 21,404 bytes
against the 21,408-byte target. Its primary switch table is 19,972 bytes
against 19,976, with 20 of 174 primary case starts matching and mean
absolute start drift 7.57 bytes. The 702-byte selector/remap payload is
unchanged. These are local measurements, not a complete-owner pass.

A field-by-field `Float3` control-vector form for MOVE_BEZIER (425/426)
restores the complete 442-byte case span and the 55-byte 560 exit, and
keeps the MOVE_RESET body at 292 bytes. It changes the whole owner to
21,408 bytes but worsens dispatch alignment to 17/174 exact starts and
mean drift 8.41; MOVE_RESET's case start moves by three bytes despite
its instruction body remaining identical. The switch-ownership audit
still refuses the owner. The original constructor-based source is
retained. Evidence: `.analysis/gpt-web-20261215-r120/boss-bezier-decl-order.json`
and `boss-bezier-decl-order-cases.txt`.

The following source controls were also restored:

- Reversing the two `D3DXVec3Add` inputs in MOVE_RESET does not change
  the emitted 427 instruction body or resolve the surrounding dispatch
  displacement.
- Aliasing `bullet_props[slot]` as a local reference in ET_SPEED_R2
  (619) and ET_COUNT_R2 (622) does not change their schedules. The
  target and candidate still differ in stack homes for the rank bounds;
  the target's first speed lower bound is at EBP-0x41c and the second
  at EBP-0x40c, while the candidate uses EBP-0x40c and EBP-0x418.
- Moving `life_damage` to the beginning of its damage block, or to
  function scope, leaves `EnemyData::step_logic` at 2,195 bytes against
  2,207 and does not swap the raw/selected damage register roles.

The 560 `BULLET_BOUNCE_RECT_SIZE` return-form trial did not produce a
retained owner improvement. Do not treat a matching local exit length
as a complete switch recovery.

## 2026-12-15 — adjacent motion and drop leaves

`EnemyDrop::eject_extra_drops` remains 497/500 bytes. Reversing the
horizontal expression from `center_x + offset.x` to `offset.x + center_x`
does not change the three differing bytes. The target loads origin X
into XMM0 and the scaled horizontal offset into XMM1; the candidate
assigns those roles in the opposite order. Earlier origin-capture and
vector controls remain rejected. The experiment is under
`.analysis/gpt-web-20261215-r120/enemy-drop-add-order.json`.

The `PosVel::step` circle-X residual remains four bytes (696/700).
Reversing the source X operand, reversing Y alone, assigning a temporary
`Float3` member by member, and a direct SDK vector-add form did not
recover the target register schedule. The target first loads the polar
offset X into XMM2 and adds velocity X; the candidate first loads
velocity X into XMM2 and adds the offset. Do not repeat scalar operand
reordering without a new value-lifetime hypothesis.
