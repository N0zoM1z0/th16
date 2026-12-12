# Line EX cursor, aliasing and loop layout

The active owner is `LaserLineInf::run_ex` at `0x431fe0`, in `src/Laser.cpp`.
Its independently reviewed target owns 1,588 bytes: 1,550 code bytes, two
alignment bytes, five absolute jump entries and a 16-byte selector map.
There are 327 actual code instructions. Older linear measurements also
decode the tables and must not be used as code-only instruction counts.
The scope comes from [the remapped-owner review](remapped-owner-scopes.md).

The retained typed-blend/get_point checkpoint owns 1,592 bytes and remains
incomplete in the local strict audit. Its cursor calculation, EDX entry index, ECX type,
BLEND masks and both branch-local member increments agree with the target.
Qualified get_point inlining repairs SHOOT's X input order. The remaining
difference after code alignment is the common loop/return block's late position.
The 2026-11-26 restored-source report,
`handoff-cleanup-restored-strict.json`, rechecks nine complete owners: seven
pass, while Line EX and Line on_tick remain incomplete. The complete ordinary
Line EX body still hashes to
`29cd1e02444d8935f3ea1cf1a9efb48fefbf898ec06c6a3877541778ae85fdd5`.
All private controls and scripts below are in
`.analysis/line-run-ex-compiler/`; preserve that directory and the incremental
build. These diagnostic controls do not establish Factory acceptance.

## Cursor and index repairs

At checkpoint `2933b80`, the owner is 1,596 bytes. A volatile instruction
pointer introduces an extra stack store/reload. Following the finding in
[the curve EX investigation](curve-run-ex-compiler-trace.md), SHOOT should
advance the actual cursor for its paired command. The target computes
`this + 0x60c` and adds the scaled index, retaining the resulting pointer.

TAG consumes the saved entry index: `ex_index = index + 1`, rather than a
member increment. With the volatile pointer still present, this restores
EDX for that index. Removing the volatile pointer and advancing `ex` in
SHOOT fixes the pointer calculation, but initially puts index/type in
ECX/EDX and turns both BLEND member INCs into cached-index LEA/store updates.

Returning BLEND to the common completion path restores register roles but
shares away one required branch-local increment. Keeping its continuation
and assigning through the existing four-bit
`AnmVmFlagsLoFields::blend_mode` view instead preserves both memory INCs,
the target masks and EDX/ECX roles. This is the earlier typed-blend checkpoint.
Its complete raw body SHA-256 is
`9c3967ecdd40c11ea6cea8afbe00847a383337fcc3b9465910a4c5b846763b64`.
The four-byte extent difference still prevents a local strict pass.

## Loop placement is not lexical placement

The target's common increment, loop test and return follow SPEEDUP, beginning
at +0xae. The candidate puts them near WAIT at the function tail. This also
forces longer entry-guard and selector-range branches. Those branch sizes
are part of the complete owner and cannot be ignored as alignment.

An explicit shared `advance_ex` label provides a semantic marker without
changing the paired-cursor candidate's complete 1,596-byte body. At
`dop2_InitialOptsAndSetup` entry, the label and actual increment are directly
after SPEEDUP. Hardware link watches locate expression rewrites, but tuple
links also serve as temporary expression scratch and tuple addresses can be
reused. Follow the label in the current flow graph to measure block order.

`shared-advance-dfo-block-order.jsonl` follows `$advance_ex`, label ID
100088, at pass entry and actual return. `FgThreadDFOAndFreeDeadCode` first
reduces the graph from 82 to 80 blocks while leaving this block at index 29.
The following `FgChangeNextToDFOEx` moves it to index 73 of 81. Later graph
rebuilds change addresses and counts but keep its late placement. The normal
read-only replay reproduces all 1,596 ordinary bytes, SHA-256
`2ca7d5acb6655cc4c8209a223e567a4365366d4845b08c5bfb3937bdb1ea08cc`.

The graph layout derived from `FgChangeNextToDFOEx` is: graph +0 first block,
+4 last block, +8 DFO head; block +0 next, +0x10 DFO successor, +0x1c starting
tuple marker. A label record stores its character pointer directly at +4
and numeric ID at +0x28. This differs from the indirection used for backend
variable names.

Controls before the typed blend repair retain the earlier aliasing context:

| Control prefix | Complete bytes | Finding |
| --- | ---: | --- |
| `tag-index` | 1596 | Repairs saved-index use with the volatile cursor still present |
| `paired-command-cursor` | 1596 | Repairs cursor; exposes BLEND cached-index updates |
| `speedup-continue` | 1604 | Adds a SPEEDUP INC; loop test/return stay late |
| `explicit-default` | 1612 | Default/SPEEDUP share an early INC; another common INC stays late |
| `shared-advance` | 1596 | Explicit single advance label is byte-identical to paired cursor |
| `loop-index-guard` | 1608 | Loop-carried index moves to EBX and adds entry/latch copies |
| `fresh-index-guard` | 1608 | Same entire body as the loop-carried for-index control |
| `blend-common-advance` | 1580 | Repairs index roles but loses one BLEND increment |

The two 1,608-byte index controls have raw SHA-256
`dade840526bb654719423dfd20b3935747e57a5421ff1365a94596aa59d2e854`.
Neither is retained.

Controls from the typed-blend checkpoint distinguish source syntax, actual
aliasing changes and duplicated completion paths:

