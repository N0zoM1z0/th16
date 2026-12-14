# TH16 reconstruction handoff

Updated 2026-12-13. Read [AGENTS.md](../AGENTS.md) first.

The r39 checkpoint `b5459fd` recovers the absolute origin and offset
references before the infinite-laser transform copy in opcode 703 of
EnemyData::ecl_run_over_300 (0x41dcb0). The full owner remains 21408
bytes with the dispatch table at +19976. Code-prefix normalized
alignment improves from 4079 to 4148 of 4516 instructions; per-case
alignment improves from 4040 to 4108 of 4473. The shared stack
allocation changes across many cases. This is a tradeoff, not a
strict pass: identical target-relative switch destinations decrease
from 63 to 20 of 174, chiefly because the opcode 703 span shrinks
by three bytes and shifts subsequent destinations. The sum of
absolute destination deltas increases from 1393 to 1511. The
reviewed switch mapping still rejects the complete owner. Neither
the target scope nor the switch guard was changed. Retain this
source-based improvement as a checkpoint for resolving that layout.

Independent XYZ assignments in both infinite and curve laser
creation give 21472 bytes and 4112 aligned case instructions;
the infinite-only form gives 21440 and 4111. Declaring the offset
reference after the transform copy gives 21396 and 4109, but a
larger destination displacement sum (1921). Copying the offset
and updating it in place instead gives 21492 and 4038. Those
controls are restored. A timing-record reference alone leaves
21408 bytes and loses two aligned case instructions.

`76bd76e` recovers typed ECL include blocks and subroutine records.
The subroutine instruction stream starts at +0x10; the preceding
four header words remain unknown. The subroutine table still has
an eight-byte stride. The loader uses the actual subroutine pointer
type, and instruction lookup uses the first instruction member
rather than a literal header displacement. The linked text, data,
relocations and function address map reproduce the origin checkpoint;
rdata varies. The loader stays 522/523 bytes. The 351-byte include
loader, 132-byte name search, 50-byte instruction lookup, 66-byte
stack enter, 37-byte stack return and 52-byte named restart retain
their complete local passes.

Other rejected controls: reusing the call_sub start argument as
the local offset yields 626 bytes and 120/177 normalized instructions;
precomputing the shifted start index yields 626 and 118, versus
611 and 136. The file loader's direct count update gives 522
bytes and 106/180, the separate name advance is neutral, and the
record cursor gives 511 and 104 (baseline 522 and 107). Separate
random-ring scalar locals leave the lower interpreter at 7042 bytes
but reduce its case alignment from 1522 to 1520 of 1607. Explicit
integer operand words for division and remainder give 7026 bytes
and 1479 aligned case instructions. All losing controls are restored.

The final scoped audit `.analysis/gpt-web-20261213-r39/final.json`
covers 255 owners: 228 exact, 21 incomplete and six mismatch.
All retained results reproduce the final build. The seven numbered
trial builds and typed record checkpoint remain in the r39 directory.
No new strict local pass or Factory acceptance is claimed.

The r38 checkpoint `be67237` recovers the separate sine products
and the initial planar sample in LaserLineInf::cancel_as_bomb_rectangle
(0x433860). The candidate moves from 1939 to 1953 bytes against the
1968-byte target, with normalized instruction alignment improving from
221 to 233 of 446. Both changes are needed together: the product-only
control gives 1951 bytes and 215 aligned instructions, and the sample-only
control gives 1959 and 220. The same combined change in the infinite
laser owner regresses its 1843-byte candidate to 1839 and alignment
from 221 to 210 of 415, so that owner is restored. The original
line-laser frame, input pointer homes, and sampling-loop allocation
still differ. This is a partial source reconstruction, not an exact
owner.

`98f4248` recovers the shared laserNew length storage in EnemyBulletShooter:
its three length inputs alias the ordinary shot position at +8, and
its separate width is at +0x340. The line, infinite, curve and beam
parameter records use the corresponding named dimensions instead of
laser_new_arg_*; the line's positive end_distance bounds the distance
of its tip from the starting point. Preserve the ECL argument order,
including the beam's use of the third length input. The linked text,
data, relocations and function address map reproduce the preceding
line-rectangle checkpoint; rdata varies. The new types and field names
are source recovery, not additional matching bytes.

Rejected r38 controls: circle countdown and explicit angle bounds
retain 570/588; stepping the parameter itself instead gives 514/588.
The curved-node velocity snapshot and named translated offset give
1166 bytes, the copied sum 1180, and the scalar XY sums 1167,
against the retained 1164-byte candidate matching 962 bytes.
AnmVm::load_from's branch-local read and callback-data cursor put read
in its desired argument home but move the callback field pointer and
timer frame; the 650-byte result drops from 647 to 643 matching bytes.
Naming the callback field reference is neutral to that regression.
All those source controls are restored.

The final affected audit `.analysis/gpt-web-20261213-r38/final.json`
covers 374 owners: 325 exact, 33 incomplete and 16 mismatch. Only the
line rectangle extent changes among the 252 overlapping r37 results.
Every retained outcome reproduces the final incremental build, and
the linked text, data, relocations and function map agree with
laser-fields.exe. Eight numbered trial sources, logs and focused
reports remain under r38. No new strict local pass or Factory
acceptance is claimed.

The r37 checkpoints `32ce20c` and `ed116a7` recover the actual
scorefile section fields and replace the two complete overlapping
Scorefile/ScorefileData views with one owning type. The live object
has the file and decompressed-section pointers at +0/+4, five
0x5318-byte character records at +8, and its 0x42c-byte status
at +0x19f80, retaining the 0x1a3ac extent. The new fields follow
the offsets already established by the former shifted view.
Keep the name alias at +0x19f8c for do_score_name_entry's final
strcpy: accessing status.name there exchanges the SIB operands
at +0x447 and reduces its local comparison to 1459/1460.
The explicit status receiver is neutral to that regression; the
small name overlay restores the complete 1460-byte pass. The
original unlock_all out-of-bounds counter and difficulty
traversal are intentionally left unchanged, not reinterpreted
as additional valid records.

The final affected report `.analysis/gpt-web-20261213-r37/final.json`
covers 569 owners: 514 exact, 40 incomplete and 15 mismatch.
All 337 overlapping scorefile-checkpoint results survive. The
starting and final linked text, data, relocations and function
address map agree; rdata varies. The 850-byte character initializer,
145-byte file constructor, 374-byte section loader, 624-byte saver,
and 178-byte unlock_all keep their local passes.

Rejected r37 controls are under the r37 directory. InterpStrange1::step
(1232 bytes, 1113 matching) has 308/313 normalized instructions when
the this/cursor register identities are exchanged for diagnostics.
The separate mode pointer and component return restore ESI as this
but add another induction variable and change the return, giving
1255 bytes and 290/313 aligned instructions. Mode pointer alone gives
1256/257, the mode reference gives 1248/172, mode value 1245/172,
and the pointer-derived index 1284/245. Explicit self with the
original or revised countdown gives 1226 bytes; the component-only
return gives 1250/153. None is retained. The 1692-byte caller
step_interpolators remains exact. A typed piercing bullet pointer
reproduces the 37-byte failed control. Distinct raw damage in
step_logic gives 2199 bytes and 476/533 aligned instructions versus
2195 and 489; the named drop X accumulator retains 497/500.
Marisa's separate local/rotated beam position keeps 595 bytes and
reduces alignment from 98 to 96 of 149. The practice record reference
and loading-handle reload retain 1292 bytes but lose one aligned
instruction. All trial changes were restored. No new strict
local pass or Factory acceptance is claimed.

