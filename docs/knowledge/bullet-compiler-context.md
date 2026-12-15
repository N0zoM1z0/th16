# Bullet compiler context

Investigated 2026-11-28 with the maintained v141 `/GL` graph. Private evidence
is under `.analysis/bullet-compiler/`. The starting report
`restored-tu-strict.json` predates the closures below. Factory acceptance is
unchanged.

The completed manager timer passes all 502 bytes and nine linked fields;
the wrap update now passes all 519 bytes and eight linked fields. The move
update also passes all 597 bytes and 12 linked fields after restoring its
shared scalar/vector state layout. Clear-all now passes all 500 bytes and
11 linked fields; `clear-all-final-strict.json` retains 34 local passes and
six incomplete owners across the Bullet TU. The earlier
`step17-final-consumers-strict.json` covers
all 125 annotated owners in BulletManager, Laser and LaserLine: 102 local
passes, 20 incomplete and three mismatches. Every preceding local pass holds.
`step12-explicit-returns-strict.json` compares all 40 bullet owners: 32 local
passes, six incomplete and two mismatches. The earlier
`manager-final-timer-consumers.json` also keeps both
EnemyManager update and the out-of-line timer increment exact. The earlier
controls below explain the recovered alignment and source lifetimes.

## Alignment belongs to a call chain

The original `BulletManager::on_tick_body` (`0x412860`) begins with
`push ebp; mov ebp, esp; and esp, -8`. Its original `Bullet::on_tick` callee
(`0x411e70`) has an ordinary EBP frame without that realignment. The starting
candidate instead realigned `Bullet::on_tick`, leaving the manager without an
EBP frame. Both owners initially had incomplete extents. Treat these two
prologue differences together before trying to repair the manager in isolation.

The same diagnostic scan finds the opposite mismatch in the menu chain:
`TitleInf::on_tick` realigns only in the candidate, while several of its menu
callees have different alignment forms. `alignment-callgraph.txt` records the
scan using current MAP addresses, rather than stale candidate addresses from
the historical audit. This is a routing aid, not an ownership comparison.

## Constant loading and callee visibility

`Bullet::step_ex_12` (`0x415d80`) initially compares 515 / 519 bytes locally.
The only differing instructions load 192 into XMM4 and 448 into XMM2 in
opposite order. The complete read-only C2 replay in `baseline-phases.jsonl`
exits normally and reproduces all 40 ordinary bullet owners byte for byte;
`baseline-debug-control.json` records the hashes. The replay image and logs
are retained with the `phase-baseline-` prefix.

After global register allocation, the 448 constant load already precedes the
192 load in the tuple stream. Both move into the entry sequence during
PreEncode; the trace narrows the next investigation to the load ranges and
their scheduling, rather than just lexical constant declarations.

The `sound-boundary-*` control compiles the genuine SoundManager definition
without `/GL`, holding the bullet source fixed. `step_ex_12` grows to 525
code bytes because the sound call now passes literal zero and supplies ECX
for `this`. Its early constant-load order is unchanged. The normalized
instruction streams of `step_ex_17` and the manager tick body are unchanged.
This rejects that callee boundary as the explanation for this load-order
pair; it is not a replacement production recipe.

The later scheduler controls isolate the source of that ordering. In the
first DAG, both loads have priority `0x8c00` at node +`0x28`, with only the
graph entry and exit as dependencies. The ready-list insertion at C2 RVA
`0x21ae36` breaks equal priorities by the ascending WORD ordinal at +`0x34`.
Static priorities are computed at `Schedule +0x1d7`, before the graph-entry
sample at `+0x1e2`.

| Constant | Destination | Starting ordinal | Explicit-return ordinal |
| --- | --- | ---: | ---: |
| 192 | XMM4 | 20 | 19 |
| 448 | XMM2 | 19 | 21 |

Returning `bool` from the predicate and using an actual `Float2` boundary
value are byte-neutral controls. Their focused reports are
`step12-bool-strict.json` and `step12-bounds-strict.json`. The retained
`outside_range` instead returns one immediately for either boundary test,
then zero for the inside case. This preserves the predicate's behavior but
changes the constant loads' input order before scheduling. Both priorities
remain `0x8c00`, so the existing tie-breaker now selects the target order.

Use graph-entry records from `step12-priority.jsonl` and
`step12-explicit-returns-priority.jsonl` for this comparison. The earlier
`FinishBreakpoint` sampler observed recycled graph storage at delayed
returns. The replacement binds return points to a thread and exact stack
position. Both read-only controls exit normally and reproduce every ordinary
bullet owner; their corresponding `*-control.json` records bind the inputs.
The ordinary final comparison passes the complete 519-byte owner and all
eight linked fields. The original manager pass and every other preceding
local pass survive.

## Recovering alignment with real iterator setup

Expanding the manager's iterator initialization, iterator advance and timer
tick reproduces the original alignment placement in both functions. The
complete TU report is `manager-expanded-strict.json`; all 30 preceding local
passes survive, while both active owners remain incomplete.

A smaller control expands only `iter_first` into its three actual list-state
operations. That removes a weight-1 helper edge, reducing the competing total
from 16 to 15. The predicted ratio is exactly `15 / 5 = 3`, which the decision
accepts. The ordinary build confirms both target prologue forms without
changing Bullet tick's source, adding stack objects or altering compiler flags.
`manager-begin-strict.json` compares all 40 owners. The manager contribution
is now 475 bytes against 502; Bullet tick is 1,568 against 1,592. Both still
need complete-owner reconstruction, including the manager's timer constant
lifetimes and Bullet tick's movement/data layout.

The next checkpoint used the existing `tick_nested` variant for the state
timer. It recovered the target's loop-invariant 1.0f load and reload after
Bullet tick, bringing the complete manager to 498/502 bytes.
`manager-begin-nested-strict.json` retains the same 30 local passes across all
40 owners. The timer then used speed/1.0f/1.01f in XMM0/XMM1/XMM2 rather
than XMM1/XMM2/XMM0, and added `current_f` through a memory operand instead of
loading it first. Those ranges and operand lowering were the next issue.
The four-byte extent gap did not mean that only four encoded bytes differed.