| Control prefix | Complete bytes | Finding |
| --- | ---: | --- |
| `typed-speedup-continue` | 1596 | Still leaves test/return late and adds a separate INC |
| `loop-exit-break` | 1592 | Replacing body returns with loop breaks is byte-neutral |
| `guarded-do-while` | 1592 | Entry guard plus do/while is byte-neutral |
| `named-origin-x` | 1592 | One-use X reference inside SHOOT is byte-neutral |
| `shared-origin-x` | 1588 | Shared PLAY_SOUND/SHOOT reference retains an EBX address and changes ACCEL's parameter setup; X order and late loop remain wrong |
| `speedup-last` | 1592 | Moves SPEEDUP within the jump-table region, without moving the common tail |
| `each-case-advance` | 1632 | Case-local increments remain separate and alter index/type allocation |
| `vector-add-shoot` | 1592 | D3DX vector addition followed by Z flattening is byte-neutral |
| `signed-switch` | 1547 | Removing the unsigned cast replaces the selector/jump table with a signed comparison tree; the cast is required by target evidence |
| `shoot-origin-vector` | 1592 | A shared vector pointer for the two coordinate reads is byte-neutral |
| `size-policy` | 1455 | Temporary size optimization removes the jump table and changes registers and zero materialization; it does not match the target |
| `wait-continue` | 1600 | Moves the common path before WAIT but retains an additional WAIT INC |
| `dispatch-check-header` | 1592 | An explicit shared check entered before dispatch is byte-neutral |
| `separate-shot-offset` | 1592 | Separate polar output grows the frame from 0x394 to 0x39c, without fixing X input order or the common loop position |
| `d3dx-shoot-add` | 1592 | The SDK free-function add is also byte-neutral in this owner, despite useful operand-order differences recorded for other owners |
| `value-vector-shoot-add` | 1588 | Value-returning addition grows the frame to 0x39c and packs the XY result with UNPCKLPS/MOVQ; neither X order nor common-loop placement is repaired |
| `coordinate-loop-shoot-add` | 1592 | A two-coordinate indexed loop is unrolled/normalized to the same entire checkpoint body |
| `scalar-shot-x-accumulator` | 1592 | A real scalar X accumulator also produces the same entire checkpoint body |
| `wait-timer-assignment` | 1592 | The ordinary timer assignment API in WAIT is byte-neutral against the forced inline helper |
| `explicit-ignored-anim` | 1592 | An explicit no-op case for opcode 2 is merged into the same complete default-path body |
| `tail-recursive-dispatch` | 1592 | The self call disappears, but the frame loses ESP realignment and uses EBP-relative slots; the common loop remains late |
| `definition-annotation-only` | 1592 | Removing the definition annotation is byte-neutral because the header declaration still enforces noinline; this does not test the effective inline policy |
| `advancing-origin-component` | 1592 | A real X-to-Y pointer advance is also normalized to the same complete checkpoint body |
| `opaque-polar-interface` | 1592 | Changing the helper destination to void* leaves Line and the complete 32-byte helper unchanged; the new decorated private name lacks bindings, so the trial is restored without changing Oracle configuration |
| `cached-unsigned-opcode` | 1608 | Capturing type once changes dispatch register use and folds ANGLE/WRAP flag updates to constants; X ordering and the late common loop remain wrong |
| `default-at-speedup-exit` | 1592 | An explicit default label at SPEEDUP's existing break, keeping the one common increment, is byte-neutral |
| `speedup-explicit-bound` | 1608 | Explicit SPEEDUP increment and exit guard retain a separate memory comparison and jump, plus the late common increment/test/return; no repair |
| `for-member-advance` | 1572 | Moving the member increment to a for-loop step removes required branch-local increments, folds away the saved TAG index, retains LOOP's decrement, and leaves X and the late common tail wrong |
| `effective-inline-policy` | 1592 | Removing noinline from both the Line declaration and definition is now a real policy control and is byte-neutral; six other focused owners pass and the on_tick diagnostic byte span is unchanged |
| `index-without-register` | 1592 | Removing the saved-index register keyword with the header restored is byte-neutral; the same six other focused owners pass |
| `wait-in-default` | 1601 | Moving WAIT into a guarded default removes the selector/jump table and changes index/type allocation and completion paths; use its full 1,601 code bytes for diagnostics |
| `polar-return-alias` | helper 34 | Returning dst in ordinary C++ adds MOV EAX,ECX to the complete 32-byte helper; the changed private name also lacks the existing independent binding. Restored before testing caller uses |
| `iteration-shooter-lifetime` | 1636 | The real shooter object declared per iteration keeps its constructor at loop entry, changes index/pointer allocation and does not repair X or the common loop |
| `terminator-switch-case` | 1580 | Moving zero termination into the switch changes index/type allocation and produces a nine-entry direct table with no selector; the target requires five entries plus the 16-byte selector |
| `shoot-get-point-context` | 1592 | Qualified get_point inlining repairs only the X input pair; retained as the new baseline, with the common loop/return layout still incomplete |
| `step-dispatch-lambda` | 130 | The command lambda remains a separate native call; the complete caller has no switch table and one unbound new callee. Rejected using its actual 130 code bytes |
| `typed-shared-advance` | 1592 | Repeating the single named advance under the current typed-blend/get_point context reproduces every retained byte |
| `compound-command-guard` | 1592 | Moving bounds, zero termination and slot blocking into one while condition is fully byte-neutral |
| `wait-first` | 1592 | Moving WAIT before SPEEDUP in source is fully byte-neutral; lexical order does not repair its completion path |
| `forced-command-step` | 1744 | A forced-inline command step removes the extra call but folds the by-value cursor into indexed field addresses; the common loop stays late |
| `forced-command-step-reference` | 1592 | Passing the cursor by reference restores its retained address, but regresses X. Every byte equals the earlier typed-blend checkpoint, despite the qualified get_point call inside the helper |
| `for-step-with-restart` | 1592 | A for-loop common step with explicit restart gotos preserves all branch-local increments and reproduces every retained byte; unlike the earlier for-member control, it does not remove those increments |
| `get-point-speedup-continue` | 1596 | Under the retained get_point context, the separate SPEEDUP increment remains and jumps past the shared XMM1 zero. The late common increment/return also remains |
| `typed-fresh-index-guard` | 1592 | A fresh saved index before the bound check is now fully byte-neutral under typed blend/get_point. The older 1,608-byte result belongs to the earlier manual-mask context |
| `unsigned-wait-case-constant` | 1592 | Explicitly casting the WAIT case constant to u32 changes neither its reader representation nor any native owner byte |
| `void-command-step-reference` | 1592 | Moving dispatch and its shared increment into a forced-inline void step also reproduces the older typed-blend body: loop placement stays late and X regresses. The command-step helper family is rejected |
| `automatic-command-step-reference` | 87 | Ordinary inline leaves a native helper call. The complete caller has no switch table and one unbound new callee; diagnostics use all 87 code bytes |
| `wait-tail-recursion` | 1652 | Recursing only from WAIT retains the outer while source but loses ESP realignment and distributes several additional INCs; rejected |
| `typed-default-advance` | 1604 | Under the current aliasing/get_point context, explicit SPEEDUP/default advancement creates separate SPEEDUP, default and shared increments; loop placement remains wrong |
| `selector-only-local` | 1592 | A named u32 used only by switch is eliminated; all retained bytes and the rejected state-machine predicate are unchanged |
| `guard-and-selector-local` | 1600 | Using that local for the zero guard as well changes dispatch to ECX and LEA, but leaves the late common loop and unnamed candidate symbol |
| `natural-nonzero-setters` | 1592 | Using ordinary set() at OFFSCREEN, WRAP and WAIT instead of the forced-inline helper preserves every retained byte; the seven other closed/context owners still pass |
| `scalar-advance-phi` | 1592 | A next-index scalar joins SPEEDUP's result with the other normal completions before publishing it. This reaches the two-input integer PHI tail-merge gate, but safety rejects it; every retained byte is unchanged |
| `return-next-index-step` | 1716 | Returning the next index from the forced-inline command step introduces additional counter publication and grows the complete owner; the seven other closed/context owners pass |
| `pre-dispatch-next-index` | 1660 | Preparing SPEEDUP's next index before dispatch still fails the actual SSA safety walk and adds per-path counter calculations; the other seven focused owners pass |