The r36 checkpoint `8d62fe4` recovers the world-matrix resolution
scaling in AnmManager::draw_3d (0x467410): use the actual matrix
receiver, capture the resolution mode before clearing the scale flag,
and share the Y scale writeback between the full and half-scale arms.
The candidate moves from 2308 to 2292 bytes against the independently
reviewed 2280-byte owner. Excluding its 24-byte dispatch table, the
normalized instruction alignment improves from 351 to 361 of 597.
The frame alignment and matrix-multiply import allocation remain open.
The explicit matrix-multiply function value is neutral. A scalar
texture ID in draw_3d_vertex_strip instead gives 1287 bytes and 159
aligned instructions against its 1280-byte, 160-instruction baseline;
restore that control. The 1896-byte draw_vm remains locally exact.

`2dc52d4` declares Camera's actual D3DXMATRIX view and projection
members, at +0x60 and +0xa0, retaining the 0x12c-byte extent.
The SDK camera and projection callers no longer need base-to-derived
pointer casts. The whole linked text, data, relocations and function
map reproduce the scaling checkpoint; rdata varies. The separate
raw and transformed corner arrays in write_sprite_corners__with_z_rot
are optimized to the existing 692-byte candidate; the named input
record copies instead give 820 bytes and 105/189 aligned instructions
against the baseline's 118. Neither is retained.

Other restored controls: the setup_special_anms filter return retains
682/693 bytes; the in-place circle offset in PosVel::step grows the
owner from 700 to 732 bytes. The direct guarded radius traversal
retains 109/119; its remaining differences are frame allocation and
loop alignment. Reload texture with a named image-data input and
late surface initialization gives 95 rather than the existing
99/101 bytes. No artificial frame locals or padding are added.

The final affected audit `.analysis/gpt-web-20261213-r36/final.json`
covers 399 owners: 352 exact, 33 incomplete, 14 mismatch. All 306
overlapping matrix-checkpoint results survive, and the final build
reproduces that checkpoint's text, data, relocations and function map.
Five numbered source trials and two retained builds are archived.
No new strict exact owner or Factory acceptance is claimed.

The r35 checkpoint `319d269` restores the indexed first season-level
scan in Gui::on_draw_2_body (0x428e70), with position initialization
before the color palette. Keep the second scan's existing pointer
traversal, as the target does. Use the boss timer's actual display
position for its two adjacent labels; the compiler still saves the
coordinates across the formatting call. The candidate moves from
3198 to 3184 bytes against 3187 and normalized instruction alignment
from 444 to 447 of 593. The index-only control gives 3196 bytes and
439 aligned instructions; branch-local coordinates on top of the
retained combination are neutral. Keep the simpler shared position.
The original position home at ESP+0x34 and candidate at ESP+0x54
remain different. All 412 other outcomes in the 413-owner
baseline/retained audit are unchanged.

The camera fog checkpoint declares the float/DWORD distance views
and packed color byte view at their actual offsets. The CameraSky
extent stays 0x1c; the stage rendering paths and STD fog-color copy
no longer need reinterpretation through raw pointers. The 137-byte
CameraSky addition, 88-byte constructor and 907-byte stage draw
owner retain their complete local comparisons. The linked text,
data, relocations and function map reproduce the HUD checkpoint;
rdata varies. The final scoped report
`.analysis/gpt-web-20261213-r35/sky-typed.json` compares 524 owners:
471 exact, 38 incomplete, 15 mismatch. All 413 overlapping outcomes
agree. No new strict exact owner or Factory acceptance is claimed.

Other controls are restored: the notice digit cursor/result is
neutral; extracting its digit-display helper produces 896 bytes
but reduces code alignment from 229 to 186 of 256. The title demo
stage cursor and ordinary delete are neutral at 1460 bytes; the
fallback runtime compound arithmetic retains 330/332. The existing
named ScreenEffect constructor is neutral at Stage::on_draw_03
1147/1144, and the complete effect constructor gives 1158 bytes.
The fog disc copy/subtract control remains 2172 bytes but reduces
alignment from 482 to 386 of 516. No constructor or frame workaround
is retained. The eight numbered trial sources and focused reports
are under r35; a premature audit after source restoration and an
audit with unannotated addresses were refused, and the valid
incremental reports supersede those attempts.

The r34 checkpoint `d3b0741` restores the independent punctuation
branches of the horizontal center/end alignment loops in
AsciiInf::draw_string (0x408650), captures scale Y before the scale
flag store, and retains the glyph width reference until publication.
The candidate owner changes from 2204 to 2176 bytes. Compare only the
code prefix for the instruction diagnostic: the candidate includes
three direct tables totaling 76 bytes, whereas the recorded 2128-byte
target boundary stops at the return. The target's compound dispatch
ownership still requires its independent review. Do not infer closure
from the extent change. The normalized code alignment improves from
364/463 to 427/463 instructions. Separate end-alignment branches give
2180 bytes and 411 aligned instructions; adding center branches gives
2180 and 421. Capturing both scale components with a width reference
gives 2176 and 424; retaining the X field reference gives 427.
The first combined end-branch/late-width-store control gives 2072
bytes and is not retained. The original still reads the sprite
address twice; the candidate coalesces those reads. Remaining
constant-register allocation and code extent differences are open.

`d5baed9` restores the signed 32-bit AsciiFont and AsciiAlign fields
in AsciiStr and AsciiInf, replacing the literal settings in Bomb, GUI,
menu and Popup callers. The string record retains extent 0x138,
font at +0x120 and alignment at +0x130/+0x134. The final linked text,
data, relocations and function map reproduce the retained ASCII
checkpoint; rdata varies. The 120-byte ASCII compaction tick and
551-byte season gauge retain their complete local passes.

Rejected smaller-owner controls: sharing four rectangle corner
scalars shrinks draw_rect from 835 to 760 bytes and reduces normalized
alignment from 171 to 119/218. Reloading the texture after Release
with delayed surface initialization produces 95 bytes rather than
99/101 and loses alignment. Explicit global screen-copy receiver
and slot indexing produce 118/119 bytes but omit the target's
frame slot and retain EBX as receiver; the actual request aggregate
produces 131 bytes with 24/42 aligned instructions versus 27 for the
121-byte baseline. All losing controls are restored.

The final affected audit `.analysis/gpt-web-20261213-r34/final.json`
covers 442 owners: 397 exact, 33 incomplete and 12 mismatch. Only
draw_string's extent changes in the 348-owner starting/retained
comparison. All 348 retained results reproduce the final build.
Seven numbered trials and the isolated retained/baseline builds
are archived under r34. No new strict owner or Factory acceptance
is claimed.

The r33 checkpoint `350b973` recovers the PlayerBullet enemy
reference as the existing four-byte EnemyRef, now in its own header.
The 13-byte homing initialization, 467-byte homing tick, 16-byte
sideways initialization, 375-byte sideways tick, and 52-byte
EnemyRef::get retain complete local passes. The linked text, data,
relocations and function map reproduce the initial image; rdata varies.

`8fcf558` recovers the curved-laser boss sprite input lifetimes:
select the height sprite before the width sprite, then fetch the boss
Y and X inputs before evaluating the dimensions. AnmLoadedSprite's
height is at +0x34 and width at +0x38; do not swap the identities of
the first and second lookups in the target. LaserCurveInf::sum_rect_damage
(0x439d60) advances from 1383 to 1397 candidate bytes against the
1410-byte original, with normalized instruction alignment improving
from 251 to 268 of 338. It remains incomplete. LaserCurveInf::on_draw
now uses the reconstructed RenderVertexPosition xyz/rhw view rather
than casting the homogeneous position to Float3; its full 1371-byte
local comparison remains exact.

