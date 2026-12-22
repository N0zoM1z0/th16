# Title menu address context

## Player-data key reduction controls (2026-12-02)

The player-data owner (`0x452330`) initially matched 2,302/2,304 bytes. Its
two differing fields exchange the first and second sixteen-byte blocks of
`g_cheat_keys_pressed` between MOVUPS and POR. A signed-byte input view
with the same indexed loop leaves both differences unchanged. Pairing the
first sixteen inputs with the next sixteen, then reducing the remaining
bytes, gives a 2,368-byte owner and is rejected.

Both controls are restored. `.analysis/cheat-byte-baseline.json` and
`cheat-byte-restored.json` preserve the same results and extents for all
26 MainMenuStates/caller owners. The subsequent sound-loader final report
includes this complete owner as a guard.

In `.analysis/title-reduction-focus/`, reversing the source OR expression
or advancing the cursor in the subscript leaves the two differing bytes.
An explicit packed prefix puts the loads in the target order but changes
the register schedule and grows to 2,384 bytes. Keeping its remainder
scalar still gives 2,352 bytes. A wide accumulator with a final sign-bit
mask instead gives 2,288 bytes. These controls are restored; the player-data
owner was still 2,302/2,304 in the 149-owner report at
`.analysis/gui-run-focus/position-helper-restored.json`. It later passed with
[contiguous scancode runs](#use-a-run-for-contiguous-scancodes).

### Vector reduction formation

The read-only `player-data-vector` link reproduces the ordinary build's entire
`.text`, base relocations and `.rdata` outside verified debug identity fields.
Its control also checks all 26 complete MainMenuStates/caller owners. All twelve
phase walks terminate, with 599–1,207 tuples per snapshot; none reaches the
2,400-tuple limit. The evidence is in `.analysis/player-data-vector/`, including
`control.json`, `reduction-summary.json` and the phase snapshots.

At Vectorize return (C2 RVA `0x1cc605`), the first partial accumulator reads
`g_cheat_keys_pressed + i`; the second reads `+ i + 16`. The final packed OR
combines the first accumulator before the second (snapshot row 972). At
AddrModes entry (`0x173f40`), that combine already reads the second partial
before the first (row 609). The same order survives Lower and supplies the
final `MOVUPS +16` / `POR +0` sequence. The target instead loads `+0` before
the memory-source OR at `+16`.

The follow-up `.analysis/player-data-canonical/` observation locates the swap
inside the first `OptFuncExpr` call (`0xd7600`) after Vectorize. The same packed
OR tuple and two argument objects survive the call; its source-list head changes
from the first argument to the second. Their returned `+0x18` keys are
`0x2e116` and `0x2eb56`. `GoptCanonicalize` and all four observed SDSU rebuilds
already receive the exchanged order. Seventeen complete walks and the raw
bytes/extents of all 26 selected owners pass `owner-control.json`.

This follow-up's broader image check fails: its longer CodeView path shifts
later debug records and RTC table markers by four bytes, changing four text
bytes in RTC boundary pointers. Its calibration covers the 26 selected owners,
not whole-image equality. The first observation above retains its full-text
equality control.

The subsequent `.analysis/player-data-hashes/` trace confirms the actual
intrinsic sort. At `0xd7b4d`, `MscMergeSort` receives the surviving packed OR's
two arguments; at `0xd7b52` it returns the second argument as the source-list
head. Its comparator at `0xd7ee7` orders `+0x18` keys descending. Both keys
are copied from argument definitions after `OptLeftWeightTree` returns, through
the write at `0xd7957`; neither uses the direct-key write at `0xd7841`.

The first partial accumulator has temporary ordinal `0x384`, and the second
has `0x3ad`. The temporary branch in `OptLeftWeightTree` (`0xd6af1`) shifts
the ordinal left six bits. The captured temporary-read keys are `0x1e100`
and `0x1eb40`; their argument-definition keys become `0x2e116` and `0x2eb56`.
For these two definitions, the low hash is `(ordinal << 6) & 0xffff`, with
`0x16` added by the argument node. This explains the exchange through an
intrinsic-specific sort rather than the separate `FactCanonSort` path.
Follow partial-accumulator creation and its real source inputs before native
allocation; declaration counts alone are not a reconstruction rule.

The hash trace exits normally and reproduces the ordinary build's complete
`.text`, relocations and `.rdata` outside debug identity fields, as well as all
26 complete selected owners. Both full tuple walks terminate. `control.json`,
`events.jsonl` and `key-summary.json` retain the calibration, sort events and
key derivation. The earlier packet's `intrinsic-sort-window.txt` and
`reversal-summary.json` preserve the static window and tuple identities.

Two source controls extract the existing 26 letter-remapping assignments into
an inline helper. One passes the pressed byte by value; the other passes both
keyboard arrays and the two key codes so the helper owns the read. Both retain
the complete 2,304-byte owner and the same two differences, preserving all
twenty preceding passes in the 26-owner comparison. Both are restored. Their
sources and reports use `.analysis/player-data-remap-helper` and
`player-data-remap-inputs` prefixes. These interfaces do not recover the target
order. The restored comparison is `.analysis/player-data-hash-restored.json`.

Extracting the complete keyboard read, remapping and edge computation into
`read_cheat_keyboard()` also retains the 2,304-byte owner and both differences
(`.analysis/player-keyboard-helper.json`). The calibrated observation in
`.analysis/player-data-keybrd/` reproduces the complete ordinary text, relocation
records and selected owners. Its two walks terminate. The partial ordinals
increase only from `0x384`/`0x3ad` to `0x385`/`0x3ae`; the keys become
`0x2e156`/`0x2eb96` and the same descending sort exchanges the inputs.
The helper changes the compiler inputs without recovering the target order.
Trace partial-accumulator construction before repeating keyboard wrappers.

A separate inline return-value helper around the thirteen title-ANM creation
calls grows the owner to 2,320 bytes. Its 28-owner comparison additionally
checks `AnmLoaded::create_effect` and `get_keyboard_state`, preserving all
twenty-two preceding passes (`.analysis/player-data-effect-helper.json`).
Both source controls are restored. Sources and incremental logs use the same
report prefixes; `.analysis/title-text-restored.json` checks their restoration
together with the later text-cursor controls.

Five further natural source controls were restored:

| Control | Complete owner | Result |
| --- | ---: | --- |
| Unsigned reduction index | 2,304 bytes | Same two vector differences plus `JB` instead of the scalar tail's `JL`; 2,301 matching bytes |
| Seed from key zero and start the loop at one | 2,320 bytes | Complete extent differs from the 2,304-byte target |
| Share one index between the keyboard-edge and reduction loops | 2,304 bytes | Same 2,302 matching bytes |
| Declare the pressed-key storage and remapping cursor as signed bytes | 2,304 bytes | Same 2,302 matching bytes |
| Name the actual pressed byte as a local signed input | 2,304 bytes | Same 2,302 matching bytes |

Each control compares the same 26 complete owners and preserves the twenty
preceding local passes. Sources, incremental build logs and strict reports use
`.analysis/player-data-{unsigned,seeded,shared-index,signed-storage,named-byte}` prefixes.
The restored-source comparison is `.analysis/player-data-final.json`: twenty
local passes, five incomplete owners and the unchanged player-data mismatch.

### Partial accumulators are newly allocated

Moving the reduction to a colder source tail leaves its two partial ordinals
at `0x384` and `0x3ad`, with identical raw text. An inline reduction helper
also retains the mismatch. The calibrated allocation trace for that helper
(`.analysis/title-roi-allocmap/`) observes `SymMakeTmpVar` allocate both
partials from fresh slots during `Vectorize`; neither record comes from the
free list. Two unrelated temporaries are reused early in the pass. The
ordinals are not assigned by the source position of the reduction block.
The restored-source trace (`.analysis/title-roi-parentxx/`) places the first
allocation in `VECT_GenerateScalarReductionCode` at return RVA `0x229c48`
and the second in `VNF_UnrollLoop` at `0x1a5dd4`.

A common increase of `0x53`–`0x7b` would wrap the second key without wrapping
the first, assuming the present `0x29` spacing. This is a diagnostic window,
not a source prescription. Follow the real inputs that feed scalar-reduction
generation and unrolling rather than changing more wrapper or block spellings.
An animation output-reference helper, typed keyboard snapshots, and a separate
reduction helper all retain the same two-byte mismatch. Testing the byte sign
bit before reducing, using a cursor range, and forcing a separate scalar tail
all change the native body. These trials are restored; the reports and
26-owner scope are in `.analysis/title-roi/`.

### Operand order and the XMM1 reservation

The recursive letter-map control in `.analysis/title-roi-provider/` raises
both partial ordinals by `0x40` without changing raw text. Outlining the
same keyboard update with direct letter writes (`title-roi-directmk/`)
leaves both ordinals unchanged, so the update helper alone does not explain
the increase. Splitting polling from processing gives `0x3a5`/`0x3ce`; a
recursive list of title animation calls leaves `0x3c4`/`0x3ed` unchanged.

The three-field adjacent-letter descriptor control
(`.analysis/title-roi/cheat-provider-full-pair-ref.json`) reaches
`0x3f1`/`0x41a` and recovers the target load order and complete extent. Its
11 differences are all encodings of XMM2 in place of XMM1. It is not a
better complete match and was restored.

The paired read-only allocator links (`.analysis/title-roi-ncolbase/` and
`.analysis/title-roi-ncolpass/`) each reproduce their own ordinary image
and 26 selected owners. At allocator input the baseline's combined vector
already uses the zero-initialization lifetime and receives XMM1 for
562–595. In the descriptor control the zero seed and combined value reach
the allocator separately. The seed (`0x7fa`, priority 745) gets XMM1 for
562–568, while the combined value (`0x833`, priority 720) needs 564–595.
XMM0 also overlaps. The allocator assigns XMM2 before later cleanup removes
the zero-seed instructions. Trace why the second half becomes an independent
direct load before allocation rather than testing more final register choices.
The restored audit is `.analysis/title-roi/restored-after-color.json`.

### The in-loop POR must keep its accumulator first

The calibrated `title-roi-keybasev` and `title-roi-keytrace` packets capture
both in-loop PORs as well as their final combine. At AddrModes entry the
baseline already has accumulator-first operands in both in-loop operations.
The descriptor control has the desired final combine but its second in-loop
POR is memory-first. The XMM2 allocation follows that different input shape;
changing only the final sort is not sufficient.

`GoptCopyPropagation` creates the 16-byte aliases at offsets 0 and 16 of
`g_cheat_keys_pressed` during loop optimization, through `SymMakeEquiv`.
The `title-roi-rootpath` control records the call chain and reproduces all
26 owners. The second alias is `0x41f` in the baseline and `0x85f` in the
control. Their argument keys are `0x283f6` and `0x20bf7`, respectively. In
the control the second accumulator's `0x20696` key loses to `0x20bf7`, even
though it sorts behind the first accumulator (`0x2fc56`) in the final combine.
With those accumulator keys unchanged, an alias ordinal in `0x800`–`0x833`
would retain accumulator-first in the second in-loop POR. This describes the
copy-propagation input to recover, not a reason to add symbols to tune keys.

Changing the pressed-buffer type, moving the scratch buffers to Input, or
passing the pressed buffer into the inlined update does not recover XMM1.
The counted scan, explicit SIMD edge update and array-value clear change the
owner extent. All trials are restored; `.analysis/title-roi/alias-restored.json`
checks both edited units and the title caller, with raw text and relocations
back to baseline.

### The remap determines which pool supplies the aliases

The calibrated `title-roi-poolfold`, `title-roi-litepool`, `title-roi-scancode`
and `title-roi-viewsymx` traces follow the partials and the two packed aliases
in the same compilations. `SymAlloc` supplies the packed aliases from the
last two slots of a 32-record pool; the pool is already present at their
creation. In the full descriptor control, `GoptConstantFold` reserves
`0x840` when folding the store to scancode `0x1f` (`S`). The aliases later
receive `0x85e` and `0x85f`, even though the next pool starts at `0x920`.
The lighter map reserves its `0x440` pool through SSA address simplification,
not through that constant-fold store.

| Map control | Partial ordinals | Second packed alias | Native result |
| --- | --- | --- | --- |
| Light recursive map and text-row helper | `0x3c4` / `0x3ed` | `0x45f` | Original operand order, XMM1 |
| Virtual-key pair, static scan codes | `0x3c4` / `0x3ed` | `0x83f` | Original operand order, XMM1 |
| Source view in the pair, static scan codes | `0x3e4` / `0x40d` | `0x87f` | Correct final operand order, XMM2 |
| Full descriptor | `0x3f1` / `0x41a` | `0x85f` | Correct final operand order, XMM2 |

For `0x83f`, a second partial of at least `0x420` would sort ahead of the
alias while the first can still remain below the wrap. Changing the remap
can move both values, as the source-view trial shows. Follow the actual
address materialization and independent temporary producers before changing
the descriptor again.

A separate hybrid folds the two 16-byte loads explicitly and leaves the
horizontal reduction to the vectorizer. This reproduces the direction and
XMM registers of the target's packed reduction through its last POR, but
unrolls the 25-byte tail by five and changes the enclosing frame. Using a
vector object instead of a byte array removes the extra GS cookie without
recovering the frame or tail (`key-vector-object-auto-horz.json`). These
controls are restored. The 26-owner report `.analysis/title-roi/pool-restored.json`
reproduces the original two-byte mismatch, raw text, and relocations.

### A paired prefix leaves one load opcode

OR the first two 16-byte blocks lane by lane, then finish the scan with a
`do`/`while` through (but not including) `DIK_SPACE`. The unsigned-byte
version needs neither explicit SIMD nor a vectorization pragma. In
`.analysis/title-roi/key-paired-unsigned-tail.json`, the complete owner
matches 2,303 of 2,304 bytes with 159 linked fields checked. The block
addresses, XMM1, horizontal reduction and scalar tail all match. Only offset
1751 differs: candidate `0x28` (`MOVAPS`) versus target `0x10` (`MOVUPS`).

The four phase walks in `title-roi-alignlow` (paired prefix with the descriptor
map) and `title-roi-alignref` (original scan) agree with their respective
ordinary links across the 26 owners, raw text, relocations and non-debug
read-only data. The paired control reaches Lower with one POR whose inputs
are both 16-byte aliases. Lower emits an aligned move (`0x181`) from offset
zero and a memory-source POR (`0xf3`) from offset 16. The original loop
keeps both aliases as memory-source PORs through NColor. In the calibrated
`title-roi-latepeep` link, a watch on the surviving POR records
`LgoTrackZero` calling `LgoRemoveUnity` to rewrite opcode `0xf3` to `0x126`
(MOVUPS). Recover the target's zero-seeded POR feeding that rewrite rather
than changing alignment on the global. The typed scan-record control retains
MOVAPS, while separate scalar accumulators produce two horizontal folds.

The paired source and reports are retained under `.analysis/title-roi/`, not
in the tracked source. `packed-load-restored.json` covers the 32 affected
owners including Input; the image reproduces the original text and PE
relocations. The original scan still has the two exchanged addends.

### Use a run for contiguous scancodes

The virtual-key pairs K/L and O/P also occupy contiguous DirectInput
scancodes. Passing those two pairs as runs (one starting key and one starting
scancode) keeps their original stores without carrying two destination
indices. Leave the general pair for noncontiguous destinations and retain
the original single scalar OR loop.

In the calibrated `title-roi-matchkey` link, the two partials get ordinals
`0x36d` and `0x30d` in processing order. Their keys `0x2db56` and `0x2c356`
preserve the final combine order and both beat their in-loop memory inputs
(`0x217d7`, `0x217f7`). Lower therefore keeps the accumulator first in each
POR. The resulting MOVUPS starts at offset zero and the POR reads offset 16,
with the target's XMM1 allocation.

`.analysis/title-roi/consecutive-map-final.json` passes all 2,304 bytes and
159 linked fields of `TitleInf::do_player_data`. The four switch entries
agree at the same owner-relative offsets. Only the two load addend bytes in
the candidate's raw `.text` change; the PE relocations and the other 25
scoped verdicts are unchanged.

## Difficulty selection closure

`TitleInf::do_difficulty_select` now passes the local strict comparison for
its complete 1,180-byte owner, 81 linked fields and reviewed switch table. The retained source
shares the cancellation paths' menu-pop exit. The final comparison covers
89 title/menu-helper/PauseMenu owners: 75 local passes, eleven incomplete and
three mismatches (`.analysis/title-compiler/difficulty-shared-exit-final-strict.json`).
All preceding passes survive. The broader roadmap remains in
[ROADMAP](../ROADMAP.md).

## The shorter load before the shared exit

The preceding candidate at 0x44fe20 already had the target's 1,180-byte PDB
extent. Its ordinary comparison stopped at switch ownership because the
candidate code was not completely decoded. Disassembly narrowed the cause
to a shorter operand before the final `MenuHelper::pop` call:

| Instruction at owner +0x429 | Target | Previous candidate |
| --- | --- | --- |
| Reload the current menu choice | `mov eax, [esi+0x24]` | `mov eax, [ecx]` |
| Size | Three bytes | Two bytes |

ESI holds the title object. ECX already holds the address of its MenuHelper
at +0x24. Both versions reload the selection after storing
`g_Globals.difficulty`, then write `g_last_difficulty` and call the same pop
provider. A diagnostic instruction diff with addresses abstracted finds no
other instruction change; branch and table destinations still require the
complete strict comparison.

The target code ends at +0x487 and has a one-byte NOP before its table at
+0x488. The previous candidate ended at +0x486 and used `66 90` there. The
reviewed 1,159-byte range therefore ended inside that two-byte NOP.
This explained the decoder failure without an unknown target boundary.
The independent switch record stays unchanged. The retained shared exit
restores the three-byte load and one-byte NOP. The complete owner now passes
with the existing reviewed decoding range.

## Source and provider controls

A const title receiver used for this final selection read does not change
the result. All 63 verdicts remain unchanged (`difficulty-read-owner`), and
the source is restored.

The private `pop-single-` control separates only `MenuHelper::pop` into a
second object, retaining the rest of MenuHelper.cpp under /GL. The pop
provider's 66 bytes equal the target in both the GL and native-COFF variants.
Neither variant changes the caller's shorter `[ecx]` read. The native link
is diagnostic rather than ordinary-source acceptance evidence. Its inputs,
source copies, maps and disassembly remain under `.analysis/title-compiler/`.

## Retained cancellation flow

The normal-game cancellation branch now jumps to `restore_previous_menu`.
The other cancellation paths retain their state and submenu cleanup, then
fall through to the same `menu.pop()` statement. Both continue to the
function's existing return value of one. The old branch had its own pop and
early return.

This source change preserves the runtime paths while changing the CFG that
C2 sees before it duplicates the shared exit. It restores the target's load
base under the existing compiler and provider recipe. The
initial 63-owner trial improves from 51 to 52 local passes
(`difficulty-shared-pop-strict.json`); the final 89-owner check additionally
covers the PauseMenu consumers of MenuHelper::pop.

The baseline read-only phase trace reproduces all 63 ordinary owners
(`difficulty-phases-control.json`). All eight walks finish. Before AddrModes,
the two menu reads and the pop argument share one address temporary; after
AddrModes that temporary remains a LEA rather than folding the title base
and +0x24 into each read. Both binaries reload the selection value. The
shared address lifetime led to testing the common cancellation exit.

## The shared exit changes lowering and tail duplication

The retained-source trace also exits normally and reproduces all 89 ordinary
owners (`difficulty-shared-exit-phases-control.json`). Its eight phase walks
complete. Both versions still use a menu-address temporary after Lower;
the shared source exit has not simply blocked initial address CSE.

At Lower return the shared source has one pop call at IR location 0x96.
PreEncode entry has two calls at that same source location: the exit has
been duplicated. The reload now uses `_this+0x24`, with a separate LEA for
the pop argument. The baseline still reads through the common menu temporary
at that phase. PreEncode then schedules the LEA ahead of the global store
but leaves the reload on the title base, yielding the target instruction.

The decisive split therefore occurs between Lower return and PreEncode
entry, alongside exit duplication. The
trace does not identify the individual intervening pass that rebases the
read. For other owners, inspect shared tails and resulting live ranges in
the complete carrier.

## Title-screen storage families

The initial `TitleInf::do_title_screen` comparison at `0x44b5f0` matched
3,899 of 3,964 bytes. Both binaries align ESP to eight bytes,
reserve 0x10 bytes and save ESI/EDI. A diagnostic diff using the ordinary
report's linked fields finds 53 stack-displacement changes and one reordered
instruction pair: the final item-confirmation path loads its comment-line
interrupt argument before clearing animation 0x65, where the target clears
first. The stack gap is not a larger frame allocation.

The following offsets are relative to ESP after the saved registers, before
pushing call arguments:

| Stored value | Target | Candidate |
| --- | --- | --- |
| Loop counter and related spills | +0x08 | +0x0c |
| VM pointer spills | +0x0c | +0x10 |
| First-show animation 0x61 and state-1 animation 0 return areas | +0x0c | +0x10 |
| Other three title-file creation return areas | +0x10 | +0x10 |
| Vertical-title comment animation return area | +0x14 | +0x14 |

The uncached `title-screen-stackpack.jsonl` trace records 27 storage objects
packed into three colors. Its guard reproduces all 89 ordinary menu owners
(`title-screen-stackpack-control.json`). The candidate's VM spills and first
five return areas share a color; the loop spills use another, and the final
comment-animation return area uses the third. The target uses four distinct
slots for the values above. Uniformly shifting the candidate's stack operands
would therefore corrupt the already correct three title-file creation arguments.

The separate `title-screen-liveness.jsonl` observation completes two
1,601-tuple walks after local liveness and live-on-definition computation.
Both terminate normally, and its terminal guard reproduces the same 89 owners
(`title-screen-liveness-control.json`). The first four return objects appear
only around their creation and assignment; the fifth and sixth also occur in
later call alias lists. This differs from `take_snapshot`, whose returned
handle remains in later surface-copy alias sets. Use the uncached stackpack
trace for color facts: the liveness observer's cached enumeration/color
snapshots were stale and are excluded from this finding.

## Title-screen source and shared-provider controls

All controls below use incremental ordinary builds and complete related-owner
comparisons. None repairs the title-screen owner:

- Named `const AnmId` values for the two differently placed return areas
  retain the 3,964-byte extent but change the return load and reduce matching
  bytes to 3,829 (`title-screen-named-ids-strict.json`).
  Extending the first background result with a const reference also changes
  the return load and fails the reviewed switch mapping without fixing the
  stack layout (`title-background-ref-strict.json`).
- Direct initialization in the shared world-effect creator changes its
  previously exact 236-byte owner to 222 bytes. A 395-owner reverse-call and
  complete-TU scope finds that regression without a title-screen improvement
  (`world-direct-init-strict.json`). Restoring the provider restores its pass
  and all preceding verdicts (`title-screen-restored-strict.json`).
- Reusing `interrupt_and_clear` for the eight item-confirmation cases leaves
  a 3,952-byte owner (`title-clear-helper-strict.json`). Resetting the handle
  with `AnmId()` instead leaves the original 3,899/3,964 result
  (`title-clear-value-strict.json`).
- Reusing the existing `TitleInf::create_effect` member for all five title
  creations changes the alignment prologue to the EBX-based form and leaves
  3,976 bytes (`title-create-helper-strict.json`). Reusing it only for the
  first-show background and state-1 root preserves the original mismatch
  (`title-initial-create-helper-strict.json`).
- Combining the eight identical confirmation case bodies leaves 3,956 bytes
  (`title-shared-confirm-strict.json`). Preserve their current
  separate source bodies until their earlier control-flow effects are traced.

The next useful comparison is storage-family assignment and allocation order,
including the producer's return summary. The title-screen evidence does not
support carrying over the snapshot's escaped-return explanation or adding an
unused local to occupy the missing slot.

All source controls are restored. The final complete 89-owner comparison is
`title-storage-final-strict.json`: 75 local passes, eleven incomplete and
three mismatches. The difficulty-selection pass survives; this storage study
adds no newly exact owner. The roadmap next checks the title tick caller and
practice-stage selector's alignment context before returning to this packing
question.

### 2026-12-12 — confirmation order and root return storage

`b6137b1` binds the two confirmation handles through a reference helper.
The title ID is cleared before the comment argument is loaded, restoring
12 bytes. `01e73a5` gives the state-1 root creation its own return object
without altering `AnmLoaded::create_effect` or its by-value ABI. This
recovers all loop-counter and VM-pointer operands and the first 0x61
creation's slot. At that checkpoint the title owner matched **3,960/3,964**
bytes. All three dispatches and 227 linked fields agreed; the other 84
scoped owners are unchanged.

The four residual bytes are the return-slot operands at `+0xa8`, `+0xe8`,
`+0x121` and `+0x16b`. The three title-file creation temporaries use
`ESP+0xc` instead of `ESP+0x10` after accounting for their pushes. The
state-1 root uses `ESP+0x10` instead of `ESP+0xc`. Combining the two
return families in an eight-byte record grows the frame instead of
swapping their use of the existing slots.

The read-only relink in `.analysis/title-sol-dec12/trace/` reproduces the
complete retained native title body and its 87 relocation sites. It
observes 27 StackPacking elements and four colors. The root return
object interferes with two inlined VM receiver spills, the first banner
return, and the comment return; the three displaced ordinary return
objects have no such interference with the VM spills at coloring.
Shrinking the root object's scope loses the corrected spill placement.
Continue with the return lifetimes and their interference, not another
change to the confirmation switch. See `retained-root-audit.json` and
the focused controls under `.analysis/title-sol-dec12/`.

Putting the three background returns in one caller-owned buffer, with an
ordinary state-1 root return, leaves 3,930 matching bytes. The read-only
relink in `.analysis/title-sol-dec12-return/background-graph/` reproduces
that candidate's full title body and 87 relocation sites. In its 25-element
graph, the background buffer is colored at vertex 5, before the VM spills.
It conflicts with both loop and VM storage, so it takes `ESP+0xc` and moves
the VM spills to `ESP+0x10`, the reverse of the target. In the retained
27-element graph the explicit root is colored at vertex 25, after the VM
spills. Merely extending a background buffer's lifetime adds conflicts
without giving them the required allocation order. Restricting trivial
return storage to the startup states produces the same 3,930-byte match;
moving the source initialization case after the waiting case makes the
spill layout worse despite preserving the reviewed switch mapping.

Keeping a creation result in the full expression of its interrupt,
copying its scalar ID, and reusing a named child pointer in the startup
loop do not improve the four-byte residual. Writing the actual child
pointer through the root result's storage changes the complete extent to
3,948 bytes. These controls are restored; their reports are in
`.analysis/title-sol-dec12-return/`.

### Share only the recreation return slot

The two background recreation paths can share one `AnmId` return object
while the first-show and state-1 root calls use ordinary temporaries. This
recovers the recreation operands at `+0xe8` and `+0x121` and the root at
`+0x16b` without moving any VM spill. The sole residual byte is at `+0xa8`:
the first-show `0x65` call passes `ESP+0x18`, rather than `ESP+0x1c`, after
pushing the first three arguments.

The replay in `.analysis/title-return-lifetimes/` compares all 3,964 bytes,
three dispatches, 227 linked fields and 87 relocation sites. The other 86
scoped rows and 2,929 bindings are unchanged. The complete upper and lower
ECL bodies reproduce after resolving moved addresses. The build took 16.03 s
and 279,852 KiB peak RSS; the audit took 26.29 s and 192,460 KiB.

The calibrated read-only relink in `observer/` reproduces every title byte
and relocation site. StackPacking now has 26 elements and four colors.
The recreation slot enters at vertex 18, after the two startup VM receiver
spills at 5 and 6, rather than before them as in the all-background control.
Its interference row includes the loop spills, the VM spills and the four
remaining return objects. This explains why sharing just the recreation
storage preserves the VM layout, but not why the first-show temporary needs
its own slot in the target.

Giving each return its own explicit slot grows the frame. Restricting the
shared recreation slot to the `else` branch restores the last banner operand
but moves the VM spills again. Combining the two first-show assignments in
one full expression preserves the switch layout but moves the remaining
operand to `ESP+0x14`, farther from the target. A named banner result or a
lifetime-extended reference changes the return-load schedule and shifts
reviewed case entries. Restoring the dedicated root return with a branch-local
recreation slot returns to the original four residuals. Explicitly aligning a
banner slot grows the frame instead of helping. Keep the direct by-value calls
and compare first-show interference with the retained recreation slot.

The title frontier still records the older pre-confirmation layout, which
matched `+0xa8` but missed many current matches. The four-byte pre-edit report
already differs at `+0xa8`. `check-frontier.py` correctly rejects that offset
against the older record; the record has not been overwritten.

A later sweep confirmed that `+0xa8` is the slot the two recreation calls use.
Sharing it with the first-show `0x65` call alone (not the recreation calls)
repairs `+0xa8`; adding one recreation call leaves only the other one wrong.
All three together reorder the slot ahead of the loop VM spill. Block-scoped
result objects take other slots, and no tested subset of the seven
`create_effect` calls closes all bytes, so the committed two-call form stays.

## The tick caller changes alignment throughout the menu chain

The `menu-alignment-stages.jsonl` observation completes all ten global-stage
snapshots and reproduces the 89 ordinary menu owners
(`menu-alignment-baseline-control.json`). The world-effect creator has local
alignment weight 8. `TitleInf::on_tick` has local weight zero and accumulated
weight 4,073,660; its two direct world-creator calls form one weight-2 edge.
After the new decision and final selection its node flags are 0xc00. The
practice selector and key-config handler have flags 0x1800 and local weight
zero. This is the current candidate's graph, not the target's unavailable IR.

Reusing the existing `TitleInf::create_effect` member for either the first
return-path creation or both creations removes that weight-2 direct edge.
The ordinary build removes the tick caller's ESP realignment, but changes its
callees too:

| Complete owner | Target size | Baseline size | Helper-control size |
| --- | ---: | ---: | ---: |
| `on_tick` | 1,452 | 1,460 | 1,452 |
| `do_practice_stage_select` | 1,232 | 1,292 | 1,220 |
| `do_key_config` | 812 | 836 | 800 |
| `update_key_config_cursor` | 1,540 | 1,540 | 1,540 |

The cursor's preceding local pass becomes a one-byte mismatch: its allocation
is eight rather than twelve bytes. The tick owner still fails its independent
switch guard, despite reaching the target length. Its replay pointer stays
in EBX with a branch-local save, where the target spills it and later reads it
into ESI. One redundant ECX reload also remains. The 89-owner comparisons are
`tick-create-helper-strict.json` and `tick-spell-create-helper-strict.json`.
The whole group regresses from 75 to 74 local passes, so neither source control
is retained.

The one-helper `menu-caller-frame.jsonl` trace also exits normally and
reproduces all 89 owners (`tick-one-helper-frame-control.json`). Final node
flags are now zero for the tick caller, practice selector, key-config handler
and key-config cursor. All five remaining locally weighted callee edges of
the tick caller have weight one; other edge weights total 55, exceeding the
five-to-one new-decision threshold (5.0 at RVA 0x18d20). Final alignment
hoisting separately uses 3.0 at RVA 0x18d18. The selector and key-config
handler each have only one locally weighted callee edge. Two native
frame-decision walks per selected function
record zero return weight and zero in both reference counters from
`MdmComputeReferenceWeights` (RVA 0x17eec0). `MdmDetermineDoubleAlignAndFpo`
(0x17ed42) therefore has no independent native weight to restore those frames.
The target's original source property that selected its frames remains unknown.

Other ordinary controls also fail the complete tick owner: a replay reference
and a demo-loader return helper retain 1,452 bytes; a demo-index reference
leaves 1,444; a shared title-display exit leaves 1,436. Replacing the state
setter's timer reset with `reset_inline` retains its exact 115-byte provider
but does not remove the caller's ECX reload. These reports use the
`tick-replay-reference`, `tick-demo-loader`, `tick-demo-index-reference`,
`tick-shared-title-exit` and `state-expanded-reset` prefixes. All controls are
restored. Reaching one correct prologue is insufficient evidence for retaining
a change to this call chain.

## Replay-save address grouping precedes the late displacement fold

The baseline `do_replay_save` owner at 0x453c10 is 1,432 bytes, but fails its
reviewed switch mapping. An instruction alignment with absolute addresses
abstracted narrows the code-shape differences to the remembered-name copy and
the BOMB path's indexed space store. This diagnostic does not validate linked
fields or override the independent switch record.

The target adds 0x19f8c to the Scorefile pointer before its copy loop and
stores through `[ecx+edx-1]`. The candidate folds that field offset into the
store, `[edx+ecx+0x19f8b]`. The longer store shifts the BOMB path and following
case entry; later alignment absorbs the size difference. Equal complete
extents therefore do not establish equal switch ownership. The target BOMB
path uses a memory decrement followed by `[edi+eax+0x5a48]`, while the baseline
candidate's store reverses those base/index roles.

`replay-save-phases.jsonl` completes all eight linear walks, with 742, 631,
597, 560, 537, 580, 431 and 431 statements, respectively. Its terminal guard
reproduces all 89 ordinary owners (`replay-save-phases-control.json`). For the
saved-name write at IR source location 0xa9:

| Observation | Address form |
| --- | --- |
| AddrModes and Lower returns | Separate LEA with displacement 0x19f8c |
| PreEncode entry | Store already contains displacement 0x19f8c |
| PreEncode return | Store displacement becomes 0x19f8b after increment scheduling |

The ordinary-breakpoint observation `replay-save-ssa.jsonl` identifies the
late merge inside `SsaPeepsMd` (C2 RVA 0x1d18d0). Its
`PpSsaAddImmed` call (0x8223a) folds an ADD-immediate of 0x19f8c into the
byte store at 0x82a6b, returns one and removes that ADD. The adjacent
register SUB returns zero from the same peephole. The observer exits normally
and reproduces all 89 ordinary menu owners (`replay-save-ssa-control.json`).
A preceding hardware-watch pilot crashed GDB; its `replay-save-watch-crashed`
files have no completed replay guard and are excluded from this conclusion.

The earlier phase snapshots explain why the candidate exposes that ADD to
the peephole. At PreLower entry the field address is independently
`Scorefile + 0x19f8c`. Already at AddrModes entry the invariant address is
regrouped as `(Scorefile - initial_source) + 0x19f8c`. Lower retains that
ordering. After allocation the offset ADD can feed only the memory operand,
so the late peephole absorbs it. The target instead adds the field offset
before subtracting the source. The subsequent `replay-save-loop-modes`
observer completes five `LoptBuildAddressModes` entry/return pairs (RVA
0x18ce4b). At its last return the copy still subtracts the initial source from
`Scorefile + 0x19f8c`; the regrouping therefore happens later, before
AddrModes entry. All eight phase walks finish. Its guard reproduces all 89
ordinary menu owners (`replay-save-loop-modes-control.json`), with the
contemporaneous reverted PosVel compound-update control still in the linked
inputs (`replay-loop-compound-context-strict.json`). Follow expression
canonicalization rather than repeating the address-mode constructor or final
store spelling.

The focused `replay-save-regroup.jsonl` observation then isolates that
canonicalization. `GlobalOptimize` returns the field ADD followed by the
source SUB. The next `OptFuncExpr` call (RVA 0xd7600) enters with that form
and returns the source SUB followed by the field ADD. `Opeq` and AddrModes
subsequently receive the regrouped expression. Every selected walk reaches
its terminator; the normal-exit guard reproduces all 89 ordinary menu owners
(`replay-save-regroup-control.json`, ordinary comparison
`replay-regroup-current-strict.json`). Follow this particular OptFuncExpr
invocation's expression boundaries. The subsequent `replay-save-inner-expr`
observer completes 45 events and reproduces all 100 menu/common-math owners.
`OptExpr2` (RVA 0x92ae0) enters with `SUB #1064, #606`, where #1064 defines
`Scorefile + 0x19f8c`, and returns `ADD (SUB Scorefile, #606), 0x19f8c`.
The later weighting and tuple rebuilding already receive that form.

`replay-save-pure-expr.jsonl` narrows the rewrite within OptExpr2. Its 183
events finish without truncation and reproduce all 89 ordinary menu owners
(`replay-save-pure-expr-control.json`, ordinary comparison
`replay-pure-current-strict.json`). OptFindPureExpr visits the field-address
definition; OptBuildTree substitutes it inside OptPureExpr. The resulting
three-term ADD contains Scorefile, 0x19f8c and a negated source pointer.
FactCanonSort moves the negated source before Scorefile and the constant.
OptFinalPeeps (0x1c8cca) returns the source SUB nested inside the field ADD.
This happens before OptLeftWeightTree or register allocation. The selected
read-only decompilations are `compiler-replay-expr2.c` and
`compiler-replay-pure.c`. Recover why the original field-address computation
remained separate; changing a final register preference misses this earlier
expression expansion.

Two private compilation-unit controls include MainMenu and MainMenuStates in
opposite orders, replacing only those two ordinary objects in the real link.
Both retain the 89 owners' complete lengths and the replay copy/BOMB code
shapes. Neither repairs the tick/practice frame sizes. These diagnostics are
`amalgamation-menu-first` and `amalgamation-states-first`; they provide no
reason to change the maintained build recipe or source-owner rules.

The bounded source controls are restored. A local cursor value, before or
after the decrement, changes the target memory decrement into a register
decrement and store. A cursor field reference leaves the original mapping
failure. A Scorefile receiver helper, explicit copy loop, structured
`ScorefileData::status.name` view and helpers for remembering/erasing a name
also fail. The explicit loop extends the source-pointer lifetime across replay
operations; the structured status view leaves the original 1,432-byte result.
Reports use the `replay-bomb-local`, `replay-name-helper`, `replay-copy-loop`,
`replay-status-view`, `replay-cursor-field-reference` and
`replay-name-operation-helpers` prefixes. These controls do not justify a
padding variable, a compiler-flag change or relaxed table ownership.

Further source controls also fail: naming the destination pointer retains the
1,432-byte mapping failure; a local buffer accessor plus const BOMB reader
produces 1,436 bytes; a real cross-TU Scorefile buffer provider and a
method-entry const title reader retain 1,432. The provider's five annotated
Scorefile owners were included in the 94-owner check. An explicit
source-plus-offset copy still folds the field offset and introduces another
copy SIB difference. All are restored. Reports use the
`replay-destination-local`, `replay-name-accessors`,
`replay-scorefile-provider`, `replay-read-owner` and `replay-relative-copy`
prefixes. The final restored report, `regroup-frontier-restored-strict.json`,
checks the 89 menu owners plus eleven angle/PosVel owners: 84 local passes,
eleven incomplete and five mismatches. All 89 menu verdicts and matched-byte
counts remain unchanged.

A method-entry `char *name` shared by all name operations changes the copy
loops and expands the replay owner to 1,448 bytes. Restricting a const name
pointer to the save branch retains the original 1,432-byte mapping failure.
Both are restored (`replay-name-cursor-strict.json` and
`replay-save-name-binding-crypt-select-strict.json`).

## 2026-12-14 — interrupt and immediate run

`TitleInf::interrupt_child_and_run` (0x44a700) uses the existing
`AnmVm::interrupt_and_run` operation. Its inline call boundary restores the
one-word frame and the matching epilogue: the former 127-byte candidate
now passes the local strict comparison of all 129 bytes. The temporary
surface-lifetime experiment in the loader is restored. The focused
173-owner report preserves the preceding exact owners in the overlapping
scope; the menu helper is the only changed verdict there. The complete
ANM interpreter remains a local exact owner at 14,177 bytes.
See the r84 `title-leaf-scope.json` and ordinary linked images under
`.analysis/`. Factory acceptance remains unsubmitted.