The byte-neutral controls reproduce the checkpoint's entire raw body, not
just its code alignment. The shared-X control demonstrates why matching
extent alone is insufficient: its 1,588 bytes still fail strict comparison.
Failed source controls are restored after evaluation; the get_point repair is retained.

## Ordinary get_point inlining repairs X ordering

SHOOT now calls `LaserLineInf::get_point(hit_length, &shooter.pos)` and then
flattens Z. The helper already computes the polar offset and adds position;
its qualified call inlines without adding a native call. The complete owner
equals the earlier X-key counterfactual, SHA-256
`29cd1e02444d8935f3ea1cf1a9efb48fefbf898ec06c6a3877541778ae85fdd5`.
Only the common loop/return layout remains. Preserve
`Laser.cpp.get-point-x-repair-checkpoint` as the source baseline.

`get-point-x-operand-control-*` is a completed read-only compiler replay.
It exits normally and reproduces all 1,592 ordinary bytes. At canonical
sorting, shooter X remains a kind-2 field: the fix is not promotion to a
memory operand. Its field ordinal is now 657 and its key is 0x15220. The
other input is a kind-6 memory read through the inlined vector operator's
kind-2 `_v` formal, displacement zero, key 0x10008. The field therefore
sorts first. Previously, the direct this+0x54 memory input had key 0x10256dd
and sorted ahead of the field. Y retains the target's opposite ordering:
its memory key 0x102523d exceeds its field key 0x15260. This is an inlining
and address-tree effect, despite the equivalent source arithmetic.

The eight-owner checkpoint has six strict passes: enemy interpolation,
Line get_point (84 bytes), all three completed curve owners and the polar
helper (32 bytes). Line EX remains 1,592 bytes; Line on_tick remains 1,475
against 1,473. No Factory result is submitted by this diagnostic replay.

## Earlier SHOOT X ordering and complete observer boundaries

Earlier notes called the remaining coordinate mismatch Y. The real layout
is X at `this+0x54` and shooter `ESP+0x20`; Y is at `this+0x58` and
`ESP+0x24`. The target wants stack-first for X and heap-first for Y.
The candidate is heap-first for both. The corrected source TODO and future
controls must follow this field identity.

`loop-exit-break-canonical-full.jsonl` observes actual Lower, NColor,
CodegenUpdate and EmitFunction return PCs with matching stack pointers.
The replay exits normally and reproduces the entire ordinary 1,592-byte
owner; its `*-control.json` records full-body equality and SHA-256.
The observed sorter runs all occur during prelowering. They place the heap
memory expression before the scalarized shooter field: X has memory key
`0x10256dd` and scalar key `0x10120`; Y has memory key `0x10256e5` and scalar
key `0x101c0`. No further calls to that selected sorter are recorded through
actual emission return. The one-use X-reference and vector-add controls do
not repair final native ordering; naming alone is not sufficient.

Two probe boundaries required correction. `EmitFunction` entry precedes
allocation: it calls post-lower global optimization and global allocation
internally. Stopping there cannot establish that NColor was absent.
Also, RVA `0x78774` is `NColProcessCandidate` entry, not NColor return.
The 83 old `ncolor-exit` events in `paired-command-flow-complete.jsonl`
are candidate-entry snapshots. Its later codegen/flow/pre-encode snapshots
and full-body control remain valid. The newer canonicalization replay uses
real returns and preserves observation through emission.

The active questions are which later flow decision can place the actual
common loop block after SPEEDUP, and which real X address/value lifetime
produces the target's operand order. Keep these separate from failed lexical
label moves and byte-neutral syntax changes.


The signed-switch replay owns 1,547 code bytes, with 332 instructions and
no selector/jump table. Use `signed-switch-replay-*` for its native evidence.
The private alignment helper's usual 36-byte table suffix assumption does
not apply to this control; its explicit code extent is 1,547. The size-policy
control likewise has no selector/jump table and uses all 1,455 code bytes.

A retrospective diagnostic accidentally paired the old signed report with
a newer executable. Its native outputs are quarantined under
`signed-switch-wrong-build-*`; the strict reports were unaffected. The helper
now checks the executable SHA-256 against the strict report before writing
anything. `wrong-build-rejected.log` records the negative check, and the
current-owner positive control and signed replay use matching identities.
The signed replay has the same source-input identity as the original signed
build. Do not overwrite old native evidence from a report after replacing
the executable it names.


## A canonical-return swap does not reach native X ordering

`line-x-control-*` is an unmodified-compiler replay from the corrected
coordinate baseline. It exits normally and matches all 1,592 ordinary bytes,
including the switch tables, with the checkpoint's `9c3967...` raw SHA-256.
The paired `line-x-swap-*` replay changes only the X input chain, at six actual
FactCanonSort return PCs with matching stack pointers and threads. Its JSONL
records the memory-first chain before each intervention and the scalar-first
chain afterward. The X field is identified by the `_shooter` parent and its
8-byte subobject offset, rather than by a transient tuple address.

The modified-compiler replay also exits normally and emits the same entire
1,592-byte body, SHA-256
`9c3967ecdd40c11ea6cea8afbe00847a383337fcc3b9465910a4c5b846763b64`.
Its control explicitly records `compiler_modified: true` and
`source_acceptance: false`. This does not establish independence of X ordering
and loop layout: the intended X change did not survive to the native code.
The boundary follow-up below locates the restoration before Lower. Do not
assume that a FactCanonSort return fixes final SSE operand order.

`BombMain.cpp` and `Gui.cpp` contain useful D3DXVec3Add operand-order notes;
the SDK free function has three pointer arguments, unlike the member +=.
Here its complete native control is byte-identical too. The other owners'
source spelling is a hypothesis generator, not evidence that this owner has
been repaired.


## OptTree and OptLeftWeightTree restore the input order

`line-x-boundary-swap-*` adds an input-head hardware watch and snapshots at
actual pass entry/return. It uses the same source-input identity and complete
ordinary owner as the unmodified control. Its six canonical-return swaps
produce 20 watched writes, a normal process exit and the same entire ordinary
body. The tracked FADD remains in the actual program: it is root 271 at
prelower return and root 269 at Lower entry. Its first floating input is
already the heap memory at displacement 0x54 again at both boundaries.
Lower then changes opcode 0x723 to the 0x476 floating-add pseudo instruction;
this trace does not implicate Lower as the first restoration point.