This isolates a real cross-function effect of a reconstructed helper
boundary. The `/INCLUDE` difference recorded in the call graph was a useful
lead, but the successful control does not need to change entry rooting or
noinline policy.

## Closing the timer with a real field reference

The read-only `manager-timer-fast.jsonl` follows the complete 498-byte
checkpoint through canonicalization, lowering and allocation. It exits
normally and reproduces every ordinary bullet owner byte for byte; see
`manager-timer-debug-control.json` and the `manager-timer-*` replay image/logs.

The early scaled add reads through named `_speed`, ordinal 7. In the second
canonicalization, the speed value is temporary 648, with sort key `0x1a200`.
The frame's address is temporary 652, whose zero-offset memory key is
`0x10008`. Descending order puts the speed value first. The resulting scaled
add uses the speed register as its destination and folds the frame read into
its memory operand. These keys describe the 498-byte checkpoint, not the
final source.

Saving the old float value before selecting the branch restores the desired
speed and 1.0f registers, but emits an early frame load and moves the 1.01f
threshold into XMM3. Its complete owner is 494 bytes and is rejected in
`manager-early-frame-strict.json`. A value snapshot and a field reference do
not have the same lifetime.

The retained code instead binds the actual `current_f` field by reference,
computes `next_frame` in each branch and writes it back once. This preserves
the field identity without reading the value before the comparison. The
first reference control recovers every float instruction and the 502-byte
extent, but reads the integer counter before `speed()` normalizes the index;
that changes the EAX/ECX allocation. `manager-frame-reference-strict.json`
records that complete mismatch at 465/502 bytes.

Declaring the used integer counter with the other timer locals, then reading
it after `speed()`, restores the original read schedule and register roles.
The ordinary complete-owner comparison now passes 502/502 bytes, all 119
instructions and all nine independently bound linked fields. Validation uses
the normal incremental build and complete linked-owner scope.

For future allocation traces, RVA `0x79391` is
`NColDeterminePhysregAvail`, an availability query. Its zero returns in this
control do not identify a final physical register. The canonical operands,
pass snapshots and ordinary native instructions supply the relevant evidence.
Filter small tuple reads before expanding trees; reading whole pages at every
generic hash breakpoint made the earlier private sampler unnecessarily slow.

## Closing movement through the shared state layout

`Bullet::step_ex_17` (`0x415f90`) begins this control at 541/597 bytes. Its
timer tail already matches. The completed-movement branch instead writes XY
before reading goal Z, clears the active flag too late, and writes Z before
the speed/angle loads. Moving only the flag clear earlier gives 530/597.
The by-value goal control recovers the early goal reads but changes the
timer tail, growing the complete owner to 612 bytes.

The controlled baseline scheduler trace is `step17-baseline-schedule.jsonl`.
It exits normally and reproduces all 40 ordinary bullet owners;
`step17-baseline-schedule-control.json` binds that check. In graph 1, the
XY store has a `0x20` edge to the goal-Z load. The Z store also has a `0x20`
edge to the saved-speed load. These dependencies prevent the target order
regardless of the ready-list priorities.

The old state represents both data shapes through `floats[8]`, with casts
for its final three slots. Its Bullet, Laser and LaserLine consumers use
those slots as a vector. Restoring a real `D3DXVECTOR3` member at `+0x28`
recovers the goal-read/flag/XY sequence and retains the existing timer tail:
568/597 bytes. A state reference instead grows the owner to 612 bytes;
moving the speed assignment first gives 547/597. Both are rejected.

The retained state also provides a move-specific scalar view of the five
preceding float slots. `run_ex` saves the current speed to `move.speed` at
`+0x14`; `step_ex_17` restores that same field. Only this scalar is used by
MOVE in the five-slot view. The vector, integer arguments and full state
remain at `+0x28`, `+0x34` and 72 bytes respectively, checked by static
assertions. All vector consumers now use the real member.

In graph 1 of `step17-final-schedule.jsonl`, both `0x20` edges are absent.
The Z store's static priority falls from `0x2c00` to `0x1000`, allowing the
angle load (`0x9c00`) to precede it. The original source assignment order and
timer helper remain in place. This final read-only link exits normally and
reproduces all 125 ordinary consumer owners byte for byte;
`step17-final-schedule-control.json` binds the image check and build inputs.

This source passes the complete 597-byte move owner and all 12 linked fields.
`step17-final-consumers-strict.json` compares all 125 annotated owners in
the three changed consumer TUs: 102 exact, 20 incomplete, three mismatches.
The Bullet subset has 33 exact, six incomplete and one mismatch. Every
preceding local pass survives, including manager tick and wrap update.
These are local strict results; Factory acceptance remains unchanged.

Private control sources and reports use the `step17-` prefix. The intermediate
`typed-state` debugger image was retained before its ordinary comparison was
completed; use it only as provisional diagnostic evidence. The baseline and
final controls have separate image comparisons.

## Bullet::run_ex dispatch and spawn parameters

