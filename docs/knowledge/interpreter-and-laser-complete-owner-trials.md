# Complete interpreter, laser and menu source trials

The initial trial set starts at `e5c5bd9`, PDB age 537. Its three laser forms,
two menu forms and fourteen interpreter forms were rejected and restored;
that historical set retained no source change or exact credit. The later
[2026-12-01 interpreter work](#current-anm-integer-and-radius-inputs-2026-12-01)
does retain common integer writeback and a polar input pair. The final
[scalar writeback change](#share-the-scalar-writeback-and-advance) closes
`AnmVm::run` at 14,177/14,177 in local strict comparison. Earlier measurements
belong to their stated source checkpoints. [ARTIFACTS.md](../ARTIFACTS.md)
describes retained and archived inputs.

## Straight-laser rectangle cancellation

`LaserLineInf::cancel_as_bomb_rectangle` at **`0x00433860`** owns **1,968
original bytes**. Original-only traversal reaches all **451 instructions**,
with 17 calls, 44 branches and returns at offsets 84, 1,084, 1,471 and 1,965.
Its complete SHA-256 is
`ebe7d80be786823031f6f3afe71d041ffee5bfd49e50b5ef3b078f4e3245c369`.

The original copies the center and size **pointers**, not their Float3 values,
to stack homes near entry. It retains the laser in ESI and a zero/iteration
value in EDI. Baseline keeps the center in ESI and the laser in EDI. Both
allocate `0x4D8` local bytes and retain their security-cookie paths.
Rotation products, sample-coordinate spills and item/effect setup also differ.
The complete function includes hit sampling and reconstruction of surviving
laser segments; the entry discrepancy is not its only mismatch.

| Source form | Complete candidate bytes | Finding |
| --- | ---: | --- |
| Baseline | 2,031 | Complete owner differs |
| Declare rotated X before Y | 2,031 | Changes scheduling without recovering the owner |
| Float2 rotated sample position | 1,999 | Changes spills and registers; still differs throughout |
| Ordinary inline rotation-result helper | 1,999 | Inlines; complete raw owner identical to the Float2 form |

The focused strict diagnostic refuses the complete different extent. Keep
`.analysis/laser-rectangle-copy-work/`: original CFG, source snapshots, all
complete packets/build logs, baseline and last-trial images and strict refusal.
No pointer-copy or register-allocation theory is promoted to an original
source declaration.

## Complete options-cursor owner

`TitleInf::update_options_cursor` at **`0x0044C8C0`** owns **5,034 original
bytes**. All **1,369 instructions** are reachable, with 140 calls, 295 branches
and returns at offsets 1,824 and 5,033. Its SHA-256 is
`5127946cc8fcd57f6a3a97124e009843ebc766d3c0ebe0186d2c68e10a78a5db`.

The complete baseline remains 5,033/5,034: original local allocation is
`0x0C`, candidate `0x08`. Changing the existing inline child lookup's if/else
to a conditional pointer result leaves the complete raw owner unchanged.
Initializing the result from the first lookup instead produces a **4,641-byte**
owner with broader control-flow changes. Both forms are restored. No dead
local, padding, alignment constraint or one-byte exception is added.
Keep `.analysis/menu-search-result-work/`, including full original CFG,
both source forms, complete packets and baseline/last-trial images.

## Main animation interpreter

The already independently bounded `AnmVm::run` at **`0x0045F980`** owns
**14,177 original bytes**: 13,109 code bytes, alignment and both complete
dispatch tables/maps. Its complete SHA-256 is
`e61c159d14ce1de65dc7d2a21c23dfd39e0c9118a180d57466c949b3226d1c58`.
The original code has 3,223 instructions. Baseline owns **14,141 bytes**,
including 13,076 code bytes and 3,216 instructions. The full 215-byte and
313-byte maps and all 53/81 target entries remain comparison scope. See
[independent compound scopes](compound-owner-scopes.md).

| Source form | Complete candidate bytes | Finding |
| --- | ---: | --- |
| Direct float assignment in three result cases | 14,197 | Resolves destinations earlier and changes x87 stores |
| Explicit local float results | 14,141 | Still has store/tail-join differences |
| Separate deletion/static return arms | 14,125 | Moves exit blocks and retains a different complete layout |
| Conditional integer destination pointers | 14,205 | Expands branches instead of recovering EAX destinations |
| Double fmod intermediates | 14,189 | Adds conversion/register differences |
| Stage radius, angle and Y destination | 14,137 | Recovers Y lifetime; X mask/register order still differs |
| Stage both circle destinations | 14,137 | Recovers circle sequence but changes later camera operands |
| Circle staging plus accumulating lerp | 14,141 | Introduces x87 multiplication and shrinks frame to `0x10C` |
| Circle staging plus boolean deletion result | 14,145 | Changes callback/exit joins and return register |
| Reverse D3DX camera-add arguments | 14,137 | Complete raw owner unchanged from both-pointer form |
| Two scalar camera-component forms | 14,137 each | Do not preserve all original component operand orders |
| Declare circle output pointers before inputs | 14,137 | Does not prevent camera regression |
| Vector camera compound update | 14,137 | Does not prevent camera regression |

The native circle-position case has **146 bytes**; baseline has 150.
Explicit radius/angle reads followed by Y then X destination resolution
recover its 146-byte instruction sequence and five-call order. The case also
has one constant reference. It is **not** a comparison unit or an exact result.

The complete-owner regression detects an additional change outside this case:
camera-follow Y switches from field-first to global-first addition, and Z
switches the other way. Original X/Y load the entity coordinate first; original
Z loads the camera delta first. These are real floating operand differences,
not relocations. The independent code-outside-case check refuses them; its
scope is not narrowed to excuse the change. Reversing vector arguments,
scalar component expressions, declaration order and vector compound update
do not retain both the circle recovery and the other original instructions.
The entire source trial is therefore restored, including the proposed TODO
update. Do not repeat these forms as new hypotheses.

The frozen circle-first full strict audit still reports six unbound fields:
two calls each to `__CIfmod`, `__libm_sse2_acos_precise` and
`__libm_sse2_atan_precise`. No binding is invented. Complete extent, integer
destination registers, floating stores/tail sharing, random-radius math,
world-freeze branch direction and the static-script return join also remain
open. Missing-field refusal is not the only reason this owner cannot pass.

Keep `.analysis/anm-interpreter-results-work/`: all source forms/build logs,
complete code/data/relocation packets, trial index, baseline, circle-first,
last-trial and restored images, focused/canonical diagnostics, the failed
partial-retention regression and code-outside-case refusal logs. The old
`final-focused-audit` is the abandoned circle-first diagnostic; the restored
canonical report and restoration regression are authoritative.

## Initial trial restoration

Final incremental **PDB age 558**, source input
`80da752f1d593ebbb54bc5fecf92210566c8ba0ed0acb6e05ce1e4659e99259d`,
matches the starting source. All **1,215 annotation results and diagnostics**,
**893 exact / 63 mismatch / 259 incomplete**, **182,330 exact primary bytes**
and all **956 unit definitions** are preserved. All **1,719 native owners**
remain raw-identical (**527,136 bytes**), with unchanged addresses/extents,
all image base relocations and the entire raw `.text`. The restored strict
audit, progress check and `final-regression.json` pass. Source-origin review
remains open; Factory acceptance was not submitted. These measurements
describe the initial restored checkpoint, not the current build or publication
state. Later retained work is described below.

## Current ANM integer and radius inputs, 2026-12-01

The historical 14,141-byte baseline above is superseded. The allocation
baseline below owns 14,177 bytes and retains the target's 0x114 local frame,
but its reviewed switch mapping still fails. Common writeback first advances
that source to 14,173 bytes; the retained polar input pair below restores
14,177 bytes and passes the reviewed switch mapping. A 164-owner comparison
of AnmVmRun, AnmLoaded, BulletManager, Laser, LaserInfinite and BombMain
preserves 138 local passes, including the closed script start and Aya start.
Factory acceptance remains `not-submitted`.

Complete code decoding locates four differing switch groups and the entrance
freeze branch:

- ISET_ADD (112) and IMUL (106) retain the integer destination in ECX rather
  than EAX, adding a two-byte return-value copy in each case.
- CIRCLE_POS_RAND (131) exchanges the two bound homes and folds the sampled
  radius into a memory MULSS operand. This is four bytes shorter, balancing
  the two integer copies in the complete owner extent.
- SCROLL_MODE (312) accumulates the V-address merge in ECX instead of EAX.
- The final GameThread freeze test reverses the conditional branch and its
  following unconditional jump.

These opcode numbers come from the reviewed tables and the actual dispatch
biases: the first map indexes opcode + 1, while the second indexes opcode -
301. The old diagnostic case labels and the earlier short handoff must not
be read as ANM opcode numbers. The V-address difference belongs to 312,
not layer 304 or ignore-game-speed 432.

New source controls are retained under `.analysis/anm-integer-inputs/`:

| Control | Complete bytes | Finding |
| --- | ---: | --- |
| Direct integer destination macros in 106/112 | 14,237 | Duplicates the resolved/raw destination tails |
| Shared explicit integer destination resolver | 14,177 | Complete raw owner and all 164 scope bodies unchanged |
| Integer sum passed to a writeback helper | 14,177 | Same complete raw bodies |
| Ordinary Float2 radius bounds | 14,173 | Uses x87 multiply/add and shrinks the frame to 0x10c |
| Sample result with real volatile bound references | 14,177 | Keeps the radius mismatch and changes homes elsewhere |
| Explicit V-address value and mask merge | 14,177 | Same complete raw bodies |
| Acquire integer destination before value arguments | 14,185 | Keeps the pointer across getters in ESI and spills a script input |
| Explicit resolved/raw pointer assignment arms | 14,237 | Duplicates the same destination tails as the direct macros |

The three byte-neutral controls also preserve PDB contributions and module
identities, all linked-field targets and relocation footprints. Their four
internal switch labels can be renumbered; the private controls check the
unchanged interior target addresses and field encodings before allowing that
label-only difference. No Oracle comparison rule changes.

All trials are restored. `restored-final.json` verifies the original build-input
identity, complete 164-owner results and all 138 earlier passes. Follow the
two integer destinations and their competing temporaries through native
allocation before trying more aliases; the pointer's early acquisition
already demonstrates the cost of extending its lifetime across the getters.

The focused read-only NColor observation in `integer-allocation/` exits
normally and reproduces all 164 complete ordinary bodies, PDB contributions,
linked fields and relocation footprints. Its entry and return walks contain
5,649 and 5,017 tuples and both terminate without a cap. The raw trace and
`integer-priorities.json` identify ADD and ISET_DIV through their
instruction-address definitions and final add or sign-extension/divide stores.
The second pointer was initially misidentified from its repeated `_p` name;
points 737–751 belong to ISET_DIV (118). IMUL (106) instead has the pointer
at 1078–1091. Match the operation as well as the pointer name:

| Value | Points | Priority | Register |
| --- | --- | ---: | --- |
| ISET_ADD destination | 436–448 | 2440 | ECX |
| ISET_ADD second value | 429–447 | 1812 | ESI |
| ISET_ADD sum temporary | 447–448 | 5646 | EAX |
| ISET_DIV destination | 737–751 | 2344 | ECX |
| ISET_DIV divisor | 730–750 | 1716 | ESI |

The ADD temporary is not tied with its destination. The corrected MUL
region and scratch choice still need separate observation; the scores alone do
not prove why the original source selects EAX for both pointers. An earlier
observation of all costs and phases under `allocation/` hit its driver timeout
after recording costs and part of allocation. It has no normal-exit control;
use the completed focused observation above.

### Available intervals confirm the actual ADD and MUL conflicts

Two further read-only links reproduce the same 164 complete bodies and
metadata. `integer-regions/` follows ADD and the division control;
`writeback-regions/` adds the actual IMUL pointer and product. The latter
has ten paired selector/order calls, complete BV and interval-list walks,
and normal exit. See `regions-control.json` and `regions-summary.json`
in each directory.

| Actual MUL value | Points | Priority | Register |
| --- | --- | ---: | --- |
| Destination | 1078–1091 | 3276 | ECX |
| Product temporary | 1089–1091 | 5645 | EAX |

Both mismatching pointers explicitly prefer EAX. Their candidate vectors
still contain EAX, ECX, EDX, EBX, ESI and EDI; the selector falls back to the
default order EAX, ECX, EDX, EBX, EBP, ESI, EDI. This is an availability
conflict rather than a preference for ECX:

- ADD needs 436–441 and 444–448. After its sum receives EAX, the latter
  available interval splits from 444–458 into 444–447 and 448–458.
  Neither remaining interval covers 444–448; ECX covers both required ranges.
- MUL needs 1078–1083 and 1086–1091. Its product receives EAX first and
  splits 1086–1101 into 1086–1089 and 1091–1101. ECX still covers both
  pointer ranges, and the selector returns ECX.

The 737–751 division pointer also prefers EAX, but its required 745–751
range cannot fit the available 745–748 / 751–761 intervals. That result is
a control for the division case, whose destination register already agrees
with the target; it is not evidence about the mismatching multiply.

### Retained common integer writeback

ADD and MUL now assign an actual `integer_destination` and `integer_result`,
then enter the shared `write_integer_result` block. The complete emitted
owner is 14,173/14,177 bytes. ADD recovers the target's instruction sequence;
MUL recovers its EAX destination and ECX product, with the constant reload
still scheduled after IMUL instead of before it. The 0x114 frame survives.
The random-radius case, V-address merge and entrance freeze branch also
remain different. The complete owner remains incomplete and adds no exact
credit.

`shared-int-writeback.json` preserves all 138 earlier local passes in the
164-owner scope. `shared-int-writeback-control.json` checks the other 163
complete bodies, PDB ownership/extents and relocation footprints, comparing
every byte after binding each changed field to the same symbol/object or
the same interior offset. The shared source block is duplicated into the
two native handler tails. The preceding allocation scores belong to the
14,177-byte baseline; the new scores have not been observed.

Four additional controls are restored: a reference-returning inline lvalue
resolver, an out-of-line integer-reference getter, `register` on the two
existing pointers, and a function-scope pointer shared across all six
explicit integer handlers. They preserve all 164 native bodies and bound
destinations. The getter alternative also preserves its complete 170-byte
local pass; its changed public name is explicitly paired in that control.
Their reports and complete controls are retained beside the writeback work.

The pinned prioritizer's one-block path at RVA 0x246214–0x24622b stores
`base + first - last`. NColor supplies the point count from
`NColInitializeSyms`, whose linear walk also counts non-command tuples.
The sum and product scores imply the same base of 5,647. This explains why
the short result lifetimes outrank the weighted, cross-block pointers;
renaming or aliasing the destination alone leaves that competition intact.
The shared writeback changes their control flow instead. Locating evidence
is in `NColPrioritizeCandidates.txt`, `NColInitializeSyms.txt` and
`priority-base-callers.txt`; these intervals do not infer cold compiler
ownership.

### Retained polar random input pair

`CIRCLE_POS_RAND` now obtains its two real RNG draws through a private
`AnmPolarSample` value. The helper draws the angle first, multiplies it by
pi, then draws the signed radial sample. Script bounds are still read before
either draw; scaling, coordinate calculation and destination resolution keep
their order. The helper inlines into `run`.

This separates the radial sample from its later scaling. C2 materializes
the raw sample and emits register-to-register MULSS instead of folding it
into a memory operand. The missing four bytes return, giving the complete
14,177-byte owner, its 0x114 frame, reviewed switch map and 583 bound linked
fields. The strict local result is mismatch: 14,142 matching bytes and 35
different bytes. No complete-owner exact credit is added.

The remaining differences are the freeze branch sense, MUL's constant reload
schedule, the radial bound homes and SSE registers, V-address OR direction,
and the FSET_RAND back edge. That last jump goes to offset 0x220 instead of
the target's 0x21a, which initializes ESI to 0x100. The earlier locating diff
hid this displacement by replacing large addresses with a common token;
the complete strict comparison includes it.

Evidence is under `.analysis/anm-radius-flow/`. `final-polar-sample.json`
compares the affected 164 owners and preserves the same 138 local passes.
The corresponding complete-body control checks the other 163 owners,
including bound destinations, PDB ownership/extents and relocation footprints.
One merged floating constant changes its contributing object from LaserLine
to Laser; the control verifies its named bit pattern against actual bytes
before pairing those equivalent copies. Ordinary function identities remain
bound to their original objects.

| Restored control | Complete bytes | Finding |
| --- | ---: | --- |
| Ordinary bounds, range computed between RNG draws | 14,169 | Shrinks the frame to 0x10c |
| Radius field declared before angle | 14,177 | Same 35 differing bytes |
| Ordinary bounds with the input pair | 14,173 | Loses the complete owner extent |
| Braced aggregate return of the two RNG draws | 14,177 | Worsens to 54 differing bytes |
| Pass sample and bounds through `anm_lerp` | 14,173 | Loses the complete owner extent |
| FSET_RAND jumps outside the dispatch loop | 14,377 | Duplicates surrounding control flow |
| Separate V-address mask and OR updates | 14,177 | All 164 complete bodies and bound destinations unchanged |

Keep the common integer writeback as well as the input pair. The next useful
compiler observation should follow the current radial sample and bound homes;
the earlier allocation points describe the pre-writeback source.

### Current polar stack allocation

A read-only link of `c29ca83` reproduces all 164 complete ordinary bodies,
linked fields, PDB contributions and relocation footprints. NColor's entry
and return walks contain 5,652 and 5,019 tuples; StackPack's two walks each
contain 5,019. All four terminate without a cap, and the link exits normally.
Evidence is `allocation/stackpack-control.json`, `stackpack.jsonl` and
`polar-stack-summary.json` under `.analysis/anm-radius-flow/`.

The defining tuples still read argument 2 before argument 3. Their canonical
stack symbols identify the actual minimum and maximum, rather than merely
matching repeated local names. StackPack enumerates 87 objects:

| Value | Element | Recorded references | Final compiler offset | Native ESP offset |
| --- | ---: | ---: | ---: | ---: |
| Minimum | 19 | 3 | -272 | 0x10 |
| Maximum | 56 | 2 | -268 | 0x14 |
| Radial sample | 57 | 2 | -208 | 0x50 |
| Angle | 58 | 2 | -248 | 0x28 |

Minimum and maximum conflict in the recorded graph. The minimum is enumerated
before the maximum and receives the earlier slot; the angle and radial sample
already occupy the target's homes. NColor's entry also already contains the
SSE range subtraction, sample load, multiplication and addition. The remaining
SSE operand choice therefore is not an x87-to-SSE lowering difference in this
retained version. Removing bound volatility restores their target homes but
folds the radial sample into memory MULSS, as the preceding source control shows.

For future observers, read the short function name directly before enabling
the cached tuple walker. Reading whole pages before filtering every function
made this combined observation take about twelve minutes. Reuse its completed
evidence rather than repeating that overhead.

The following current-context source controls are restored. Each preserves
the same 138 preceding local passes in the 164-owner scope:

| Control with ordinary bounds | Complete bytes | Finding |
| --- | ---: | --- |
| Return a computed circle point from an inline helper | 14,089 | Helper stays out of line, adds an unbound call and shrinks the frame to 0x10c |
| Force that helper to inline | 14,173 | Frame returns to 0x114; radial sample still folds into memory MULSS |
| Update `sample.radius` in place | 14,173 | Still loses four bytes |
| Use the existing `Float2` for the sample pair | 14,173 | Still loses four bytes |
| Inline a vectorcall scalar scaling helper | 14,173 | Does not restore the missing sample load |
| Direct RNG-to-`anm_lerp` expression from the reference | 14,173 | Same failure in the current integer-writeback context |

The last five controls keep the 0x114 frame. Their source/native snapshots
and complete affected reports use the labels `circle-result-inline`,
`update-polar-sample`, `vector-polar-sample`, `vectorcall-scale` and
`direct-lerp-input`. Preserve the retained input pair and volatile bounds
while following the actual SSE candidates and available intervals; changing
the value container or an already-inlined helper does not solve this choice.

### Current radial SSE allocation

The focused `sse-regions/` observation exits normally and reproduces the same
164 complete ordinary owners and metadata. Its NColor walks again contain
5,652 and 5,019 tuples. Sixteen available-register calls and twelve ordering
calls have matching returns; all recorded BV and range lists terminate.
`regions-control.json` checks the ordinary output, while `regions-summary.json`
binds each selected register symbol to its exact surviving IR definition.

| Value | Points | Priority | Preference | Selected register |
| --- | --- | ---: | --- | --- |
| Range | 1766–1770 | 5646 | None | XMM0 |
| Radius | 1769–1775 | 5644 | None | XMM1 |

Both candidates initially include all eight scalar SSE registers. The range
is considered first. Before it is allocated, XMM0's available 1763–1776
interval covers either value. Afterwards that interval is split into
1763–1766 and 1770–1776. Neither remaining piece covers the radius's
1769–1775 requirement. XMM1's 1763–1825 interval still covers it, and the
selector returns XMM1. The range could also have used XMM1 when first selected;
the conflict is caused by its earlier allocation, not an explicit preference.

The scalar selector IDs 189/190 alias canonical XMM storage symbols 93/94.
Their available-interval columns remain 189/190. Unlike the preceding GPR
observation, the descriptor's canonical symbol ID is not the candidate ID;
its symbol pointer matches the selected alias's canonical-symbol pointer.
The raw trace key `occupancy` contains available intervals, not busy intervals.

The target needs the sampled radius in XMM0 and the range in XMM1. Follow
coalescing of the sampled input with the scaled result: that combined
1769–1775 lifetime loses to the shorter range. The restored source still
has the complete 14,177-byte, 35-difference result. `restored-stack-controls.json`
and its complete-body control verify all 164 original bodies and bound
destinations after the failed source trials.

The last two pre-handoff controls are also restored. `accumulate-radius`
updates one scalar from width to product to final radius; it keeps the reversed
SSE roles and adds a separate minimum load, growing the owner to 14,181 bytes.
`split-integer-multiply` separates the destination load from `*=`; its complete
164-owner control is byte/field/extent neutral. Neither is retained.
The prepared scaled-sample helper was never built or evaluated; its scratch
plan is removed. No source trial remains pending at handoff.

`handoff-restored.json` is the final incremental affected-scope report.
`handoff-restored-control.json` verifies all 164 bodies and bound destinations
against the retained polar source. Its small private helper and both native
input sets survive the cleanup, as do the complete `allocation/` and
`sse-regions/` observation/control pairs.

## Freeze branch formation (2026-12-02)

This 14,177-byte checkpoint matched 14,142 bytes. At +0x13b,
the target branches on a set GameThread flag to the zero-return path and
otherwise jumps to script dispatch. The candidate branches on a clear flag
to dispatch and otherwise jumps to the zero-return path. Both sequences have
the same extent. This entrance pair accounts for five differing bytes.

A read-only observation now follows this condition through `InitialOpts`,
`PreLower` and `Lower`. At `InitialOpts` entry, the VM-mask, null-thread and
final thread-flag guards already share one false-path label. The final guard
has condition code 1, consistent with its eventual JE. Its tuple identity,
condition and shared guard destination survive through `Lower` return; the
four hooked inversion helpers never receive this tuple during those phases.
The hooks do fire on other branches. This does not establish the target's IR
or cover transformations after lowering.

Evidence is under `.analysis/anm-freeze-tracing/`: `freeze-summary.json`
selects the three guards and the six snapshots; `events.jsonl` retains the
inversion calls. Each snapshot deliberately covers only the first 800 tuples.
The observer exits normally. `control.json` verifies identical raw `.text`,
relocations and all 98 complete related PDB owners; `.rdata` differs only in
debug identity. `.analysis/freeze-width-final.json` restores all 98 verdicts,
extents and matching-byte counts, including all 76 preceding passes.
`final-code-control.json` also verifies the final raw code and relocations
against that observer's ordinary image.

The following source controls are restored. Every completed 98-owner replay
preserves all 76 preceding passes. The scope includes all AnmVmRun owners,
61 unique caller names found in target/candidate direct-call scans, and the
22-owner text scope restored after the width controls.

| Source control | Interpreter bytes | Result |
| --- | ---: | --- |
| Read the full GameThread flag word | 14,177 | Same 35 differing bytes |
| Process the interrupt arm first | 14,177 | Same 35 differing bytes |
| Route freeze to a separate zero-result label | 14,177 | Same 35 differing bytes |
| Put the final thread flag in an inner `if` | 14,177 | Same 35 differing bytes |
| Remove only freeze's redundant `result = 0` | 14,185 | Extends the entry zero's lifetime and changes the prefix |
| Restore game speed and return zero inside freeze | 14,209 | Adds an early game-speed reload and changes return sharing |
| Test the two VM flag fields separately | 14,193 | Does not retain the combined-mask prefix |

Sources, build logs and full reports use `.analysis/anm-freeze-` prefixes.
The policy-helper audit is excluded: a subsequent source/build change began
before it returned, and the Oracle refused it with `Oracle inputs changed
during evaluation`. Its failed log and diagnostic-only native diff remain;
no complete-scope result is claimed for it. Follow branch-target forwarding
and initial guard construction before repeating return-value or arm-order
rewrites.

## Random-float reentry and polar bounds (2026-12-03)

The FSET_RAND tail at `+0xb6d` differs only in its jump displacement.
The target goes to `+0x21a` (reload ESI with `0x100`); the candidate goes to
`+0x220`, after the reload. The instructions in the native handler do not
write ESI. Other case tails already reach both dispatch entries, so this is
not a reason to change the whole interpreter loop.

Replacing the local advance and `continue` with the shared advance via
`break` makes C2 jump from `+0xb43` into an earlier floating writeback tail
at `+0x7ba`. It removes the target's dedicated store/advance path and shrinks
`run` to 14,133 bytes. Splitting the variable and raw-argument stores into
explicit arms before the same `break` produces 14,189 bytes. A distinct jump
into the shared advance would not by itself explain how the original
retained the dedicated native tail.

| Other source control | Complete `run` result |
| --- | --- |
| Update `address_v` in a local copy of the flags word | Unchanged: 14,142/14,177 |
| Put the existing volatile bounds in a maximum-first record | 14,073/14,177; bounds move to ESP+`0x4c`/`0x50` and other cases' shared stack homes change |
| Declare separate maximum and minimum before reading either bound | Unchanged: 14,142/14,177 |
| Scale the radius inside the polar sample producer, taking ordinary bounds by value | 14,169 bytes; complete extent differs |

All controls are restored. `.analysis/anm-large-owner/restored.json` checks
98 owners and reproduces the preceding verdicts, extents and linked-field
results, including 76 passes and all 583 fields in `run`. Trial snapshots and
reports are beside it. Follow the FSET_RAND reentry through branch forwarding
or the radial sample through folding and allocation; reversing bound
declarations does not recreate the target's stack homes.

### Integer multiply and the constant reload

The read-only link in `.analysis/anm-large-owner/` reproduces raw `.text`,
relocations and all 98 complete PDB owners against the ordinary link
(`native-phases-control.json`). The debugger exits normally. Both NColor walks
(5,652 and 5,019 tuples) and all four Schedule/PreEncode walks (3,788 each)
terminate. The complete scope still has 76 local passes, with `run` at
14,142/14,177 (`fset-explicit-restored.json`).

At Schedule entry, the IMUL is tuple 744. A `0x7c8` tuple follows it, then the
integer result store, two instruction-advance operations, and finally the
XMM1 constant reload at tuple 749. Schedule moves the same reload (with the
same operand pointers) ahead of the result store, to tuple 746; it remains
after the `0x7c8` tuple and IMUL. PreEncode returns with that order. The target
instead places the reload between the destination load and IMUL.

`SchBlockTail` stops on `0x7c8` with tuple type `0x16`: C2 RVA `0x219a1d`
checks the opcode and the matching path returns the annotation itself.
Schedule takes that return as the end of its graph and proceeds from its
successor. The reload and multiply are not competing nodes in one graph.

### Specialize the writeback without changing FADD

Moving the calculation behind a multiply/replace condition in the common
writeback recovers all eleven IMUL differences, with the original EAX
address, ECX product and reload order. The only other changed bytes are 31
new differences in FADD (`+0x82b` through `+0x854`). The complete owner is
still 14,177 bytes with 583 bound fields, but matches only 14,122 bytes.
`.analysis/anm-large-owner/imul-loop-repeat.json` and the calibrated ordinary
images in `.analysis/anm-fadd-base-a/` and `.analysis/anm-fadd-allocs/` retain
this comparison. Every affected local pass survives.

The paired read-only links compare raw text, PE relocations and all 98 PDB
owners against their respective ordinary builds. Both exit normally and
capture Lower and NColor entry/return around FADD in 1,300-tuple prefixes.
The `0x723` add at Lower entry already has different source operand order:

| Source | First operand | Second operand |
| --- | --- | --- |
| Retained baseline | Destination value (memory) | Decoded increment |
| Conditional writeback | Decoded increment | Destination value (memory) |

At Lower return, the baseline loads the destination into the accumulator;
the variant loads the increment and folds the destination read into the add.
This precedes NColor allocation. The earlier expression evidence and retained
source are below.

All source controls are restored. Directly writing IMUL before the shared
label gets the reload order but swaps the integer register roles (14,181
bytes). A separate label before the product returns to the baseline. Testing
the saved opcode instead of a writeback mode produces 14,193 bytes. A record
for the same mode and operands matches 14,114/14,177. Naming a reference or
calling an inline FADD helper keeps the 14,122-byte match, while separately
reading the raw float before decoding it shrinks the owner to 14,173 bytes.
The `imul-*` reports and source snapshots are in `.analysis/anm-large-owner/`.
`imul-final-post-controls.json` confirms the baseline source identity and all
98 restored owner results.

### Retain the multiply reload and both float adds

The early phase comparisons in `.analysis/anm-fadd-keys-a/` and
`.analysis/anm-fadd-keys-b/` reproduce the respective ordinary text,
relocations and 98 complete owners. FADD has memory first at InitialOpts
entry in both builds. The conditional writeback has already assigned its
increment ordinal `0x380`, instead of `0x1f`. By InitialOpts return only its
increment comes first. PreLower returns with the same memory-operand key
`0x14008` in both builds, but the increment rises from `0x103e0` to
`0x17000`, which preserves the reversed order. The prefix snapshots retain
the actual selected add and both operand records.

Moving just the FADD local to function scope still gives 14,122/14,177.
Using the same decoded `float_addend` in FSET_ADD and FADD preserves both
original floating handlers, and the conditional integer writeback keeps the
original multiply reload. The retained build matches **14,153/14,177** bytes.
All eleven changes are at `+0x91b` through `+0x925`; every one agrees with the
target. The sole base-relocation change moves the constant reference from
`+0x922` to `+0x91f`. Raw `.text` outside those eleven bytes is identical, and
all other 97 affected strict results are unchanged (`imul-retained.json` and
`imul-retained-delta.json` in `.analysis/anm-large-owner/`).

At this checkpoint four sites remained: the freeze guard, radial stack/SSE
allocation, scroll-mode merge and random-float reentry.

### Share the live-VM result

The inactive-script and world-freeze guards now jump to `keep_vm`, the same
zero-result assignment reached after a successful script tick. The interrupt
body and the common game-speed restoration are unchanged. Sharing just the
freeze return with a new label had not changed its branch; sharing the actual
result assignment with the other live-VM paths does.

The strict report `.analysis/anm-large-owner/freeze-final.json` matches
**14,158/14,177** bytes. The final freeze guard now jumps to the return path
when the thread flag is set, as in the target. The five corrected bytes are
the conditional opcode and displacement plus the following jump's displacement.
All other raw `.text` bytes, base relocations and 97 related strict results
agree with the preceding source (`freeze-final-delta.json`). The two float
adds and the integer multiply remain matched. Three sites remain: radial
stack/SSE allocation, scroll-mode merge and random-float reentry.

### Locate the reentry and scroll operands before encoding

The calibrated link in `.analysis/anm-vm-pass-a01/` uses the preceding
multiply checkpoint. It exits normally and reproduces the ordinary text,
relocations and 98 complete owners. The seven tuple walks finish without
truncation. `dispatch-phases.jsonl` retains the selected branches, labels and
operand lists.

The FSET_RAND backedge points to one dispatch label from Lower entry through
Encode entry. NColor adds the separate `0x100` transfer immediately before
that label; the branch retains its original destination. The transfer
becomes the ESI reload at `+0x21a`; the label becomes `+0x220`. The script's
Bézier move uses SI to test the variable mask for argument 8. Investigate how
NColor selects incoming edges for its transfer, not how Encode writes the
jump displacement. A named random-value destination, a reused float operand,
and explicit double promotion at the competing FSET_MOD tail all leave the
shared-advance version at 14,133 bytes.

The scroll V-address OR receives the shifted mode before the masked flags
word at Lower entry. NColor then writes the OR result back to the mode's
allocated location. Manually packing the disjoint fields with addition or
XOR changes only the opcode, not that order or destination; using one decoded
flag argument for no-parent position and both scroll dimensions changes
neither. These controls and the earlier alternate polar draws are restored.
`.analysis/anm-large-owner/post-freeze-restored.json` retains 14,158 of
14,177 matching bytes and the same other 97 results.

### Share the random range without joining the draws

The paired Lower and NColor traces in `.analysis/anm-polar-ir-a1/` and
`.analysis/anm-polar-ir-b1/` reproduce their ordinary text, relocations and
98 complete owners. Both builds enter PreLower with the draw first in the
radial multiplication. Ordinary bounds let PreLower substitute the bound
subtraction, giving that operand key `0x10464b6` against the draw's `0x1d5e2`.
The operands exchange places and Lower receives the draw as a memory source;
NColor keeps it there. With the old volatile bounds, the range retains the
lower leaf key and Lower emits a separate load for the draw. Reordering the
printed multiplication is not enough to prevent the substitution.

FSET_RAND and CIRCLE_POS_RAND now supply the actual scale to one dispatch
block. Each uses its own draw and multiplication path: the scalar draw
still multiplies in x87, while the polar case retains the original SSE
operands and both bounds' stack homes without volatile bounds. A single
common multiplication materialized the scalar draw too early and failed the
complete switch comparison. The first split-multiply version recovered the
polar block but commuted camera follow's Y sum. Using references to the
actual position and camera restores that sum as well as X and Z.

`polar-final.json` matches **14,174/14,177** bytes, including all 583 linked
fields and the complete switch tables. Only the sixteen polar bytes change
from the preceding `.text`; all match the target. Base relocations and all
other 97 strict results are unchanged (`polar-final-delta.json`). At this
checkpoint the FSET_RAND backedge and two V-address encoding bytes remained.

### Bind the two scroll flag views

Binding references to both actual flag words' bitfield views in SCROLL_MODE
preserves the two input reads and updates, but writes the V-address OR into
EAX instead of ECX. The two corrected bytes at `+0x2f20` and `+0x2f22` are the
OR and store ModR/M bytes. All other raw text, base relocations, linked
fields and 97 related strict results agree with the polar checkpoint.

`scroll-final.json` and `scroll-final-delta.json` in `.analysis/anm-large-owner/`
record the **14,176/14,177** match. Only the FSET_RAND backedge displacement at
`+0xb6e` remains. Switching the scalar branch of the new random-range block
to the common `break` reduces the complete extent to 14,157 bytes; the
separate scalar advance is retained in that checkpoint.

### Share the scalar writeback and advance

Joining only the instruction advance with the integer writebacks makes
FSET_RAND reach the ESI reload at `+0x21a`, but moves its XMM1 constant
reload past the store and advance. Joining before the writes solves both:
the shared block selects the scalar random or integer writeback, then
advances the script. The scalar draw and x87 multiply stay together in
that block's random arm. The polar draw and its coordinate writes keep
their own path.

The ordinary incremental build now passes all **14,177 bytes**, both
complete switch tables, and **583 linked fields** for `AnmVm::run`. The only
raw text change from the preceding checkpoint is `+0xb6e`, `ae` to `a8`.
The original reload and store schedule is unchanged, as are PE relocations
and the other 97 affected strict results. The normalized complete owner has
SHA-256 `e61c159d14ce1de65dc7d2a21c23dfd39e0c9118a180d57466c949b3226d1c58`.
See `.analysis/anm-large-owner/run-exact.json` and `run-exact-delta.json`.