The first restoring writes are in `OptTree` at RVA 0xd70bd, followed by
`OptLeftWeightTree` at RVA 0xd6818. Static disassembly from the public function
entries confirms a second source-chain merge sort in each. `OptTree` loads
the left key at 0xd704b and compares it at 0xd704e; the left-weight variant
loads at 0xd679c and compares at 0xd679f. Both read operand +0x18 and use an
unsigned descending comparison. The unchanged heap key 0x10256dd therefore
puts it ahead of the shooter-X field key 0x10120 after a list-only swap.
These RVAs belong to the pinned v141 C2, not the older cross-game compilers.

`line-x-weight-control-*` observes those actual comparisons without changing
them. It records two OptTree comparisons and one left-weight comparison in
each of two optimization rounds: all six have the same key pair. Its normal
exit reproduces all 1,592 ordinary bytes. The corresponding diagnostic
weight intervention changes that heap key from 0x10256dd to 0x1011f, just below
the scalar's 0x10120, at all six comparisons. This time prelower return and
Lower entry retain the scalar-first chain. Lower emits a register input
followed by the heap memory operand, and NColor preserves it.

The normal-exit counterfactual changes exactly the native X MOVSS/ADDSS input
pair into the target's order. All other aligned operations, including the
late common loop block, remain unchanged; the complete owner stays 1,592
bytes. Its raw SHA-256 is
`29cd1e02444d8935f3ea1cf1a9efb48fefbf898ec06c6a3877541778ae85fdd5`.
Preserve `line-x-weight-swap-*`, whose control explicitly excludes source
acceptance. This isolates a causal ordering input and leaves common-loop
placement unresolved. A natural source repair must alter the effective
expression decomposition/key and pass the unmodified compiler comparison.


## Shooter fields are reader equivalents, not SROA replacements

The read-only `line-sroa-control-*` replay exits normally and reproduces the
entire ordinary 1,592-byte owner with the same `9c3967...` raw hash and
`463620c2...` build-input identity. It observes actual entry and return for
prelower, GlobalOptimize, GoptScalarReplacementOfAggregates and Lower.
GlobalOptimize and SROA execute inside prelower in this run; public-symbol
address order alone does not establish the execution order.

SymNewEquiv creates shooter X, Z and Y while RdrReadProc imports the function.
The float equivalents have offsets 8, 16 and 12 and ordinals 9, 10 and 14.
The X creation comes through RdrExtract; its kind-2 field form already exists
at prelower entry. All three remain kind 2 with a zero replacement slot
(symbol +0x2c) across SROA, prelower return and Lower. There are no calls to
DoScalarReplacement in this owner's observed optimization interval. The
ordinary field import therefore explains their origin; a later SROA promotion
is not the cause of this candidate's X ordering. This does not establish which
field/address form the original source used.

Preserve the early `line-sroa-reader-snapshot-failure.*` and
`line-sroa-marker-snapshot-failure.*` traces separately. Their graph snapshots
were invalid: the reader result precedes usable flow state, and tuple marker
storage must not be traversed as an arithmetic destination. The completed
control restricts expression traversal to ordinary instruction nodes.


## A small if-chain control remains a comparison ladder

`if-chain-switch-probe.cpp` compares eight dense unsigned values, 1 through 8,
each calling a separate external action before a common counter increment.
With the pinned compiler's native `/O2` profile, omitting `/GL`, the if/else
form stays a linear comparison ladder. The explicit switch emits an eight-entry
jump table. The source, input flags, object and disassembly remain under the
`if-chain-switch-probe-*` prefix. This result applies to that small native
control; no complete Line EX if-chain rewrite or equivalent LTCG control was
tested. It does not establish a general rule about switch recognition.

## The first threaded traversal explains the late common block

`line-threaded-dfo-control-*` pairs GrInitDFOWalk's actual entry/return
inside the first FgThreadDFOAndFreeDeadCode with the following
FgChangeNextToDFOEx. It exits normally and reproduces all ordinary bytes.
The input has 81 blocks; DFS visits 80 and dead-code removal leaves 80.
An independent walk over the captured successor lists reproduces the
compiler's complete DFS completion chain, and reversing that chain exactly
reproduces the reordered block list. GrInitDFOWalk records completion order;
FgChangeNextToDFOEx prepends those nodes to form reverse postorder.

The common increment is input block 78, label 100085, with many incoming
case paths. It ends up at index 72. The first DFS route to it follows the
high-opcode dispatcher to WAIT (input blocks 0, 1, 2, 3, 5, 8, 18, 24, 25,
26, 75, 77, 78), before the low-opcode table is visited. The switch-default
edge is therefore not the sole reason this block appears late. Reversing
one successor list at a time in the captured graph does not move it ten
positions earlier. This graph replay is a diagnostic of the actual pass,
not a source repair or a statement about the original compiler's graph.

The earlier `default-at-speedup-exit-graph.jsonl` starts with a generic
102-block DFS before the threaded traversal. Its first DFS and first
reorder are different graph instances and must not be paired. The default
label source control itself is valid and byte-neutral. Track condition
contents as well as labels through the loop recognition and final
CodeMotion splice described below.


## Changing the first traversal alone does not survive flow cleanup

`get-point-dfo-read-only-*` repeats the paired first traversal under the
retained get_point source and reproduces all 1,592 bytes. Reversing only the
WAIT/default successor-list order at that walk changes the first common
predecessor from WAIT's input block 77 to default stub 27. It preserves every
CFG destination, incoming edge link and tuple; only outgoing list links
change. FgChangeNextToDFOEx adds a break-fallthrough block, and the common
block moves from position 72 to 74. Nevertheless,
`get-point-dfo-edge-reverse-*` exits normally and reproduces the same entire
ordinary owner. The traversal intervention does not repair the final layout.

The lifetime controls explain why following the old label was insufficient.
During the first loop recognition, FgFlowOpts removes label 100085. The
observed call stack is RemoveLabel, FgFlowOpts+0x5eb, LgBuildLoopGraph+0xd7,
FgDFOReorderLoopRecogEx+0x3e, then InitialOptsAndSetup+0x91b. A marker and the
default stub's label 213780 precede the deleted label, with no intervening
executable tuple. `get-point-dfo-common-retarget-reverse-*` follows that
replacement label while retaining the same first increment tuple as its
anchor. By Prelower entry the common position again equals the read-only
control (657 tuples from the current linear-list start). At CodeMotion
entry it is position 327 with the same fall-through MOV predecessor.