The controls are archived under `.analysis/gpt-web-20261213-r33/`.
The first three sprite-input trials used the opposite dimension lookup
order, so their apparent line-laser alignment gains were not retained.
The isolated line control with the corrected order yields 1780 bytes
and 252/425 normalized instructions, against baseline 1803 and 248
(target 1815). The correct simple sprite capture yields 1855/243
for line, 1603/249 for infinite, and 1397/268 for curve; only the
curve version is retained. Corner delta reuse, manager traversal and
receiver variants all failed to improve the combined results.
The focused angle-wrap control in sht_on_tick_laser leaves 1522 bytes
and decreases alignment from 405 to 403 of 425. The laser-hit length
tail and delayed input declarations are neutral at 1404/1409.
Changing its line-intersection outputs to Float2 instead of the
original three-component temporaries decreases alignment to 248
of 336 from 281, with unchanged extent; the miss path copies the
bullet's Z as well as XY, confirming the three-component lifetime.
The curve rectangle cancel head-tail and short-run cleanup controls
also regress. All nonretained source changes are restored.

The final affected audit `.analysis/gpt-web-20261213-r33/curve-retained.json`
covers 395 owners: 350 exact, 34 incomplete, 11 mismatch. Compared
with enemy-ref-retained.json, only the curve damage extent changes;
all other 394 verdicts, extents, matched counts and rejection reasons
are unchanged. Thirteen numbered trials and both retained builds are
archived. The baseline image archive was refreshed from the
byte-identical linked text/data/reloc of enemy-ref.exe after trial12;
its debug/read-only data need not be identical to the original
archive. No new strict exact owner or Factory acceptance is claimed.

The r32 checkpoint `d056560` restores the guarded nonzero countdown
in the two screen-space vertex loops of AnmVm::update_special_vertices
(0x4632f0). The candidate remains 2097/2101 bytes; the normalized
code-only comparison (excluding the 33-byte dispatch suffix) moves
from 282 to 283 of 492 instructions. The circle-only control gives
the same aligned count; adding the arc restores another original
countdown branch. The separate 3D loop is unchanged. The original
complete dispatch ownership record remains authoritative. A combined
color capture and arc cursor control gives 2081 bytes and 283 aligned
instructions; color capture alone gives 2081 and 286, separate color
arms 2081 and 282. These increase the extent deficit. An iteration-local
circle pair cursor gives 2065 and 274; named segment counts give 2097
and 281. All those controls are restored.

`eb55734` recovers the fog quad as the same 80-byte untransformed
quad type used by its nine anchored vertex-buffer copies. The
1985-byte setup_vertex_buffer and 1896-byte draw_vm retain their
complete local passes. The member offset is unchanged; the nine
array-to-quad pointer casts are gone. The linked text, data,
relocations and function map reproduce the countdown checkpoint;
rdata varies. Relative to the starting image, the 18 changed
non-common-relocation code bytes all belong to update_special_vertices.

Gather tick remains 1978/1973 bytes and 410/459 normalized instructions.
The SDK center additions with a captured frame give 1974 and 405,
the vector center expression 1975 and 372, and the in-place
complement with a delayed third-child flight-time store 1974 and 383.
The isolated frame capture is neutral. The UI effect initialization
callback local is neutral at 175/180; the corner scale products and
SDK position additions are neutral at 1126/1122. All losing controls
are restored. The short title interruption and ANM preload owners
still lack the original frame allocation; no dummy local is justified.

The final affected audit `.analysis/gpt-web-20261213-r32/quad-typed.json`
covers 358 owners: 321 exact, 27 incomplete and ten mismatch. All
295 overlapping prior render checks and all 358 retained countdown
results agree. The eleven numbered trials and two retained builds
are archived in r32. No new strict exact owner or Factory acceptance
is claimed.

The r31 checkpoint `154fc29` unifies the allocated replay header with
its actual fields and types the stage snapshot pointers. RpyHeader
has extent 0x24, USER offset at +0xc and compressed length at +0x1c.
The original header constructor identity is retained. The replay
initialize, file reader and start_stage remain locally exact at
1309, 524 and 227 bytes. The linked text, data, relocations and
function map reproduce the starting image; rdata varies.

The retained save control reloads the file header receiver between
the size, compressed size and USER offset writes. ReplayManager::save
(0x448400) advances from 2052 to 2058 bytes against the 2061-byte
target, and the normalized alignment improves from 554 to 556 of
567 instructions. The remaining header difference is the target's
load of the stored compressed size instead of the candidate's local
value. Counter-field references alone are neutral; combining them
with the partial header reload gives the same result as the isolated
header change. All-header reloads produce 2069 bytes and 498 aligned
instructions. Using the stored payload size for both USER offset and
file output also gives 2069 bytes but only 444 aligned instructions.
Retain the 2058-byte checkpoint rather than those regressions.

The spell card page (0x452c30) remains 1016/1011 bytes and 242/265
normalized instructions. Character-base and ones-index controls
give 994 bytes with 206 aligned instructions together, 994 with 205
for the character base alone, and 1012 with 239 for the digit index
alone. The sky color cursors leave 1635 bytes but reduce alignment
from 382 to 381 of 407; the alternate completion branch produces
1636 bytes and 370. Moving the actual QPC sample to the get_runtime
caller produces 313 bytes versus the existing 330/332 strict
comparison. All losing controls are restored.

The final affected audit `.analysis/gpt-web-20261213-r31/final.json`
covers 277 owners: 251 exact, 21 incomplete and five mismatch.
Only the retained save extent differs from replay-typed.json.
The final text, data, relocations and function map reproduce trial7;
rdata varies. Nine numbered trials and the typed replay build are
archived under r31. No new strict exact owner or Factory acceptance
is claimed.

The r30 checkpoint `6c6c590` recovers the zero origin's lifetime
across each of the main and subseason option creation loops, the shared
preferred-position value, and the unsigned bounds on the unused-option
sweeps. PlayerInner::repopulate_options (0x4440e0) grows from 2178 to
2231 bytes against 2244, and normalized instruction alignment improves
from 241 to 246 of 509. The target initializes each zero vector before
its loop, and the sweep uses JAE for the unsigned upper guard. The
299-owner before/after reports differ only in this incomplete extent.
The separate zero-origin control gives 2210 bytes and 241 aligned
instructions; boolean focus indexing with unsigned sweeps gives 2210
and 244, while unsigned sweeps alone give 2178 and 243. A subsequent
shared creation/cleanup cursor gives 2240 but loses alignment (229);
do not retain that length-only result. The target still has an ESP
aligned frame rather than the candidate's EBX-aligned frame.

`af28b71` recovers the packed 16-bit A4R4G4B4 pixel view in TextHelper,
removing the five raw word pointer casts without changing the retained
linked code. The neighbor-pixel value control gives 935 bytes and
183/330 normalized instructions, worse than 933 and 187; the left-only
value control is neutral. Both are restored. The scalar planar
distance trial in compute_damage_to_enemy grows 767 to 787 and
reduces alignment from 112 to 111 of 216. The saved flags/explicit
shape block is neutral, and a shared circle-rectangle result shrinks
the owner to 738 with 92 aligned instructions. Bullet destroy_all's
manager-relative sentinel and array base controls retain 297/300
but lose instruction alignment (62 to 45 of 70). These are restored.

The final affected audit `.analysis/gpt-web-20261213-r30/final.json`
covers 403 owners: 358 exact, 34 incomplete, 11 mismatch. Every
overlapping 299 outcome reproduces the retained option checkpoint.
Linked text, data, relocations and function map reproduce trial4;
rdata varies. Seven numbered source trials and complete incremental
reports are archived under r30. No additional strict exact owner or
Factory acceptance is claimed.