At `0x413860`, the independent owner is 5,436 bytes, including three
switches. The first checkpoint reduced the candidate from 5,476 to 5,464
bytes (`.analysis/bullet-run-ex-focus/final.json`); the following stack
correction brings it to 5,436. For the final exact comparison, see
[explicit ANIM advance](#keep-the-anim-advance-explicit). The following
observations record the earlier dispatch and frame controls.

Keep the unsigned switch separate from the guard's decoded mask. Switching
on the signed field removes the bounded top-level table. Switching directly
on `static_cast<u32>(ex->type)` gives EDX to the checked mask, ECX to the active
flags and EAX to dispatch, as in the target. All three dispatch instructions
now start at their target-relative offsets (`+0xdb`, `+0x341`, `+0x6bf`). All
listed destinations except the outer default advance agree; the tables
still start `0x1c` late. MOVE and VELTIME use immediate masks. VELADD and
SIZE still OR with EDX instead of EAX.

The SHOOT angle joins as a `ZunAngle` value before storing the scalar. The
keep-angle path recovers the integer load, spill and scalar reload at the
original instruction offsets, but its shared stack slot still differs.
In the infinite-laser arm, assigning flags before the whole start-position
copy recovers the XY load before `rep movsd` and the Z load through the same
position pointer after the flags store. Moving its SFX defaults before the
last timing fields also recovers the target store order. Splitting the copy
into three scalars loses the XY `movq`, and reordering the line laser's SFX
fields leaves its native code unchanged.

Both frames reserve `0xaec` bytes. The largest remaining extent difference
is the ENEMY parameter block, at EBP-`0xae8` instead of EBP-`0x60`. Other
large parameter blocks and scalar spill slots are displaced by `0x58`.
The calibrated `.analysis/bullet-ex-stack/` link reproduces all 41 ordinary
owners. Its StackPack trace sorts the 84-byte enemy local into group 0,
after the three group-3 shooter and laser parameter blocks. The emitter uses
wide displacements for the enemy stores and reuses the `memset` zero
argument for the creation call instead of pushing another zero. Value
initialization changes the clear to `0x48` bytes but does not move the
local; an inlined spawn helper leaves both differences. Follow the
original parameter object's protection classification or lifetime before
changing field instructions. The scalar and by-value ANIM controls were
restored.

### Recover the enemy parameter home

The direct-call and member-call compiler links in `.analysis/bullet-ex-gsopt/`
and `.analysis/bullet-ex-gsnew/` reproduce their respective ordinary text,
relocations and all 41 owners. `GSOpt` initially sees the same GS buffer bit
on all four parameter objects. It clears `0x04000000` on the 84-byte enemy
local in the direct-call form at C2 RVA `0x14d8c3`; it makes no such clear in
the member-call form. LTCG still emits a direct call to the same enemy
allocator. This restores EBP-`0x60`, the separate zero argument after
`memset`, and the other parameter and spill homes without changing frame
size. The member call alone produces a 5,428-byte owner.

The broader caller check in `.analysis/bullet-allocator-callers/` isolates
one cost of that source form. Reverting only the member call drops the
explicit third argument in GameThread's inlined stage spawn. It shrinks
`begin_stage` from 650 to 648 bytes and restores `finish_stage_transition`
from 625 bytes to 622/623 matching. But it also grows `Bullet::run_ex` from
5,436 to 5,468 bytes and loses the reviewed switch layout. The allocator
itself remains a complete 876-byte local pass in both builds. Only these
three outcomes or extents change in the 110-owner Bullet, Enemy and
GameThread comparison. The retained form is restored. A future source
change needs to keep the Bullet parameter home without making the unused
argument observable to the stage callers during LTCG.

In the line-laser arm, reading the two sound selectors before the second
float restores the target's store schedule. Setting the scaled flag after
advancing the command cursor in source keeps SIZE's increment out of the
shared advance block. This restores the complete extent and table mappings,
but emits those two SIZE stores in the opposite order. An explicit extra
SIZE bounds check duplicates the loop comparison and is rejected.

The strict `.analysis/bullet-run-ex-focus/spawn-retained.json` comparison
matches 5,399 of 5,436 bytes, including all 143 linked fields. The other
40 owners retain their outcomes, extents, linked-field identities and
relative PE relocation sites. The 37 differing bytes are confined to the
ANIM vector schedule (20), VELADD's mask operation (5), SIZE's mask register
(1), and SIZE's last two stores (11). No switch or frame-size difference
remains.

The calibrated `.analysis/bullet-ex-sched/` link finishes the scheduler
walk and reproduces all 41 ordinary owners. The SIZE graph already has the
cursor increment ahead of the scale flag OR, with a `0x4` edge from the
increment to the OR. An inline helper that writes the flag first leaves the
increment in the shared advance block again. Look for where that merge is
formed, rather than trying to exchange the two native stores after it.
In ANIM, the scheduler receives XMM0 for both the factor and the later
position load. Each of the three multiplies has a `0x2` edge to that load;
select the factor's lifetime before scheduling. Capturing position X in
source is byte-neutral. The active-mask snapshot instead gives the two OR
results to EDX and loses eight matching bytes. Those controls were restored
in `size-helper-restored.json`, with the original input identity, text and
PE relocations.

### Match the remaining mask operands

Use the VELADD and SIZE case constants, not the earlier checked mask. The
compiler selects the known EAX value instead of the literal encoding at
both sites. That also moves VELADD's OR before stack reservation.
`literal-size-veladd.json` matches 5,405 of 5,436 bytes. The only changed
raw code bytes are `+0xa15` through `+0xa19` and `+0xd05`, all now matching;
all 143 bindings, base relocations and the other 40 owner results agree.
ANIM's 20 bytes and SIZE's 11-byte store and branch differences are still
open. SIZE's retained jump lands on the XMM5 reload at `+0x1407`; the target
skips it and enters the loop comparison at `+0x140f`. Local `goto` trials
before and after the loop condition do not recover that edge.

### Locate the two remaining compiler decisions

With SIZE's flag write first, its separate increment survives Lower,
NColor and PostCodegen. It enters FinalFlow as native INC and is gone on
return. The calibrated `.analysis/bullet-ex-cross/` trace catches that
exact tuple being released at `FgTryTailMerge +0x260` (`0xe7b63`), during
the second late-flow iteration. The common-tail comparisons do not release
it. Unsigned cursor access and an explicit next-cursor value still merge.
Making the shared advance a `for` increment also changes LOOP's layout.

The calibrated `.analysis/bullet-ex-edges/` walk shows what makes the
suffixes identical. At FinalFlow entry, SIZE already has a private INC and
a reload of `-990.0f` into XMM5, followed by a jump to the loop comparison.
The shared advance has the same INC and reload before that comparison.
`FgTryTailMerge` redirects SIZE to the shared INC and removes both private
instructions. `.analysis/bullet-ex-flowp/events.jsonl` places the first
private reload inside NColor: it is absent on entry and present on return.
The target does not reload XMM5 on this edge. Follow NColor's rematerialization
on the SIZE exit rather than trying to prevent a merge of identical tails.
Moving `InterpFloat::reset` into the Bullet unit, or allowing normal inlining
at its declaration, leaves the 5,428-byte flag-first control unchanged in
extent. Both controls are restored; the reset owner stays exact at 63 bytes.
`size-edge-summary.json` retains the label and operand joins, and
`final-restored.json` checks the current 192-owner scope.

The calibrated `.analysis/bullet-ex-ncolr/` trace follows ANIM's factor
from a constant leaf to `__real@40800000$1`. NColor processes its
rematerialized lifetime at priority `-17877`, after assigning XMM1–3 to
the velocity products and XMM0 to the subtraction results. The factor
receives XMM0 as well; those lifetimes do not yet overlap. The scheduler
then cannot move the X position load up through the outstanding products.
The SDK scaling control retains this result; scalar snapshots serialize
the component updates, and moving the product before the interrupt call
adds stack spills. The trace isolates a lifetime change before scheduling,
not a choice among equal ready-list priorities.

`.analysis/bullet-run-ex-focus/post-allocation-restored.json` restores the
literal-mask checkpoint with the same source-input hash, raw code, PE
relocations and all 41 owner outcomes.

### Let real calls retain the SIZE reset

The 63-byte `InterpFloat::reset` does not write an XMM register. With an
artificial `/INCLUDE` root, however, its SIZE call carries a full scratch
set into NColor (`.analysis/bullet-ex-cmask/`). NColor rematerializes
`-990.0f` in XMM5 on that exit, which makes SIZE's increment and reload
identical to the shared tail. Removing just that root leaves the reset owner
linked and changes the call's scratch set to EAX alone
(`.analysis/bullet-ex-freec/`). The SIZE flag write can precede its own
increment and the jump can enter at the loop comparison, as in the target.

The retained reset annotation uses `NATURAL_LINK`: the build omits the root
but still requires the owner in the link map. Its direct callers are
`Bullet::run_ex`, `AnmVm::run`, `EclRunContext::ecl_run` and
`EnemyData::ecl_run_over_300`. The ordinary incremental comparison
`.analysis/bullet-run-ex-focus/natural-reset-final.json` compares those
callers and the edited units (58 owners) against `forced-reset-baseline.json`.
At that checkpoint `Bullet::run_ex` matched 5,416/5,436 bytes; only ANIM
differed. The Enemy interpreter was the other changed owner: its extent
agreed, but its switch mapping still failed review. All previous exact
verdicts survived, and no ECL source changed.

Computing the X result before the Y and Z products gets the early X load
but serializes the three products. The factor then gets XMM2, not XMM7.
In contrast, the disjoint-input helper retains the baseline. Recover the
early X load **while** keeping the three products live together. The
`anim-evaluate-x-first` and `anim-disjoint-motion-inputs` controls are restored.

### Keep a distinct X load through global optimization

A local X snapshot before the state write begins as a standalone load, but
`SduMoveTreeBefore` moves it to the subtraction during `GlobalOptimize`.
`GoptSingleUseCopyProp` then folds it into the subtraction's memory input.
The read-only `.analysis/bullet-ex-axwat/` trace follows the actual tuple
through both operations and reproduces all 41 scoped owners.

In `anim-spawn-pose-state-pointer`, the state and motion pointers in the
same pose record keep the X load early without serializing the products.
The complete extent holds, and the multiplies and X subtraction start at
`+0x126`, `+0x12a`, `+0x132` and `+0x12e` as in the target. The data
registers and the load/state-store order still differ. The equivalent
SDK-scale link (`.analysis/bullet-ex-anreg/`) explains the allocation:

| Value | First–last allocator slot | Priority | Register |
| --- | --- | ---: | --- |
| X displacement | 91–101 | 1673 | XMM0 |
| Y displacement | 94–105 | 1672 | XMM1 |
| Z displacement | 97–109 | 1671 | XMM2 |
| X position | 86–102 | 1667 | XMM3 |
| Factor, after splitting at the call | 92–98 | -17921 | XMM4 |

The full factor interval rejects all eight scalar XMM candidates. Its
short post-call interval instead takes XMM4. Moving the X read between
products can give it XMM0, but changes which displacements are allocated
first and still leaves XMM4 available to the factor. Removing the separate
interrupt root in a scratch pose link did not change ANIM. The useful
source target is a shorter X interval **within** the product interval, not
another X snapshot into a scalar local. All pose and scalar trials are
restored; see `.analysis/bullet-run-ex-focus/anim-copyprop-restored.json`.

### Keep the ANIM advance explicit

ANIM can advance `ex_index` and continue directly, as the other transforms
with their own exits do. Keep the original vector expression. In the
calibrated `.analysis/bullet-ex-afinl/` link the explicit reentry leaves a
separate path for allocation. The factor's short range (slots 88–94) gets
XMM7; X/Y/Z products get XMM1–3, and the position temporaries reuse XMM0.
The scheduler can now load X before the remaining multiplies. Late flow
merges ANIM's advance into the shared increment, so the final jump still
goes to `+0x1401`.

`.analysis/bullet-run-ex-focus/anim-final.json` passes the full 5,436-byte
owner and 143 linked fields. The three dispatch tables and outer 128-byte
index map also agree. The candidate changes only the 20 ANIM bytes that
previously differed; PE relocations and the other 40 scoped results are
unchanged.

## Clear-all allocation and movement controls

`clear_all` (`0x416f40`) now passes all 500 bytes and 11 linked fields locally;
`Bullet::cancel` (`0x416840`) retains its 444-byte pass. The final TU report
is `clear-all-final-strict.json`: 34 local passes and six incomplete owners,
retaining every preceding pass. The controls below start from 491/500 bytes.
In `clear-all-allocation.jsonl`, the
PreEncode entry already assigns the half-step X and Y velocity loads to
XMM1 and XMM2, respectively. Their SROA values are `$T1$sroa$66$1` and
`$T1$sroa$65$1`; Z uses `$T1$sroa$431$1` in XMM3. The target instead uses
XMM2 for X and XMM1 for Y. Investigate allocation and its input lifetimes
before changing the final scheduler. This read-only link exits normally
and reproduces all 40 ordinary Bullet owners; see
`clear-all-allocation-control.json`.

`clear-all-ncolor.jsonl` follows the allocator itself. Its read-only link also
exits normally and reproduces all 40 owners; the input bindings and checks are
in `clear-all-ncolor-control.json`. `NColUpdatePhysregAvail` (`0x111850`)
records these selections, which agree with the later PreEncode operands:

| Value | Allocation priority | Register |
| --- | ---: | --- |
| Game-speed `_f$1` | 146 | XMM0 |
| X, `$T1$sroa$66$1` | 134 | XMM1 |
| Y, `$T1$sroa$65$1` | 134 | XMM2 |
| Z, `$T1$sroa$431$1` | 132 | XMM3 |

The observed X/Y comparison reaches `NColColPriorityCompare` (`0x2585b3`).
It subtracts the left lifetime's DWORD at `+0x48` from the right one's,
sorting higher priorities first. A tie returns `(left - right) / 0x5c`,
the relative lifetime-array index. X precedes Y by two records in this
control, so their equal priority still orders X first. The SROA name suffix
is not that lifetime index. Recover the value creation/coalescing context
that feeds this order; the final instruction scheduler already receives the
opposite register assignment from the target.

`clear-all-life-origin.jsonl` follows `NColInitializeSyms` (`0x23fb8f`) and
`NColCombineLifetimes` (`0x1bfd75`). Initialization assigns first-use ordinals
31 to speed, 33 to X, 35 to Y and 37 to Z. Each named component first appears
as the destination of a copy following its anonymous load (32, 34 and 36).
The subsequent combines keep the named lifetime while absorbing that load
and later arithmetic temporaries. They preserve the X/Y order. This control
also exits normally and reproduces all 40 ordinary owners; see
`clear-all-life-origin-control.json`.

Putting game speed on the left of the vector multiplication is byte-neutral
across all 40 owners (`clear-all-left-scale-strict.json`). A lexical operand
swap does not recover the missing lifetime order.

The retained expression explicitly constructs the three game-speed-scaled
velocity components, then multiplies that vector by 0.5 before adding it to
position. This preserves the intermediate vector between the two scaling
operations. Constructing a vector from components that each already include
both multiplications does not close either cancellation owner. The standalone
cancel retains its existing displacement local; the manager loop uses the
constructed scaled value. No compiler flags or allocator state are modified.

The positive `clear-all-final-origin.jsonl` trace shows that X still precedes
Y at initialization, at ordinals 32 and 34. Their allocation priorities now
differ: X is 132 and Y is 133; Z is 131. The priority comparator consequently
selects Y first, assigning XMM1 to Y, XMM2 to X and XMM3 to Z. Construction
changes the allocator's priority inputs rather than reversing the initial
X/Y order. This read-only link exits normally and reproduces all 40 ordinary
owners; see `clear-all-final-origin-control.json`. The ordinary source change
alters only clear-all's raw bytes among those 40 owners, with all extents
unchanged. The complete strict comparison passes all 11 linked fields.

The earlier pointer-filtered `clear-all-baseline-phases.jsonl` captures
frontend/lowering snapshots but misses the backend passes. Its Emit entry
still has virtual symbols. Use the separate PreEncode trace for the physical
register observation. Match the decorated function name at the pass being
observed, and bind returns to that function instance, thread and stack.

The following ordinary source controls were rejected:

| Control | Complete-owner result |
| --- | --- |
| `clear_all` calls the real `cancel` wrapper | clear-all grows to 504 bytes; cancel remains exact |
| One real cancel method with the in-place expression | clear-all stays 491/500; cancel shrinks to 436 bytes |
| One real cancel method with a one-step delta local | clear-all grows to 504 bytes; cancel remains exact |
| Scale a delta local, then halve it in place | clear-all is 504 bytes; cancel is 443 bytes |
| Assign `pos + delta` as a vector value | both cancellation owners have incomplete extents |
| Construct each component with both multiplications in a real cancel method | clear-all is 504 bytes; cancel is 440 bytes |

`Bullet::on_tick` has related movement differences. A named vector delta in
`move_full_step` is byte-neutral across all 40 Bullet owners. Using
`D3DXVec3Scale` and `D3DXVec3Add` instead grows tick from 1,568 to 1,704 bytes.
The scalar delta control captures game speed before the position stores but
still sinks each velocity calculation into its coordinate update; tick is
1,596 bytes. These controls do not recover the target's 1,592-byte owner.
The target's full step keeps three scaled velocity components live before
updating position, and its half-step cases have different partial sharing.
Preserve both data lifetimes and the complete switch when continuing.

Rejected source controls were restored. Their snapshots, build logs and
focused reports use the `clear-all-` and `tick-` prefixes under the private
evidence directory. Continue with Bullet tick's movement branches, preserving
the completed clear-all, cancel, manager, wrap and move owners.

## Bullet tick canonicalization and shared movement values

The timer and movement branches in `Bullet::on_tick` must be reconstructed
as one owner. Constructor expressions that improve the cancel-animation goal
also change the timer add and the HIT/state-5 tail sharing. None of the
controls below closes the 1,592-byte owner. Every focused comparison retains
all 34 existing local passes; six Bullet owners remain incomplete.

`tick-canonical.jsonl` observes the constructed-movement source with a named
spawning displacement. The read-only link exits normally and reproduces all
40 ordinary owners (`tick-canonical-control.json`). Match the decorated
function name at each pass, rather than retaining a frontend function pointer.

The slow timer add changes before lowering. In the later canonicalization,
the frame-memory read has key `0x1c008`, while the promoted speed value has
key `0x1fbc0`. Descending sorting puts speed first. Lowering consequently
receives `speed + frame`, and PreEncode uses the speed's XMM1 lifetime as the
add destination. The frame's fast-path result coalesces to the same register.
The target instead loads frame into XMM0 and adds the speed in XMM1. Reordering
the printed operands cannot override the canonical sort.

Capturing the old frame value only in the slow branch does not repair this
choice (`tick-slow-frame-value-strict.json`, 1,568 bytes). Capturing the
nullable speed's float value as a named `rate` before the threshold tests
does recover the target's XMM0 timer add. Its full owner grows to 1,696 bytes,
with different movement sharing and the delete-flag test moved before the
timer stores (`tick-named-rate-strict.json`). This supports investigating
value identity and lifetime across the complete function; it is not a
retained timer fix.

The movement controls are preserved under `.analysis/bullet-compiler/`:

| Source control | Tick extent | Remaining diagnostic difference |
| --- | ---: | --- |
| Construct scaled vectors in every movement expression | 1,588 | Timer uses XMM1; half-step sharing differs |
| Construct only the animation goal | 1,640 | HIT and state-5 duplicate too much movement |
| Name only the full-step constructed vector | 1,588 | Byte-neutral relative to constructed movement |
| Expand the manager-style timer with a frame reference | 1,660 | Slow add still uses XMM1 |
| Compute a spawning next-position vector before field stores | 1,704 | Extra live coordinates and early state-time comparison |
| Name the spawning displacement | 1,584 | Coordinate allocation and update order still differ |
| Assign the full-step delta's three fields before vector addition | 1,600 | X/Y/Z allocation recovers, but Y/Z use memory position operands; timer regresses |
| Add that field-assigned delta to each position coordinate explicitly | 1,576 | Same full-step memory operands; timer and half-step sharing still differ |
| Reuse one scaled-velocity local across physics states, with named rate | 1,580 | Full-step updates merge too early; half-step sharing differs |
| Reuse that local for the animation goal as well | 1,584 | Stack reservation grows from 0x14 to 0x1c; goal gets packed stores |

`tick-shared-displacement.jsonl` follows the final shared-local control
through canonicalization, lowering, allocation and PreEncode. It exits
normally and reproduces all 40 ordinary owners
(`tick-shared-displacement-control.json`). The named rate has key `0x100a0`,
below the frame read's `0x1c008`, so the slow add retains frame first. The
allocator assigns `_next_frame$1` to XMM0 and `_rate$1` to XMM1.

In that same control, spawning X/Y/Z priorities are 577/578/577, yielding
XMM2/XMM1/XMM3. The full-step priorities are 587/586/585, yielding the target's
XMM1/XMM2/XMM3. That register agreement is insufficient: PreEncode already
uses a separate position load for X but memory position operands for Y and Z.
The target loads each position coordinate separately. Recover the identities
fed into the three position adds before trying to change final scheduling.

The last two controls distinguish a shared physics value from an address
passed to the animation method. Keeping the escaping animation goal separate
avoids the extra stack reservation. The ordinary `set_pos_time` and
`AnmId::find_or_clear` owners both pass independently in
`tick-animation-callees-strict.json`; their emitted bodies do not need repair.
Continue by tracing the movement operands and their live ranges, preserving
the target's partial HIT/state-5 sharing and complete switch ownership.

The collision callee has a related animation-goal difference: its complete
target owns 448 bytes, while the baseline candidate owns 449. The target goal
uses EBP-0x10 through EBP-8 and multiplies X from a speed-register copy; the
candidate uses EBP-0xc through EBP-4 and loads X separately. Naming the real
`AnmId` result before resolving it grows collision to 451 bytes and moves the
VM lookup after the goal computation. Bullet tick stays 1,568 bytes; the
manager and preceding local passes survive (`collision-named-id-strict.json`).
Separating goal construction from its in-place multiplication by 10 leaves
the diagnostic instruction stream unchanged at 449 bytes
(`collision-staged-goal-strict.json`). Explicitly constructing its scaled
components also stays at 449 bytes, but rotates the goal's X/Y/Z registers to
XMM3/XMM1/XMM2 (`collision-constructed-goal-strict.json`). Preserve the existing
temporary-handle call chain when investigating its stack slot and
multiplication operands.

`collision-baseline-stackpack.jsonl` reuses the existing interpolator
StackPack probe on the restored collision owner. The normal debugger link
reproduces all 40 ordinary owners (`collision-baseline-stackpack-control.json`).
It enumerates four objects: the `graze_only` parameter, an anonymous four-byte
ID result, the 12-byte goal and the 12-byte scaled size. Coloring puts the ID
in the parameter home at EBP+8, and both vectors in a second color at EBP-0xc.
The target's size is also at EBP-0xc, but its goal starts at EBP-0x10.
Passing the scaled vector's address directly as a temporary is byte-neutral
in the diagnostic stream and remains 449 bytes
(`collision-temporary-goal-strict.json`). Merely removing the goal's name does
not change this packing. Follow the actual vector/box lifetime and call
summaries before another declaration-order control. All source controls were
restored; `tick-collision-final-restored-strict.json` is the complete
Bullet TU comparison for that checkpoint.

A later local two-dimensional size control uses `Float2` for the two scaled
hitbox coordinates, keeping the existing callee ABI for diagnosis. Collision
grows from 449 to 460 bytes and acquires `and esp, -8`; the target has no such
realignment. The complete Bullet comparison retains 34 passes and six
incomplete owners (`collision-float2-size-strict.json`). Reading only X/Y is
therefore insufficient evidence to change the shared rectangle API or retain
this smaller local. The control is restored.

## Rejected source controls

Expanding only the horizontal boundary helper in `step_ex_12` produces a
506-byte owner and changes register allocation throughout the body. Staging
`step_ex_17`'s destination in a real `goal` local repairs part of its completed
movement branch but changes the timer tail and fails the full extent check.
Splitting that vector assignment into components introduces stack traffic.
All three controls were restored; their source snapshots, build logs and
focused reports remain under `.analysis/20261128-bullet-*`.

The investigation follows TH09's full-carrier/callee-visibility controls and
TH10's read-only allocation/scheduling traces. Compiler offsets below are
specific to TH16's pinned C2, not their VC7.1 toolchain.

## Reading C2 alignment decisions

The relevant whole-program routines are `CgComputeAccumWeight` at RVA
`0x21fa1f`, `CgNewDoubleAlignDecision` at `0x21fb1e`,
`CgHoistForceAlign` at `0x21f8df` and `CgFinalDoubleAlignDecision` at
`0x21fe00`. The call-graph node array, alignment-record pointer array and node
count live at RVAs `0x5d7ebc`, `0x5d7ec0` and `0x5d7ec4` respectively.
Node +`0xbe` is the alignment-record index; node +`0xae` contains decision
flags. These fields are unaligned DWORDs in this compiler.

`CgDoubleAlignCollectInfo` (`0xf6518`) returns its local weight in EAX.
Inspecting the alignment record immediately on return is too early to see
the caller commit that result. A trace that interrupts every collection
also exceeded the existing launcher's 240-second limit before reaching the
whole-program decisions. Its partial events and terminal logs are preserved
as `alignment-baseline.jsonl` and `collect-timeout-*`. Observe the global
stage boundaries instead; they retain the complete call-graph context with
far fewer debugger stops.

`alignment-stages.jsonl` completes that read-only control. It again exits
normally and reproduces all 40 ordinary owners; hashes are in
`alignment-debug-control.json`. After accumulation, the Bullet tick and manager
records are `[0, 30742138, 0, 0]` and `[0, 153783364, 0, 0]`. The new-decision
pass gives Bullet tick node flags `0xc00` and record flag `4`, while leaving
the manager flags zero. Hoisting then records benefit 1 for Bullet tick and 5
for the manager, marking their connecting edge with `0x40`. Final selection
leaves the same alignment placement.

The manager's other call-graph edges have weights 5 for timer tick, 5 for
collision checking, 1 for `iter_first` and 5 for `iter_advance`. These helper
edges participate before the later native inlining. Their total 16 is compared
with the marked Bullet tick edge's weight 5. The final decision at RVA
`0x21fff8` divides the two totals and compares against the double `3.0` at
RVA `0x18d18`; `16 / 5` exceeds that limit. This explains why adding a local
frame declaration is the wrong first experiment. A natural expansion of the
real iterator operations can test the actual call-graph cost instead.

## Common motion arithmetic controls

The separate `PosVel::step` owner (`0x403110`) remains 696/700 bytes in the
restored build. Its circle case loads the polar X temporary before adding
velocity in the target, while the candidate loads velocity before adding the
temporary. The other components already have the target operand roles.
Replacing the explicit result constructor with `offset + velocity` drops the
complete comparison to 671/700; `offset += velocity; pos = offset` expands the
owner to 732 bytes. The other three PosVel owners retain their local passes.
These controls are restored; reports are `posvel-vector-strict.json` and
`posvel-compound-strict.json` under `.analysis/title-compiler/`.

A later circle-input review under `.analysis/posvel-circle-input/` retains
the same 696/700-byte baseline. Replacing the constructor's indexed inputs
with X/Y/Z members gives 671/700: the circle's operand roles stay unchanged,
while the wave case's load/store schedule changes at `+0x212..+0x23a`.
Keeping the other indexed inputs but naming the used polar X value produces
the same fourteen complete angle/PosVel/library bodies as that member control;
`x-member-control.json` binds every linked field and PDB extent. Writing the
three position components directly instead expands the owner to 732 bytes.
All twelve preceding passes survive these trials. The source is restored;
the final report is `final-restored.json`, including sixty power-helper/caller
owners from the adjacent investigation. Follow the polar result's native
field identity before repeating scalar snapshots or aggregate substitutions.

Two further returned-position controls under `.analysis/gpt61-motion/`
leave the circle mismatch at 696/700 bytes. Constructing a separate `next`
vector by indexed component assignments, then assigning it to `pos`, does
not recover the X operand order. Filling that temporary with
`D3DXVec3Add(&next, &offset, &velocity)` also leaves the complete body
unchanged. The focused scope includes the PosVel/angle unit owners and the
direct motion callers found in the original inventory. Both controls are
restored; neither changes the polar X input's emitted role.

A later `circle_position(const Float3 &, f32, f32)` inline helper owns the
polar temporary and returns the translated vector. It retains 700 bytes but
matches only 665, leaving the circle X inputs reversed while also reversing
the velocity case's X addition and changing the wave case's load/store order.
This boundary affects unedited branches within the same owner and is restored.
The source, incremental build, disassembly and complete-owner result use
the `.analysis/posvel-circle-return-helper` prefix; the fresh 26-owner motion
baseline is `.analysis/posvel-circle-return-baseline.json`.

At that checkpoint `ZunAngle::operator-` (`0x405390`) remained at 130/142
bytes, with the PI constant and other-angle value assigned opposite XMM3/XMM4
roles.
Reading the other angle first or putting PI on the left of the comparisons
retains that result. Adjusting the other angle in the two branches before one
shared subtraction changes the owner to 140 bytes and changes more register
roles. The complete eleven-owner angle/PosVel checks preserve the six other
angle helpers and three preceding PosVel passes; no source control is retained.
Reports use the `angle-other-first`, `angle-constant-first` and
`angle-adjust-other` prefixes. Observe value identities and allocation before
repeating expression-order substitutions in Bullet's related arithmetic.

### Shortest-angle value controls (2026-12-01)

A scalar `shortest_angle_difference(a, b)` helper, followed by the existing
wrap and result construction, reproduces all 184 complete ordinary owner
bodies, PDB contributions, linked-field inventories and relocation
footprints. Moving the branch values into the actual returned `ZunAngle`
object instead expands subtraction from 142 to 157 bytes. Both controls
preserve all 166 preceding local passes, including the complete Interp and
Enemy caller units and the runtime/caller group. Both are restored; the
restoration input identity equals the pre-trial baseline.

Source/native snapshots, strict reports and `control-scalar-helper.py` are
under `.analysis/angle-difference-input/`. The shared-result helper does not
change the PI/other-angle allocation, and result-object construction does not retain
the original complete extent. The later
[branch-return helper](angle-difference-inputs.md) closes all 142 bytes and
three linked fields; it returns each branch's difference directly instead of
merging assignments into the helper's `d` local. The observations below
describe the earlier baseline.

A read-only baseline NColor link reproduces all 184 complete owners and
finishes six complete phase walks through register allocation and PreEncode.
The competing assignments are:

| Value | Weighted use benefits | Live cost | Priority | Register |
| --- | ---: | ---: | ---: | --- |
| Other-angle value | 576 | 0 | 576 | XMM3 |
| PI | 568 | -51 | 517 | XMM4 |

The priorities are unequal. The other-angle lifetime has two uses in entry
block 1, three each in the two adjustment blocks and one in the opposite
comparison block. PI has four benefiting blocks, including one depth-1
wrapping block, and five no-use penalties. Its lower priority combines
eight fewer benefit points with 51 additional live-cost points. All recorded
contributions sum to the observed native totals; the block weights and loop
depths follow the same rule as the
[player collision observation](player-context-trials.md#xy-projection-closes-circle-collision-2026-12-01).
The complete trace, guarded link and contribution summary are in
`.analysis/angle-difference-input/allocation/` (`ncolor-control.json` and
`priority-summary.json`).

Using `other.value` directly instead of its scalar snapshot also reproduces
all 184 complete baseline bodies and metadata (`other-field-control.json`).
Wrapping and returning the result in each of the three branches instead
expands subtraction to 284 bytes and changes the complete `InterpAngle::step`
caller (`0x464080`) from an 813-byte pass to an 811/813-byte mismatch.
This control loses one preceding pass and is restored. The native priority
explanation alone does not identify the original source boundary; preserve both the
142-byte subtraction and its interpolation caller in subsequent work.

`final-restored.json` retains all preceding passes and the original source
input identity after these controls; no game source change is retained.

## 2026-12-14 — recover the repeated-turn transform record

The ANGLE transform (state slot 3) shares a two-word motion parameter record
between bullets and lasers. `BulletExTurnMotion` exposes the first word as
target speed or target length, and the second as the resolved angle. The
integer block is `BulletExTurnProgress`: interval, repetition limit,
completed count, mode, and the fifth argument written by the bullet
dispatcher but not consumed by its turn step in this version.

This layout follows the assignments in the original Bullet and Laser EX
dispatchers and the matching reads in their per-frame ANGLE handlers. Both
views overlay the existing storage at the same offsets; the complete
`BulletExState` remains 0x48 bytes. All state-3 uses in BulletManager.cpp
and Laser.cpp now use the typed views, including the curve/line mode
dispatch and the repetition counter.

The incremental before/after audit of 181 Bullet/Laser/Enemy/ECL owners
(`.analysis/gpt-web-20261214-r45/base.json` and `turn-layout.json`)
preserves 161 local exact, 16 incomplete and four mismatch outcomes,
with unchanged owner extents and matching-byte counts. In particular
Bullet::run_ex (5,436 bytes), Bullet::step_ex_04 (532), the curve EX
dispatcher (1,548), and the line/curve angle steps (412 each) remain
locally exact. No new exact owner is claimed; this checkpoint recovers
the source-level state representation and its producer/consumer roles.


## 2026-12-14 — recover the wall-bounce transform records

The BOUNCE transform (state slot 4) uses a speed word and, for bullets,
the rectangle width and height at float indices 2 and 3. The integer
record differs between bullets and lasers: bullets track completed
contacts, a limit and the wall mask at integer index 3, while laser
dispatchers decrement the command's remaining count and store their wall
mask at index 2. The new motion and separate progress views preserve the
existing 0x48-byte state. The named wall flags retain the no-reflection
behavior (contact still counts) and the bullet custom-rectangle flag.
The laser fallback from a negative speed parameter to the current length
is intentionally preserved.

Using named dimension members in all four directional Bullet::bounce_*
leaves changes their optimizer scheduling and reduces each complete body
by four bytes. Keeping the integer mask view but using the original
float-array dimension reads in those four leaves restores all four
original extents and strict comparisons. This is an outstanding
source-form question, not evidence of a different data layout. The
dispatcher, step_ex_06, and laser consumers use the named records.

The focused reports under .analysis/gpt-web-20261214-r46/ record the
all-typed trial (157 exact, 20 incomplete, four mismatch), the isolated
flag/dimension trials, and final.json. The final 181-owner audit retains
all 161 local exact outcomes, 16 incomplete and four mismatch with
unchanged extents and matching-byte counts. In particular the four
directional leaves remain 309, 306, 207 and 202 bytes, step_ex_06 is
454 bytes, and LaserLineInf::step_ex_bounce is 1,534 bytes. Bullet::run_ex
and the curve dispatcher remain exact; no new exact owner is claimed.

## 2026-12-15 — circle-X register identity follow-up

The 700-byte `PosVel::step` owner remains 696 bytes in the candidate.
The target circle path loads the polar offset X from its local into
XMM2, loads velocity Y into XMM1, then adds velocity X to XMM2 and
offset Y to XMM1. The candidate loads velocity X into XMM2 first and
adds the offset X instead. Reversing the source X expression, reversing
Y independently, constructing a temporary `Float3` with member stores,
and using `D3DXVec3Add` directly did not recover this schedule. These
controls are restored; retain the 696/700 baseline and investigate the
polar result's value identity/lifetime rather than repeating commutative
operand substitutions. Session reports are under
`.analysis/gpt-web-20261215-r120/posvel-*`.