All completed controls exit normally and reproduce the retained complete
owner. The intervened compiler grants no source result. Preserve both the
read-only lifetime replay and the retargeted replay. The earlier lifetime
observer that stops finding 100085 after Initial is a limited observer;
its subsequent pool-allocation watch event does not identify the increment.
A source change must survive flow cleanup, rather than merely alter the
first reverse-postorder list.

The ordinary `get-point-dfo-read-only-graph.jsonl` already has no trailing
WAIT JMP at the first DFS entry: its post-assignment block 213770 falls directly
into common label 100085. Do not assume a later pass deleted an ordinary WAIT
jump that this observer never saw. The historical pre-typed
`shared-advance-dfo-block-order.jsonl` provides the explicit-goto contrast.
Its WAIT post-assignment block 213755 still ends in JMP after the first
FgChangeNextToDFOEx return, immediately before $advance_ex. By the next
FgThreadDFOAndFreeDeadCode entry that JMP is absent. The completed typed
lifetime trace below identifies the actual deletion.

`typed-goto-lifetime.jsonl` follows the same explicit shared advance under the
current typed-BLEND/get_point context. It selects WAIT's JMP tuple `0x3d38f94`
from thirteen jumps to `$advance_ex`, label 100088. The jump survives the first
FgChangeNextToDFOEx, immediately before the advance with only a scope marker
between them. Its actual `Tuple::Free` event has this caller chain:

```text
FgFlowOpts+0x49e
LgBuildLoopGraph+0xd7
FgDFOReorderLoopRecogEx+0x3e
InitialOptsAndSetup+0x91b
```

The pinned FgFlowOpts starts at RVA 0x71cd0. Its call to `Tuple::Remove` is
at 0x72169, returning to 0x7216e. The disassembly in
`fg-flow-opts.disasm.txt` shows that this path follows a scan where all outgoing
edges target the immediately next block, then removes an unconditional,
unmarked GOTO. The trace observes the selected jump being freed at that site;
the condition explains why an explicit source goto and its scope marker do
not preserve the edge. This supersedes the earlier recommendation to locate
the deletion. A useful source control must survive this cleanup.

The observer exits normally without Python errors and reproduces every
ordinary 1,592-byte owner byte. Its paired strict report again has seven
passing owners and the two incomplete Line owners. The temporary source was
restored before the handoff build; the trace remains diagnostic evidence.

`get-point-dfo-speedup-first-*` tests the stronger alternative: six outgoing
successor lists along the low-opcode route are reordered so the first walk
reaches the common increment through SPEEDUP. Every CFG destination, incoming
edge and tuple is preserved. The normal-exit replay has no Python callback
errors. The first common position becomes 82, immediately after SPEEDUP's
label 100099, and that label survives to CodeMotion.

This changes the broader layout rather than repairing it. The high-opcode
cases now precede the low-opcode cases; SHOOT's saved stack slots exchange
positions and X ordering regresses. The complete diagnostic owner happens to
be 1,588 bytes, but contains 1,551 code bytes and one alignment byte, with
table destinations 0x5c4, 0x48f, 0x537, 0x567 and 0x5e2. The target requires
1,550 code bytes, two alignment bytes and different destinations. The ordinary
source remains untouched. An earlier observer attempt stopped on an undefined
Python variable after changing the private graph; it is archived separately
as `get-point-dfo-speedup-first-observer-name-error-*` and is not a completed
compiler result. The successful extractor scans through the later dispatcher
before validating the actual selector and contiguous five-entry table.

## An exact timer body does not determine the caller's link-time context

The separate SPEEDUP increment control now retains the get_point repair.
Its complete ordinary owner is 1,596 bytes, with an additional INC after
SPEEDUP and the shared INC still at the tail. SPEEDUP jumps directly to the
index reload, bypassing the common XMM1 zero. This is not the target's one
shared advance. ZunTimer::set_value at 0x406490 independently passes its
complete 68-byte local strict comparison.

`timer-boundary-link.py` compiles only ZunTimer.cpp into a private COFF object
with the ordinary flags except /GL. It then links two private images from
the same ordinary objects: the control uses the original Timer LTCG object;
the other substitutes the private COFF object. The script records both
responses, object hashes, flags and the ordinary build receipt in
`timer-boundary-inputs.json`. The formal object graph and recipe are untouched.

The private control reproduces the ordinary 1,596 bytes exactly. Without
Timer LTCG visibility, Line EX grows to 1,636 bytes: several completion
increments are distributed into individual cases, and the loop reload and
XMM1 zero change order. Both private images still contain the same complete
68-byte setter body as the target, checked in
`timer-boundary-setter-bodies.json`. Thus matching the callee's native body
does not establish identical caller optimization metadata. The broader
Timer boundary does not solve this owner; its memory/register effects would
need finer isolation before assigning one specific cause. Preserve
`timer-boundary-*`; neither private image is a formal source result.

The retained-source Timer control completes the missing second row of that
experiment. `timer-boundary-retained-*` uses the current shared-advance source,
not the separate-SPEEDUP trial. The control reproduces all retained bytes;
its COFF substitution produces exactly the same complete 1,636-byte owner
as the earlier COFF experiment, SHA-256
`e8a44b8cf925ca8a19ede5405888d2ced8977e4afd8f02f87f28c77d3459eeb8`.
Both substitutions preserve the target's complete 68-byte setter.

| Timer compilation boundary | Shared advance source | Separate SPEEDUP increment source |
| --- | ---: | ---: |
| Ordinary LTCG object | 1592 bytes | 1596 bytes |
| Private COFF object | 1636 bytes | Same complete 1636-byte body |

This rules out the opaque Timer boundary for both source forms. It also
shows that the effect of the source-level increment depends on the caller's
link-time knowledge; the two controls cannot be interpreted independently.

### A native caller of the shared setter reproduces the boundary effect

Calling `set_inline(time)` directly from the out-of-line setter, instead of
`set(time)`, preserves both the exact 68-byte setter and every retained Line
EX byte. The source control is restored. The expanded complete-owner audit,
`caller-context-restored-strict.json`, checks the nine previous owners and
the six other source callees called directly by Line EX. Twelve pass. Line EX,
Line on_tick and AnmVm::run remain incomplete; the latter fails the reviewed
switch mapping. The five newly passing callees are AnmLoaded::copy_vm,
BulletManager::shoot_bullets, Player::angle_to_player and the two sound calls.