The r29 checkpoints `20ef0d7` and `9fc4e90` recover ItemList's
initialization and insertion operations and the attraction speed input
before changing the item state. ItemManager::on_tick_body (0x42f4e0)
shrinks from 3116 to 3112 bytes against the 3100-byte target. With the
64-byte dispatch suffix excluded, the normalized alignment improves
from 571 to 573 and then 574 of 614 instructions. The latter is the
original speed calculation before the ITEM_STATE_ATTRACTED store.
Keep the original item animation table's array type and symbol: a
named record changes its identity and makes Item::init_anm match
109/125 instead of the existing full 125-byte pass. That control is
restored. The 259-byte destroy_all, 44-byte release, 665-byte
collect_power and 125-byte init_anm owners retain their local passes.

`58096fc` recovers the popup's unsigned byte glyph indices and a
read-only digit cursor. Its 240-byte generate_small_score_popup and
342-byte tick remain exact locally. PopupManager::on_draw remains
1087 bytes against 1086. Named player and digit count inputs give
1098 bytes and 138/241 aligned instructions; the spacing lifetime
control is neutral. Explicit fade thresholds give 1098 and 142,
whereas the player-cache/UV control gives 1087 and 133, and the
width/time control gives 1098 and 138. All those controls are restored.

The 800-byte infinite-laser tick remains 792 bytes with 198/199
normalized code-prefix instructions aligned: the empty-list path
still bypasses the original's shared null check and loop alignment.
A direct boss traversal gives 788 bytes and 187 aligned instructions;
changing the shared EnemyRef::get return to break instead produces
a 50-byte owner versus the existing 52-byte exact one. A local
pointer rebind across get_boss is neutral. Do not repeat these forms
or remove the already reviewed callee visibility. The two named
item animation VM receiver controls leave spawn_item at 805/812.

The final scoped audit `.analysis/gpt-web-20261213-r29/final.json`
covers 413 owners: 364 exact, 36 incomplete, 13 mismatch. All 411
overlapping retained results agree. The final image reproduces the
retained trial's text, data, relocations and function map; rdata
varies. Relative to the r29 starting image, all changed text bytes
outside common relocation fields are in ItemManager::on_tick_body.
Seven numbered trial batches and the two item type/list builds
are archived in the r29 directory. No new strict owner or Factory
acceptance is claimed.

The r28 checkpoint `4a8ba05` recovers the separate byte-channel results
of billboard fog's solid-color tint. Capture the untinted alpha before
the remaining RGB channels. The code-prefix diagnostic advances from
382/427 to 399/427 normalized instructions, excluding the candidate's
16-byte switch table. The candidate extent changes from 1736 to 1740
against the recorded provisional 1735-byte original boundary; do not
treat this diagnostic as an exact byte gain. The original has a four-entry
dispatch table at 0x466ee8 outside that recorded boundary. No boundary
or Oracle rules were modified. The 150-owner baseline and retained
reports differ only in this incomplete extent. Explicit independent
tint temporaries are neutral; all-channel locals in RGBA fallback order
give 1756 bytes and the same diagnostic alignment. Green/alpha-only
locals give 1736 bytes with 379 aligned instructions; integer channels
give 1704 bytes with 345. Reversing the final gradient publications
is neutral. All losing controls are restored.

`4a59315` recovers the packed ANM texture identity shared by the loaded
sprite and the render cache (signed slot above bit 7, entry in the
low byte, cache sentinel -1). Preserve scalar extraction for the
strip/fan and text consumers: a struct-valued local there changes
register selection and reduces their matches, including fan 309 to 281
and strip 316 to 311. With the scalar locals restored, the complete
linked text, data, relocations and function map reproduce the fog
checkpoint. The affected 295-owner report
`.analysis/gpt-web-20261213-r28/final.json` has 266 exact, 21 incomplete
and eight mismatch. All retained results reproduce the final build;
rdata varies.

The old snapshot experiment from `b2c0021` was reopened privately.
The entry parameter reference and separate source local reproduce its
463-byte, 121/125 instruction diagnostic against the 464-byte target.
A named sprite reference or separate sprite pointer/index gives 467
bytes and 112 aligned instructions; the entry-field reference gives
462 bytes and 117; moving the source before the slot gives 463 bytes
and 118. None closes the remaining entry/source allocation. The
experimental branch stays separate; main restores the 443/464 strict
comparison. Trial sources, images and focused reports are under the
r28 directory. No new exact owner or Factory acceptance is claimed.

The r27 checkpoint `fc525d3` restores the second segment's shared
orientation deltas in segments_cross. The complete candidate extents
remain 863/860 (segment intersection) and 2148/2168 (rectangle pair).
Normalized instruction alignments advance from 120 to 126 of 216,
and from 325 to 328 of 476, respectively. The first-line intersection
owner remains locally exact at 982 bytes; line_rect retains 707/947.
All 303 collision and combat guard results survive. The explicit first
delta alone and both deltas together instead shrink the segment to
842 bytes and rectangle pair to 2142; despite the segment's improved
alignment, the rectangle caller regresses. The independent const-delta
control reproduces that failure. Adding a named slope numerator and
bounding radii gives 841/2142. The line_rect distance locals lose its
947-byte boundary (940); the rectangle endpoint references produce
2149 bytes and reduce its alignment to 285. These controls are restored.

`6be5cff` recovers the runtime loading-effect handle as AnmId in Config,
with the persisted version field still at +4 and extent 0x68. It removes
integer/handle casts from the stage and menu callers. The complete linked
text, data, relocations and function map reproduce the collision
checkpoint; rdata varies. The 577-owner guard includes configuration,
menu and gameplay callers. The final incremental replay
`.analysis/gpt-web-20261213-r27/final.json` checks 603 related owners:
540 exact, 45 incomplete, 18 mismatch. All overlapping 577 outcomes
survive. Player option cursor and direct VM-store trials produce
495 and 485 bytes respectively; the latter is neutral. The BGM
preload-gate form leaves its 473-byte candidate unchanged. All are
restored. The final build reproduces the retained linked image outside
rdata. No new strict owner or Factory acceptance is claimed. Eight
trial batches, sources, images and reports are under the r27 directory.

The r25 checkpoints `c513634` and `2e18ea5` close the season gauge
(`Gui::update_season_gauge`, 0x42c600) locally: retain the captured
season power for the threshold scan and the full-gauge test. Using the
exclusive upper bound SEASON_LEVEL_MAX + 1 rather than the inclusive
last threshold recovers the final two bytes. The complete owner is
551/551 bytes with 25 linked fields, up from an incomplete 596-byte
candidate. The 266-owner comparison advances from 244 exact to 245
exact, with every other result unchanged. Evidence is
`.analysis/gpt-web-20261213-r25/gauge-exact.json`.

The r26 checkpoint `af13fcb` resolves the inherited dirty trial: the
boss star handles are one ten-element array at +0xdc. Preserve the
separate last-element clear in release_stage_files. The unchanged
linked text and 266-owner comparison establish that layout recovery;
the inherited life-value cache was not retained. The initial patch is
saved in `.analysis/gpt-web-20261213-r26/inherited.patch`.

`dbf8b7a` recovers the successful dialogue path in Gui::on_tick_body:
keep the message that ran for its timer, but reload msg on termination.
The target writes the integer before the fractional value for whole
frames and in the opposite order for scaled frames. The candidate
now uses the run result's zero for the speed-index reset and the
success fall-through before the deletion block. The normalized
instruction alignment improves from 579 to 582 of 1022 with the same
4449-byte extent (target 4469); this is a partial reconstruction, not
a strict byte gain. Receiver register and remaining timer ordering
still differ.