`anm-run-boundary-*` substitutes only a private non-/GL AnmVmRun.cpp object.
The ordinary control reproduces the full retained owner. The substitution
gives 1,636 bytes, with the same instruction structure and table geometry as
the opaque Timer experiment. This does not isolate AnmVm::run: its translation
unit also calls ZunTimer::set_value, as its COFF undefined-symbol list confirms.

Two controls narrow that interaction. `input-repeat-boundary-*` substitutes
an unrelated native InputRepeat object and retains the 1,592-byte structure.
`timer-native-caller-*` adds a private rooted COFF wrapper to the ordinary
graph. The control returns its integer argument; the other calls set_value
with its real timer pointer and integer argument before returning that value.
The control retains the 1,592-byte structure. The one extra native call edge
reproduces the opaque Timer/AnmVmRun experiment's 1,636-byte structure.

`caller-boundary-geometry-pairs.json` compares all actual code instructions,
alignment size, local branch offsets, five table destinations and selector
bytes for these pairs. Only external call/global addresses are normalized;
this is structural diagnosis without linkage credit. All six private images
retain the target's entire raw 68-byte setter, recorded with the wrapper's
actual native instructions in `caller-boundary-timer-bodies.json`.

The shared native caller edge is sufficient for this effect. An unrelated
COFF module is not, and the original broad Timer substitution cannot be
assigned solely to hiding its body. This follows TH10's graph-completeness
lesson while testing the current pinned compiler independently. The formal
build recipe and source graph remain unchanged.

`callee-context-ordinary-*` and `callee-context-native-caller-*` observe the
actual four setter call tuples from Initial through Emit. Both exit normally
and reproduce their complete private owners. Their tuple counts agree through
Emit entry, before diverging in the late flow passes. The setter's symbol
flags at +0x64 are identical, 0x90102a; the proposed external-reference flag
explanation is not supported. Its call-graph node instead loses the used-register
set at +0x58, while the BottomUpInformation ipNoFPRegs bit also clears.
Function SYMBOL +4 points directly to its name string; the local-variable
name-record indirection is incorrect for these call operands. The earlier
`callee-context-unresolved-function-names-*` observer retains raw symbols but
does not identify callees; use the corrected pair above.

The read-only `callee-no-fp-read-only-*` replay reproduces all retained bytes.
The paired `callee-no-fp-clear-*` and `callee-no-fp-set-*` controls change only
bit 0x2000 at call-graph node +0x88, from Line Initial entry through Emit return,
then restore it. Both exit normally, record restoration and leave their
respective complete 1,592/1,636-byte owners unchanged. The correlated ipNoFPRegs
change therefore does not explain this caller difference.

`callee-register-mask-clear-*` isolates the other record. It changes only the
setter's nonnull used-register-set pointer at node +0x58 to null while compiling
Line EX, then restores it. This normally exiting intervention produces the
1,636-byte structure. The captured sparse set contains physical register IDs
1, 5, 6, 93 and 225. The pinned RegName table identifies them as eax, esp, ebp,
zmm0 and cc; zmm0 is the backend's vector-register name here, while the actual
setter uses xmm0. The table capture and linked sparse-set nodes are preserved.

The static LoAddCallScratchRegs at RVA 0x807c0 reads this exact +0x58 record.
When available and readable, it filters the call's scratch-register operands
through the known set; a null set takes the conservative path. This explains
why identical setter bytes can yield different caller register constraints.
The metadata interventions are diagnostic compiler changes, not source results.

`callee-vector1-mask-add-*` narrows this further without removing the known
set. It adds only register ID 94 to the sparse set while compiling Line EX,
then restores that bit at Emit return. RegName calls this register zmm1; it
overlaps xmm1 in the SSE2 owner. This conservative additional clobber produces
a byte-for-byte identical complete 1,636-byte mask-clearing diagnostic, SHA-256
`5780017e2d12b1faf41ec6809a398f9e7477f2ed774a8ac04bac9a866f27a9bd`.
`callee-register-constraint-results.json` records both full-body equality and
the normal exits/restorations for these and the NoFP controls.

Thus the broad boundary experiment's observed caller structure can be
reproduced by one extra vector-register constraint. The working explanation
should follow xmm1's zero value and completion paths, rather than an unmeasured
Timer memory-alias effect. Opaque Timer or native caller variants do not repair
the target; they destroy useful register-preservation information and distribute
additional increments. Preserve this distinction when evaluating other callees.

## The extra SPEEDUP increment is compared but not tail-merged

`speedup-tail-merge-control-*` observes FgDoCommonTailMerge under the
separate-SPEEDUP/get_point source. It exits normally and reproduces every
ordinary byte of the 1,596-byte owner. The hook records actual instruction
comparisons and returns, rather than inferring an optimizer decision from
the final duplicate instructions.

In the SPEEDUP-related pairs, FgMdInstrsMatch accepts the two machine INCs
and rejects their different predecessors. The subsequent cost check records
one matched instruction, cost 11 and threshold 20; FgDoCommonTailMerge returns
false. There are fourteen such cost checks across the two observed late-flow
calls, including the other matching increment tails. The complete linked
control and JSONL retain the pair neighborhoods and return results.
This explains why a source-local SPEEDUP increment cannot simply be assumed
to merge back into the retained common advance. The shared loop/return
placement still requires an ordinary-source repair.

### Conditional termination excludes late block copying before its budget check

`code-motion-budget-read-only-*` and the fuller `code-motion-scan-read-only-*`
observe FgCodeMotion's distinct small-block copying path. Both normally exiting
replays reproduce every retained byte. For each of the nine jumps to common
label 100085, the scan reaches machine conditional branch opcode 0xf with a
nonnull condition operand at +0x38. The check at RVA 0xe297c skips the candidate
before the byte-budget loop. Increasing an assumed copying budget would not
address this observed rejection.

The measured budget is 20 encoded bytes. The ordinary replay accepts one
11-byte INC/JMP pair associated with BLEND. Its other measured candidate starts
with BOUNCE's DEC/MOV/MOV/store sequence and exceeds the budget after 22 bytes.
These are not the common INC/loop-test block. The observer captures the actual
decode output bytes, avoiding guesses from internal opcode numbers.

`code-motion-scan-vector1-*` repeats the prior single-vector-register
intervention with the same observer. Each common-label scan instead ends at
unconditional JMP opcode 0x10 with no condition operand. All nine enter the
budget path: the compiler encodes a six-byte member INC plus a five-byte JMP,
then copies that pair. Together with the existing BLEND copy, ten pairs are
accepted. The complete normal-exit output reproduces every byte of the earlier
1,636-byte vector-clobber diagnostic, and the metadata bit is restored.