Rejected r26 controls include the isolated life cache (4445 bytes,
571 aligned instructions), position snapshot (4475, 568), marker
cursors (4449, 575), bar manager helper (4418, 584), paired position
objects (4471, 568), rotated marker value (4475, 573), delayed bar
binding with lookup break (4468, 578), explicit manager refresh
(neutral to that control), and the lookup/vector combination (4471,
576). A cached message on both paths shortens to 4433 and incorrectly
omits the deletion reload. The in-place timer helper gives 4449 with
577 aligned instructions. The BGM preload accessor, option delta
local, and player bullet corner bypass leave their prior results
unchanged; the text font pointer reduces draw_text from 255 to 234
matching bytes. All losing trials were restored. The complete trial
sources, build logs and reports are in the r25/r26 analysis folders.

The final r26 affected comparison `.analysis/gpt-web-20261213-r26/final.json`
covers 271 owners: 247 exact, 17 incomplete, seven mismatch. All 266
guard results survive, including the 551-byte season gauge and the
4780-byte dialogue interpreter. The final text, data, relocations and
function address map reproduce the retained trial; rdata varies.
No new strict owner or Factory acceptance is claimed for r26.

The r24 checkpoints `6bceb79` and `54b33d9` recover the ECL context
list initialization, insertion and unlink operations, the existing
PosVel mode mask, and paired untagged stack-word operations for frame
entry and return. Preserve the original list type's symbol identity.
The 196-byte context reset, 197-byte run_ecl, 176-byte create_async,
66-byte stack enter and 37-byte stack return remain locally exact.
The 175-byte integer argument helper was already exact at the starting
checkpoint. Both source checkpoints reproduce the starting linked
text, data, relocations and function address map; rdata varies.

The upper dispatcher remains 21408 bytes, with switch mapping still
unresolved. The new locating script `.analysis/gpt-web-20261213-r24/cases.py`
reads the actual linked dispatch table and compares normalized instruction
sequences by contiguous case span. The baseline sums are 4040/4473
(upper) and 1522/1607 (lower); these are diagnostics, not exact byte
comparisons or complete control-flow proofs. The upper shooter reference
control shrinks the owner to 21392 and loses global instruction alignment;
the line-origin reference recovers the 702 span but reduces the case sum
to 4030 and the owner to 21396. The rank count pair retains 21408 but
changes cases 556 and 703, losing two aligned instructions. Moving ADD's
shared source label is neutral; independent arithmetic pushes expand
the lower owner from 7042 to 7138. The explicit SETF pop and MOD writeback
also fail to improve the lower comparison.

The call_sub frame-base control leaves 611 bytes but reduces normalized
alignment from 136 to 128 of 177 instructions. The argument cursor reuse
is neutral. All-frame raw pushes, root-only pushes, shared-prefix pushes
and root-marker push produce 621, 611, 624 and 626 bytes respectively,
with worse alignment. Retain push_raw only in the already matching frame
entry routine, paired with pop_raw in frame return. Gather branch writeback
grows from 151 to 164; the snapshot discriminator local gives 234/235
bytes and field reorder is neutral at 227/235. All losing controls are
restored.

The final affected audit `.analysis/gpt-web-20261213-r24/frame-retained.json`
covers 459 owners: 408 exact, 37 incomplete, 14 mismatch. Every verdict,
extent and matched count reproduces `ecl-retained.json` and the r21 scope.
Trial sources, builds, case reports and images are in the r24 directory.
There is no new local exact owner or accepted Factory result.

The r23 checkpoints `457ad50` and `c7a302f` recover two real object
layouts without changing linked code. RenderVertex044 uses the existing
XYZ/RHW position type (stride 0x14, diffuse at +0x10); the untextured
primitive polar-offset calls no longer need pointer casts. Reimu's orb
contains PosVel directly at +4, with the orbit translation in velocity
at +0x38 and total stride 0xd8. The former start_pos overlay is not an
independent field. The orb's start, finish, finish_all and cancellation
owners retain their local exact results (263, 205, 351 and 155 bytes).
The large orb update and bomb tick remain at 959/1148 and 937/1145.

Rejected r23 controls: swapping just the circle X operands in PosVel
leaves 696/700; SDK addition into pos grows to 732, and the reversed
vector expression reduces matches to 671/700. Piercing's offset/reference
form shrinks to 37/39. The title first-show slot reuse falls from 3963
to 3930/3964. LaserLineInf's origin/acceleration variants grow to 1476
or 1477 against 1473; the extra-drop X ordering leaves 497/500 unchanged.
Bullet::on_tick spawning SDK addition grows from 1568 to 1668 against
1592, and explicit half-step continuations produce 1580 and 1572 but
reduce normalized alignment from 312/347 to 295 and 297. The renderer's
wide channel locals regress from 328/420 to 301 and shrink to 1892;
the orb's temporary movement pointer shrinks its owner to 1136 without
improving normalized alignment. All these controls are restored. The
primitive angle local also produces no gain. Do not repeat them merely
to change the candidate extent.

The affected replay `.analysis/gpt-web-20261213-r23/orb-retained.json`
reports 458 owners: 407 exact, 38 incomplete, 13 mismatch. The primitive
checkpoint's 190-owner report is preserved in `primitive-retained.json`;
all overlapping results agree. Linked text, data, relocations and address
map reproduce the original r23 baseline; rdata varies. No additional
strictly matching bytes, new local exact owner or Factory acceptance is
claimed. Seven incremental trial batches, source copies and linked
images are saved under the r23 directory.

The r22 checkpoints `35712d2` and `cc4f34c` recover two independent
source inputs. ReplayManager::on_tick_record (0x447fd0) captures the held,
rising and falling words in a frame record before publishing them, and
converts the FPS sample to a full integer before storing its byte. Its
extent increases from 281 to 288 against 337 original bytes; normalized
non-NOP instruction alignment improves from 42 to 48 of 87. The original
aligned frame, receiver register and held-input stack home remain open.
Render_sprite_2d (0x465280) saves the color flags for both dispatch and
gradient selection. This restores the original 0x14-byte frame, the
flags spill at EBP-0x14, the branch direction for color_1/color_2 and the
saved flags reload before the final alpha clamp. The owner remains 1936
bytes against the recorded 1937-byte target boundary, and the diagnostic
alignment improves from 318 to 328 of 420 target code instructions
(candidate code prefix excludes the 16-byte switch table). The parent
color channel homes and complete switch boundary remain unresolved.

The character-select controls split the initial animation run between
the creation and existing-VM branches. All three forms recover a shared
call tail, but keep the indexed ANM slot address across the badge paths
and shrink the candidate from 2124 to 1992 bytes against 2096. Despite
higher diagnostic alignment (491 to 516 in the code-prefix comparison),
they are not retained. A badge helper, the screen-copy receiver helper,
the blur below-pixel input and the renderer's separate channel assignments
do not improve their owners. The no-set-death timer fractional accumulator
grows from 305 to 307 bytes against 301 and loses normalized matches.
These trials are all restored.

The final affected replay in `.analysis/gpt-web-20261213-r22/final.json`
covers 283 owners: 251 exact, 26 incomplete and six mismatches. Only the
recording owner's extent differs from `replay-baseline.json`; all 150
render guard results reproduce `render-retained-expanded.json`. The
earlier 600-owner replay-retained report also preserves all 459 prior
r21 results. No new strict pass or Factory acceptance is claimed. Trial
sources, linked images, incremental build logs and focused reports are
in the r22 directory.