This identifies where the additional increments are introduced. Keep this
CodeMotion byte budget separate from FgDoCommonTailMerge's cost/threshold
measurement: they are different decisions. The ordinary common block is
excluded by its conditional terminator, while its attempted movement is still
excluded by WAIT's fall-through predecessor.

### Early SSA merging sees the scalar control but rejects it

`early-tail-speedup-control-*` follows GoptSsaBasedTailMerge at RVA 0x187d2c
under the already measured separate-SPEEDUP source. The normal-exit replay
reproduces its full 1,596-byte owner. The pass observes three two-input float
PHIs; each reaches the single-use checks and receives a false safety result.
No counter PHI or accepted merge is observed.

The `scalar-advance-phi` source control computes a next-index local in SPEEDUP
and at the other normal completions, then publishes it at one shared label.
Its complete ordinary owner is byte-identical to the retained source and the
same seven context/closed owners pass. `scalar-advance-phi-control-*` confirms
that this source reaches the intended additional two-input integer PHI,
named _next_index. Both inputs pass the single-use gates. The first actual
GoptSsaBasedTailMerge_Safety call returns false, so no merge is selected.
`scalar-safety-path-control-*` observes the rejection branch: the expression's
side-effect query returns zero, then the walk encounters unconditional jump
opcode 0x74d before the block-end marker. The helper permits compare, conditional
branch and marker opcodes there, but rejects this jump. The replay exits
normally and reproduces every retained byte.

The follow-up `pre-dispatch-next-index` prepares SPEEDUP's value before the
switch, while other normal completions still read the live member after their
work. Its normal-exit observer again records zero for expression side effects,
but an intervening ADD opcode 0x723 rejects the safety walk. No expression
comparison or accepted merge is reached. The ordinary owner grows to 1,660
bytes, and the other seven focused owners pass. Merely moving a source
declaration before dispatch does not establish the required compiler tuple
adjacency; use the actual walk rather than lexical order.

Returning a next-index value from the forced-inline command step is a separate
failed control. It grows the full owner to 1,716 bytes, distributes counter
loads/register increments, publishes the result through a shared store and
regresses X. Its other seven focused owners still pass. Both source controls
are restored; preserve their snapshots and complete strict reports.

## The reader constructs the comparison tree before Initial optimization

`switch-lowering-control-*` begins at ReadFunction and follows SwGenSwitch,
SwTidyCases, recursive SwChooseMethod calls and the later FgLowerSwitches.
The read-only replay exits normally and reproduces the full retained owner.
SwGenSwitch is called by RdrReadProc+0xdb4 through GetInitialTuples and
ReadFunction, before InitialOptsAndSetup. Its list contains the default
advance and sixteen command cases. Thus the early comparison tree is
already present when Initial optimization begins; a hook starting at
FgLowerSwitches would miss its construction.

One residual SWITCH tuple remains through Initial, Prelower and Lower.
FgLowerSwitches processes it inside Emit, with the common advance already
at linear position 327. FgSwitchTailDup leaves the complete tuple-pointer,
opcode and label sequence unchanged. Both late switch hooks retain the
same common position. This stage does not explain the earlier late placement.

The WAIT bounds in the reader case record are sign-extended to
`ffffffff80000000`, despite the unsigned switch expression. That observation
alone does not establish a signed selector or a layout bug. The paired
`unsigned-wait-case-lowering-control-*` replay explicitly casts the case
constant to u32: it retains the same four boundary words, the same switch
stage observations and every ordinary owner byte. Both source spellings
therefore normalize to this reader representation. The trial is restored;
do not repeat case-literal casts based only on those high words.

## The pinned linker distinguishes profile modes in the debug record

The target's native dumpbin header view identifies debug type 13's signature
as 0x4c544347, LTCG. `link-pogo-signature-producer.json` records the pinned
linker's actual signature writer and mode-label decoder, with its binary hash.
At writer RVA 0x39a03, the PGU and PGO mode-byte checks and the PGI context-bit
check precede the ordinary LTCG context-bit check. Their cold branches write
distinct signatures 0x50475500, 0x50474f00 and 0x50474900; the ordinary path
writes 0x4c544347. The decoder labels each of these separately.

For this producer, the target's LTCG marker is not evidence of profile-guided
code generation. There is no basis here for introducing PGO inputs to explain
the loop layout. The earlier observation that both images contain debug type
13 was insufficient without inspecting its signature and writer.

A HostX64 control remains untested: the installed HostX64 directories contain
vcmeta.dll but no compiler/linker backend, and the game prefix is win32. Mere
directory presence does not establish an available alternative compiler host.

## A selector name changes candidacy but does not enable state-machine optimization

`state-machine-switch-control-*` completes normally and reproduces the
retained complete owner. LgoPrepareStateMachineOpt calls
LgoHasPotentialStateMachine and LgoTupIsCandidateSwitch. The latter returns
zero: the residual switch's source is a kind-1 temporary whose symbol has
no name record. Its parent/self record's +4 entry is null, matching the
observed rejection at the pinned predicate. The static predicate and its
actual call sites are retained in `lgo-*-*.disasm.txt` and
`lgo-switch-call-sites.json`.

The selector-only and guard/selector source controls do not retain a name
through this stage. Their paired read-only replays reproduce their complete
ordinary 1,592- and 1,600-byte owners, and all three candidacy/potential/prepare
results remain zero. The guard/selector form preserves the case flag reads;
it is distinct from the older control that replaces every type read.

`state-machine-name-read-only-*` first validates the new observer against
every retained byte. The paired `state-machine-name-probe-*` then changes
only the temporary symbol's null name-record pointer, borrowing the valid
record for `_this`. The switch tuple, source operand and other symbol words
are checked unchanged. It performs exactly one compiler metadata write.
Candidacy now returns one, potential detection returns one, and the
post-switch search finds the existing common advance, label 100085.
LgoStateMachineOptApplicable nevertheless returns zero and preparation also
returns zero. The probe exits normally and still reproduces all 1,592
ordinary bytes. Naming alone therefore does not account for the layout.
This is modified-compiler diagnostic evidence, not a source result.

## Loop recognition copies the condition; CodeMotion later moves that copy

The completed `line-loop-rotation-*` replay preserves all ordinary bytes.
Its first FgDFOReorderLoopRecogEx already copies the original index-bound
condition to a latch labeled 213768. The old 100081 label remains at the
body entry and now compares the instruction type against zero. The operand
trees, including constants 18 versus 0, distinguish these roles; a persistent
label alone does not prove persistent semantics. The six observed FgMoveBlock
calls come from LgRemoveBreakBlocks1 and do not hoist the common increment.
FgMoveBlock's second register argument names the new next block, not an
insertion predecessor. The common increment stays late through Lower,
early tail duplication and NColor.