The r21 checkpoints `802be68` and `d4502ab` recover the length-prefixed
ECL call-name view and snapshot handle fields (13-bit slot, 18-bit
serial, one snapshot bit), respectively. The call argument layout is
expressed with the actual record offsets; the three intrusive lists in
AnmVm::load_from use the existing initializer. Preserve the heap snapshot
field assignment and the existing fast-pool expression: using the bitfield
assignment for both paths adds an unsupported slot mask and grows the
235-byte allocator to 243 bytes. The allocator remains 227/235, load_from
647/650, and store_snapshot_of_vm locally exact at 216 bytes.

The ECL upper interpreter remains 21408 bytes, the lower interpreter
7042/7046, and call_sub 611/632. The argument-offset expression based on
`i` grows call_sub to 622 but lowers normalized non-NOP instruction
alignment from 136 to 122 of 177 original instructions. Do not retain it
merely for closer extent. Both ECL source changes in the first checkpoint
preserve the linked code.

Item attracted-motion SDK addition (3124 bytes), direct vector result
(3128), and autocollect SDK scale/add (3128) lose normalized instruction
alignment against the 3100-byte target (567, 563 and 563 of 614 versus 571
for the 3116-byte baseline under the r21 diagnostic). The independent
Enemy effective-damage variable grows step_logic to 2199/2207 and reduces
alignment from 489 to 476 of 533. The player bullet age guard leaves
856/861 unchanged; the explicit BGM character loop fails switch alignment,
and the ANM texture receiver experiment shrinks the candidate to 95/101.
All these controls were restored. A header-dependent incremental build
was interrupted and successfully resumed from its existing cache.

The final affected replay in `.analysis/gpt-web-20261213-r21/final.json`
covers 459 owners: 408 exact, 37 incomplete, 14 mismatch. Every result
matches `snapshot-retained.json`; linked text, data, relocations and the
function address map are identical to the retained checkpoint. Rdata
varies. Both checkpoints are source-semantic recoveries, not additional
strictly matching bytes or new Factory acceptance. The local reports,
trial sources and incremental build logs are under the r21 directory.
The r20 checkpoints `28dfcfd` and `64da4e4` recover the common hit
statistics result in EnemyData::step_logic and the active-enemy iteration
cursor/methods in EnemyManager. The 2195-byte boss candidate remains
incomplete against 2207 original bytes; the normalized non-NOP instruction
sequence alignment improves from 484 to 489 of 533 original instructions.
The life-pointer controls grow to 2211 and reduce alignment (476 with the
statistics change, 471 alone), so retain only the common statistics result.
The named ECL allocation table control does not improve the 522/523-byte
loader. The iteration recovery follows the writes to manager +0x15c at
0x44713d and 0x4471bd in the sideways-shot callback; its 375-byte owner and
seven linked fields remain locally exact. Do not add a null-head guard
without evidence: the original dereferences the first node directly.

The final affected comparison in
`.analysis/gpt-web-20261213-r20/final.json` covers 446 owners: 395 exact,
37 incomplete and 14 mismatch. All per-owner results from the preceding
425-owner comparison are unchanged. The restored build reproduces the
iterator checkpoint's text, data, relocations and function address map;
rdata differs. Gather mode 0 split assignment (149 bytes), separate result
(151), conditional expression (164) and pointer/countdown (155) controls
are restored to the 151-byte baseline (146 original); none resolves the
counter allocation and result-slot reuse together. Source snapshots,
build logs and scoped reports are under the r20 directory. No new exact
owner or Factory acceptance is claimed.