PostCodegenFlow frees the basic-block graph. The old block observer then
records one flattened tuple chain capped at 250 tuples, which is not evidence
that the function has become one basic block. `line-loop-final-flow-*` instead
walks the complete linear tuple list, with actual pass returns and no cap hit.
This normal-exit replay also reproduces all 1,592 ordinary bytes. At final
FgCodeMotion entry, the common label is tuple 327 and the copied condition
label is tuple 349. At return, the common label remains at 327 while the
condition moves to 331, directly behind the increment. This pass joins the
late increment to its condition; it does not move the increment to SPEEDUP.

`get-point-pointer-context-strict.json` checks the same translation unit's
LaserLineInf::get_point at 0x431050: the full 84-byte owner passes locally.
It calls the same polar helper and reads output X before position X, while
reading position Y before output Y. Its pointer-output expression provides
a useful existing source context for comparing operand forms with SHOOT;
this observation does not by itself identify the required SHOOT rewrite.


## WAIT's fall-through rejects hoisting the common increment

`line-can-move-control-*` observes actual FgCanMoveCode entry/return and its
FgSafeLocation result inside this owner's final FgCodeMotion. The replay
exits normally and reproduces the complete ordinary 1,592 bytes. There are
nine attempts targeting common label 100085, starting with the jump following
SPEEDUP. Every attempt returns null because the previous instruction at the
move destination is not a safe location. The observed previous instruction
is the WAIT timer's integer store at this+0x1ec, still falling through into
the common increment. The final native schedule puts the FP timer store
after that integer store, so identify the pre-scheduling predecessor from
the actual compiler snapshot.

The pinned static helper tests the predecessor with FgSafeLocation before
scanning the destination range. That helper rejects ordinary fall-through
instructions. A source repair must preserve WAIT's store and continuation
while changing the resulting
completion-path graph; forcing the safety result would not preserve that
fall-through. The ordinary for-loop-step control changes saved-index use
and completion-path increments without repairing either residual.


## Preserving WAIT's successor enables the target loop layout

`line-hoist-read-only-*` tests a debugger-mediated call to FgSafeLocation at
CodeMotion entry. It saves and restores general, XMM, x87 and control
registers, returns the expected false result, exits normally and reproduces
all ordinary bytes. This validates the call transport before allocating or
linking a compiler tuple.

`line-hoist-insert-jump-*` then calls the pinned FgMakeGoto at RVA 0x6dde4
with the common LABELDEF as both the target and InsertBefore location. The
returned machine-JMP tuple is inserted between WAIT's original store and
the common label. The trace checks both links, the target symbol and the
unchanged store contents. This preserves WAIT's original successor when
CodeMotion moves the common block. It does not force a safety predicate.
The first common-block move now succeeds with a safe unconditional-JMP
predecessor; later attempts see the new SPEEDUP fall-through and reject.

The intervention exits normally. Its complete diagnostic extent is 1,588
bytes: 1,550 code, two alignment bytes, five jump entries and 16 selector
bytes. The jump offsets are 0x90, 0xdb, 0x183, 0x1b3 and 0xae, and the selector
map agrees with the target. The code alignment, preserving local branch
destinations, register operands, stack offsets and constants, leaves only
the X MOVSS/ADDSS input pair. External call/global addresses are normalized
without linkage credit. The complete raw SHA-256 is
`927f2e58fac63e05b1ce42f3ca645492b899afe7d2ea14da1d1fc762b0a66fa2`.
The control records `compiler_modified: true` and `source_acceptance: false`.

The diagnostic extent comes from the actual selector operand plus its
reviewed 16-byte map, checking the contiguous five-entry jump table and
all local destinations. It does not reuse the ordinary 1,592-byte bound.
The same extractor reproduces the unmodified control's full size and hash.
This accounts for the loop-layout residual through an explicit causal
intervention. A source repair still needs to produce the layout under the
unmodified compiler.


## The two interventions account for the complete linked owner

`line-hoist-insert-jump-and-x-*` composes the six previously controlled X-key
changes, gated from actual PreLower entry through Lower entry, with the
WAIT-preserving JMP insertion at CodeMotion entry. It exits normally and
produces 1,588 bytes with the target code geometry and both complete tables.
Its raw hash is `e4da36654d322c1e6ef7d4a94b622452a49440244bec69b1c20e2b36eb6a3366`.

The private bound-field replay enumerates the image's actual PE relocations
and external control fields, then resolves all 27 fields from the ordinary
report's independent bindings and the diagnostic map. Interior addends retain
the normal PDB's bounded data ownership, and the reviewed private polar
helper's entire 32-byte body is rechecked. It uses the existing linked-value
packing routine and compares every code, alignment and table byte. There are
no unresolved fields or differing bytes after this diagnostic replay. Both
the replayed bytes and target owner hash to
`67fce36bcdf4d296737bd87473ae40b27f6aa78795138c63737aead97995aa43`.

This result belongs to modified compiler output with a selector-derived
diagnostic extent. It grants no source exactness or Factory acceptance.
The ordinary source owner is still 1,592 bytes. The interventions are
sufficient to reproduce the linked target bytes, but do not uniquely identify
the original C++. An earlier `*-early-gate*` variant applies three additional
X-key changes during Initial and is preserved separately; the final
composition above uses only the six prelower changes.

The polar helper is a source-local static and receives no /INCLUDE root
from the annotation keepalive pass. The build script explicitly skips such
statics, and the actual link response confirms this. An artificial private
keepalive therefore does not explain the extra return move in that control.

## 2026-12-12 — read-only command argument and loop controls

`cd81409` closes the related `LaserInfiniteInf::run_ex` owner. A reference to
`ex.a` shared by INVULN and BLEND gives the command base EAX and the opcode
EDX. This restores three longer compare encodings and the near exit branch.
All 195 linked bytes match; see
`.analysis/ecl-boss-focus/dec12-sol-infinite-follow/command-final-audit.json`.

The same argument-reference control is neutral for the line interpreter.
Binding the WAIT timer or moving the source latch into SPEEDUP does not move
the native latch: the return remains at owner offset `0x5d1`, not `0xda`.
Factoring WAIT into a separate guard removes the compact dispatch entirely.
The rejected sources and current normalized disassemblies are in
`.analysis/ecl-boss-focus/dec12-sol-line-ex/`. Keep the existing 1,592-byte
source as the baseline and look for a change to the actual continuation
graph, not another lexical placement of the latch.