The r19 checkpoints `f735a74` and `816cb51` close Item::collect_power
(0x430100, all 665 bytes and 33 linked fields under local comparison) and
improve ItemManager::on_tick_body from 3132 to 3116 bytes against 3100.
The latter remains incomplete; its normalized code instruction diagnostic
increases from 570 to 572. The 425-owner affected replay in
`.analysis/gpt-web-20261213-r19/rising-retained.json` gives 377 exact,
35 incomplete and 13 mismatch. Only the active tick owner's extent changes
from the pickup checkpoint. The final guard reproduces the retained linked
text, data, relocations and map; rdata differs. See
[the item follow-up](knowledge/item-tick-inputs.md#2026-12-13--common-power-pickup-continuation-and-rising-motion).

The upper ECL shared interpolation completion helper gives case 434 a
374-byte extent (target 380, previous 389), but reduces the global dispatch
comparison to 78/702 from 559. The explicit common label gives 21344 bytes
and only 39 matching dispatch entries. Both are rejected. The file-selection
restart helper brings call_sub to 626 bytes but reduces diagnostic
instruction matches from 136 to 114. Snapshot callback reference and typed
piercing subobject controls lose their preceding matches or extent. Replay
name copy, sound string copy and line movement controls are restored.
All eight trial batches and source snapshots are under the r19 directory.
Keep the existing interpreters and the new pickup exact result.

The r18 checkpoints `afd71b9` and `ed5b9fe` recover the spellcard state bits and the popup quad XYZ view. The affected replay in `.analysis/gpt-web-20261213-r18/final.json` reports 305 exact, 35 incomplete, and 8 mismatch across 348 owners. Text, data, relocations and the function address map are unchanged. The rdata section differs; full executable equality is not asserted. No new exact owner is claimed.

Do not replace the two separate flag clears in Spellcard::start: that trial reduced the exact 1007-byte owner to 991 bytes. The Gui flag substitutions also changed 659 bytes of Gui::on_tick_body without resolving its incomplete verdict, and were restored. Popup digit fade counters reached the 1086-byte target extent but only matched 379 bytes; reject that length-only result. Mixed-shape damage query argument sharing reduced the 767-byte candidate to 725 (target 774); negative guards grew it to 785. Both were reverted. Other rejected experiments are in the r18 analysis directory (BGM preload, text alpha blur, HUD score, item collection, title key configuration, and ANM preload). Preserve the original forms unless new evidence supports a change.

The r17 checkpoints `7d064bb` and `9efff1c` recover byte-buffer input
and serialized child record traversal in ANM snapshot serialization.
The 361-byte writer and 286-byte tree reader retain their local exact
results; load_from remains 647/650. The 207-owner comparison in
`.analysis/gpt-web-20261213-r17/tree-retained.json` gives 177 exact,
21 incomplete and nine mismatch, unchanged from the byte-input report.
Linked text, data, relocations and mapped addresses reproduce the starting
image. Neither checkpoint adds matching bytes.

The r17 StageInner::run_std timer experiment with the fractional value
loaded before the speed check restores the compound extent to 3204 bytes,
but the second dispatch remains two bytes early rather than four; its nine
case offsets still differ, and same-offset normalized instruction matches
fall from 398 to 388. The EH field remains unresolved. Do not retain that
extent-only control. Branch-local writes reach 3208; the increment helper
and nested timer form return to 3200. Player bullet do/while and explicit
visible continuation leave 856/861 unchanged; the independent snapshot
read cursor changes load_vm_tree to 298 bytes and is restored. PosVel
orbit helpers, enemy timer pre-read and snapshot generation locals also
fail. All source trials are archived in the r17 directory. Main is clean.
The laser rectangle manager copies all three words into cancel_pos_2 even
though the virtual predicates read only XY; do not discard that third word.

The r16 source checkpoints `bef660a` and `69d4d59` recover the eight-byte
ANM script table entry and the sixteen-byte ECL saved call frame respectively.
The 734-byte setup_entry owner remains locally exact. The 361-owner affected
report `.analysis/gpt-web-20261213-r16/final.json` gives 317 exact, 27 incomplete
and 17 mismatch. The starting text, data, relocations and function map are
reproduced; neither checkpoint earns additional strict matching bytes.

The r16 ECL argument-index/frame-offset reuse and context swap control
reaches 626 bytes in call_sub (target 632) but reduces normalized instruction
matches from 136 to 120. Restoring a saved-frame aggregate at RETURN changes
the lower interpreter to 7026 bytes; direct floating-word restoration retains
7042 bytes but breaks the matching RETURN sequence. The upper moveCurve
interpolator member-pointer control shrinks case 434 from 389 to 375 bytes
(target 380) while reducing reviewed dispatch matches from 559 to 78. These
controls are restored. Other rejected trials cover rectangle corner records,
option offset conversion, enemy list cursor reuse, ANM loader counts, and
runtime sample storage. Source snapshots and local reports remain in the
r16 directory. Do not count the independently observed pre-existing 142-byte
ZunAngle subtraction pass as new credit. Main has no unfinished source edit.

The r15 damage-source flag recovery declares the active, circle and bomb
fields and uses them for reads and single-bit writes across Player,
PlayerShot and BombMain. The combined affected report
`.analysis/gpt-web-20261213-r15/writers.json` reproduces 232 exact,
28 incomplete and 12 mismatch results. Linked text, data, relocation
section and the function map are unchanged from the starting image.
This is source representation recovery, not additional matching bytes.

The r15 by-value snapshot cursor reduces the reader to 642 bytes but loses
its required stack homes. The snapshot copy argument-order trial stays at
463 bytes and is restored; the experiment branch remains available. The
EnemyDrop translation helper, explicit laser-radius traversal, texture
reload helpers, HUD digit cursor, Player iteration record, shared damage
query input references, and curve rectangle cleanup variants are rejected.
The upper ECL offset-reference trial expands the owner to 21424 bytes.
The heap snapshot handle local changes its extent to 233 bytes. All
failed variants are archived in `.analysis/gpt-web-20261213-r15/` and
restored before the retained flag commits. Do not repeat these equivalent
expression controls; seek independently supported control flow or data
lifetime changes.

The r14 checkpoint `a08dcdd` recovers the actual planar rectangle
cancellation parameter as `const Float2 *`. Aya and Marisa retain the
shared three-word laser cancellation record through `BombCancelSize`;
the ECL caller already uses its planar scratch value. The 272-owner
incremental report `.analysis/gpt-web-20261213-r14/planar-retained.json`
reproduces 232 exact, 28 incomplete, and 12 mismatch results. Linked text,
data, relocations, and mapped addresses reproduce the starting build.
This is a source-type recovery, not new matching-byte credit.

The r14 motion controls are restored: the Bullet tick partial HIT/state-5
join reaches 1580 bytes but reduces the normalized instruction diagnostic
from 313 to 296 matching instructions; the combined movement control reaches
1588 bytes but also regresses the diagnostic. The explicit shared ADD/NOT
ECL control reaches 7078 bytes, rather than the target 7046. The Player
mixed-shape collision parameter join shrinks the damage query to 738 bytes.
Marisa's componentwise beam position trial reaches 603 bytes but breaks the
283-byte rectangle cancellation exact result. Do not retain these merely
for improved extent. The final guard report in the same directory verifies
restoration of the four exact collision/cancellation owners, the 1568-byte
Bullet tick, and the existing interpreter and damage-query boundaries.

The r13 source
checkpoints `f51bdd9`, `5ded32c` and `b6aeccd` close
`Bullet::check_player_collision` (0x4124b0): the independent 448-byte owner
and all 15 linked fields pass complete local strict comparison. The actual
planar hitbox type recovers four stack displacements; the inline displacement
helper recovers the extent and 444 matching bytes; the shared return label
recovers the final four branch displacements. The 272-owner affected audit
`.analysis/gpt-web-20261213-r13/collision-exact.json` retains all other 271
results (232 exact, 28 incomplete, 12 mismatch). The selected frontier is
updated, with no Factory acceptance claimed. See [the collision closure](knowledge/player-context-trials.md#2026-12-13--planar-bullet-hitbox-and-common-return).
The r13 snapshot texture-key and reference variations, interpolation axis
cursor, damage shared-result/XY projection and piercing address controls
are restored. They do not close their owners. The snapshot experiment branch
remains available; the main source and incremental build are clean.

The earlier damage-source
checkpoints are `284e6ee` and `1db8f99`, recovering damage-source
shape dispatch and its common successful-hit continuation in
`Player::compute_damage_to_enemy` (0x445a30). The candidate moves from
744 through 756 to 767 bytes against the fixed 774-byte target. Normalized
instruction-sequence matches increase from 77 through 108 to 112. This is
source/CFG progress, not strict matching credit: the owner remains incomplete.
The 272-owner affected reports `damage-retained.json` and `hit-retained.json`
in `.analysis/gpt-web-20261213-r11/` retain 231 exact, 29 incomplete and 12
mismatch; only the active owner's extent changes. No unfinished source edit.
Keep the existing frontier until a complete comparison permits ratcheting.

The earlier curve-state checkpoint `fa72caa` restores the 1,164-byte
original extent of `LaserCurveNode::get_state` (962 matching bytes; thirteen
bound linkage fields). Its selected frontier is retained by `cb8b778`.
The r11 curve scalar, shared-vector, SDK scaling and in-place sum controls
all lose that extent (or leave the prior residuals unchanged). The damage
predicate helper also removes the annotated standalone candidate through
LTCG, and must not be retained. Failed loader, intersection, snapshot and
bullet-cancel trials are archived alongside the incremental reports in
`.analysis/gpt-web-20261213-r11/`. For the damage owner, next investigate
real enemy-ID and rectangle-pointer lifetimes across the four collision paths
and the common hit callback; preserve the new success continuation.

## Snapshot input lifetime experiment

The r12 local branch `gpt-web/snapshot-input-lifetime-r12` (`b2c0021`)
recovers the pause snapshot's original 0x30-byte frame and observed stack
homes. Its 463-byte body aligns 121/125 normalized instructions against the
464-byte target. It remains incomplete and must not replace main's
443/464-byte mismatch. See [the experiment](knowledge/pause-menu-compiler-context.md#2026-12-13--recovered-snapshot-input-storage-experimental).
The main source and build are restored. The r12 damage-source scalar
projection, shared collision-result, explicit duplicate-hit guard and
upper ECL 401 XY/Z separation trials are rejected. The source snapshots
and reports are in `.analysis/gpt-web-20261213-r12/`. The final 233-owner
local report preserves all preceding results, with 208 exact, 16 incomplete
and nine mismatch. Continue with the existing 767-byte damage owner or
the snapshot branch's last load-scheduling difference.

## Recent source checkpoints and rejected controls

The recent Web sessions preserved the exact ANM interpreter, bullet transform
interpreter and existing ECL argument getters while recovering the packed
anchor operand, enemy flags, fan radial storage, player bullet flags, saved
bullet motion, ECL local words and file payload views, and ANM RGB arguments.
The newest 241-owner affected report is
`.analysis/gpt-web-20261213-r9/retained.json`: 206 exact, 24 incomplete, 11
mismatch. All 209 overlapping prior results, sizes and matching counts agree.
Two three-byte vertex constructors exchanged linked locations, changing two
raw CALL displacement bytes in their initializers; both constructors and
initializers remain locally exact. `final-guard.json` reproduces the retained
linked text, data, relocation section and function map after the final rejected
trials. No new exact owner is claimed.

Do not repeat the recent equivalent-expression controls. The r4 Player move
variant (`Player.trial5.cpp`) matches 1123/1676 bytes versus 1036/1676, but
introduces 15 newly differing bytes and fails the frontier. The r8 nested
zero-horizontal control gives 1672 bytes with a better instruction-sequence
diagnostic, not a strict pass. The r8 ECL file-manager activation helper
increases call_sub to 635 bytes (target 632), but regresses register allocation.
The r9 shared upper-ECL integer argument, scalar angle store helper and
vector move position controls do not repair the dispatch. Its real damage
lifetimes trial changes step_logic to 2194 bytes (target 2207). Runtime's
counter/elapsed union exchanges both stack homes, and its enclosing record
adds a security cookie. Fan's named per-axis sums and compound origin change
fail to repair its three operand-order differences. The snapshot bitfield
construction remains 227/235. All are restored. See
`.analysis/gpt-web-20261213-r{4,8,9}/` for actual trial sources and reports.
Prioritize a new native lifetime or control-flow hypothesis rather than
further representation-only commits or repeating these controls.

## Resume from the live build

Keep `build/reference-candidate/`. An earlier incremental replay in
`.analysis/gpt-web-20261213-r2/final.json` covers **331 selected owners**:
**291 exact, 33 incomplete, seven mismatch**. `final-scope.txt` combines
the affected ANM and game-thread scopes. Their complete normalized owner
reports and the entire `.text`, `.data` and `.reloc` sections reproduce
the retained checkpoints. The full ANM script interpreter (`0x45f980`,
14,177 bytes) remains locally exact. The preceding 111-owner report in
`.analysis/gpt-web-20261213/final.json` includes the exact 4,780-byte
dialogue interpreter and its 1,223-byte constructor. These are scoped local
results, not whole-inventory totals or Factory acceptance.

The r2 session's rejected source controls are retained under
`.analysis/gpt-web-20261213-r2/`. Sharing the first-show banner's return
slot with recreation reduces the title match to 3,930 bytes. The focus
vector scale makes Player move 1,716 bytes. The screen-copy manager
receiver gives 118 bytes but loses the target's register roles and frame.
The line-laser origin-X snapshot with the acceleration result local
produces 1,477 bytes. The shared vertex locals retain 2,097 bytes; the
Player options cursor/direct-copy and D3DVECTOR controls produce 495 and
485 bytes respectively. The shared arithmetic word with per-arm writes
produces a 7,126-byte lower interpreter: ADD reaches 135 bytes (target 134),
but SUB/MUL duplicate the tail. None of these trials is retained. Follow
the existing native lifetime and control-flow evidence before repeating
these source forms.

The older handoff reports and published chart are historical; some earlier
private diagnostic directories are not mounted in the current environment.

```sh
git status --short --branch
# If source inputs changed, rebuild incrementally before auditing.
/usr/bin/time -f 'elapsed %e s, peak RSS %M KiB' \
  nice -n 10 taskset -c 5,6 scripts/repo-python scripts/build.py
# Start with the owner being edited. Expand to its affected scope before retaining it.
nice -n 10 taskset -c 5 scripts/repo-python scripts/audit-reference.py \
  --address 0x442560 --json .analysis/player-focused.json
```

Use available CPUs on another host. Build, link and audit serially. Trial
scripts may restore source without restoring the linked PE; confirm the
receipt matches the source before interpreting any report. Do not alter
source merely to tidy compiler-context idioms: even equivalent expressions
have changed other owners under LTCG. Keep complete extents, relocations,
EH and reviewed switch mappings in scope. Push only if requested.

## Large owners to continue

| Owner | Verified frontier and next useful check |
| --- | --- |
| [`EnemyData::ecl_run_over_300`](knowledge/ecl-boss-eh.md#where-the-beams-planar-additions-merge), `0x41dcb0`, `src/EnemyEcl.cpp` | 2026-12-14: `MOVE_ANGLE_TIME` now updates the decoded angle in place and restores the target first comparison; its case is 530/531 bytes and still starts +12. The following movement cases start +11 (previously +6); the store schedule and overall dispatch remain unresolved. Ordinary spell activation restores the 21,408-byte owner and primary table offset `0x4e08` (19,976); all 702 remap bytes remain exact, but only 20/174 case offsets agree. Mean absolute drift is 8.30, up from 7.57. The 502 and 560 spans recover their target lengths while 416/417 grows by four bytes. Preserve the 560 near exit and recovered 702/703/711/713 writeback spans. Continue the six-byte angle-time case gap, then 308/339 return setup, 405's angle homes, and 536/623's late-merged float stores. The complete owner is still incomplete. |
| [`EclRunContext::ecl_run`](knowledge/remapped-owner-scopes.md#keep-the-notf-boolean-out-of-the-orand-exits), `0x472030`, `src/EclRunContext.cpp` | 7,042 of 7,046 bytes; all 94 remap bytes and 22 resolved entries agree. Preserve NOTF, interpolation, and the ring and rotation schedules. Restore ADD and EQ as the owners of their pushes, NOT's entry at EQ's `sete`, and the original SUB and BIT_AND branch widths. `.analysis/lower-ecl-integer-tail/` records why the inspected compiler merges fail. |
| [`Player::on_tick_body`](knowledge/player-tick-geometry.md), `0x442560`, `src/Player.cpp` | 2,980 of 4,540 bytes, five state entries and 122 linked fields verified. Preserve the 445-byte geometry span at `+0x8f5` and the 257-byte clock span (target `+0xf00`, candidate `+0xf01`). Scale-only controls recover the state clock's separate write but join the stage's instead. The final `.analysis/player-tick-axis-lifetimes/geometry.log` adds rejected vector controls; naming the scaled halfsizes restores the early loads but not the previously matched later span. |
| [`Player::move`](knowledge/player-tick-geometry.md#player-move-motion-and-return-handles-reuse-two-words), `0x441cf0`, `src/Player.cpp` | 1,036 of 1,676 bytes. Keep the eight-byte frame and verified timed-effect call. Continue focus setup, the X/Y scale stores and the right-turn/right-idle join together. `.analysis/player-move-effect-call/` holds the 69-owner scope, including the five verified ANM callees. |
| [`TitleInf::do_title_screen`](knowledge/title-menu-compiler-context.md#share-only-the-recreation-return-slot), `0x44b5f0`, `src/MainMenu.cpp` | 3,963 of 3,964 bytes, all three dispatches and 227 linked fields verified. Only the first-show `0x65` return slot differs at `+0xa8`. The older ratchet matches that offset but predates the newer layout, so `check-frontier.py` still rejects it; do not overwrite or waive the record. `.analysis/title-return-lifetimes/observer/` has the calibrated stack-color trace. |

The [roadmap](ROADMAP.md) links other subsystems including the Line laser EX
interpreter, player bullet aging, ANM loading and the sound queue. Use the
[knowledge index](knowledge/README.md) to avoid rerunning failed controls.
Dated `HANDOFF_*.md` files are historical. For archived payloads and the
private inputs that must remain in place, see [ARTIFACTS.md](ARTIFACTS.md).


## 2026-12-14 — ECL resource loader follow-up

`SptResourceInf::load_ecl_data` (0x474530, `src/EclRunContext.cpp`): the
committed volatile-pointer trial actually rebuilt to 538 bytes; the 523-byte
report belonged to an earlier experiment. The retained ordinary-pointer
version now emits 522/523 bytes and remains incomplete. The 25-owner ECL
translation-unit scope preserves all 21 locally exact owners. See
`docs/knowledge/ecl-resource-loader.md` for the correction and continue the
register and lifetime question without forced stores.
