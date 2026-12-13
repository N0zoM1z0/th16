# Further complete remapped-switch owners

The 2026-11-11 original-only review establishes ten complete code/table scopes.
Six existing C++ candidates pass their entire independent original scopes,
adding **2,622 exact primary bytes**. Full replay reports **796 exact, 61
mismatch and 358 incomplete**, covering 128,672 exact primary bytes. All 790
preceding exact results and all 851 preceding comparison units remain unchanged;
six new units give 857 total. No game source change is retained in this batch.

## Original code and both complete tables

| Original entry | Owner | Code | Alignment | Target entries | Map bytes | Full bytes |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| `0x0041AA70` | EnemyManager::allocate_new_enemy | 749 | 3 | 8 | 92 | 876 |
| `0x00423F80` | EnemyInf::get_int_global_ptr | 263 | 1 | 16 | 63 | 391 |
| `0x00424C10` | EnemyInf::get_float_global_ptr | 368 | 0 | 25 | 81 | 549 |
| `0x00431FE0` | LaserLineInf::run_ex | 1,550 | 2 | 5 | 16 | 1,588 |
| `0x00438CB0` | LaserCurveInf::run_ex | 1,512 | 0 | 5 | 16 | 1,548 |
| `0x0045F610` | AnmVm::get_int_var | 254 | 2 | 18 | 36 | 364 |
| `0x0045F780` | AnmVm::get_float_var_ptr | 176 | 0 | 16 | 32 | 272 |
| `0x0045F890` | AnmVm::get_int_var_ptr | 108 | 0 | 8 | 30 | 170 |
| `0x0046C0D0` | AnmManager::convert_texture | 1,964 | 0 | 5 | 30 | 2,014 |
| `0x00472030` | EclRunContext::ecl_run | 6,683 | 1 | 67 | 94 | 7,046 |

The preceding inventory ends at the executable code and omits the owned data.
The complete scopes are derived by
`.analysis/review-remapped-owner-scopes.py`, using only the canonical original
and `.analysis/remapped-owner-baseline/functions.csv`. Neither candidate sizes
nor artifacts enter the derivation. All ten original bounded patterns are
retained, including the four whose candidates still do not pass.

Each entry has one adjacent unsigned CMP/JA/MOVZX/JMP dispatch. The original
bound derives the complete byte-map count; its maximum remapped index and the
two table operands establish the contiguous complete target table. Recursive
traversal follows direct branches and only the mapped indirect destinations.
Every code instruction is reached; no unexplained unreachable block or tail
transfer is omitted. All targets are decoded owned instruction starts, and
guard bypass is rejected. No independent inventory entry overlaps the result.
Every byte through the complete map is owned; following INT3 padding ends at
the next independent entry and receives no credit.

Full bytes, hashes, instructions, all case offsets/map values, traversal counts,
padding and explicit ownership records are in
`.analysis/remapped-owner-original-scopes.json`. Original inventories now retain
those complete extents. The new records reuse the existing bounded-remap
profile; they do not permit arbitrary indirect dispatches.

## Complete comparison results

The enemy allocator, both enemy global-pointer getters and all three listed
Anm variable getters pass. Their 2,622 primary bytes comprise 1,918 code bytes,
six alignment bytes, 364 absolute target bytes and 334 map bytes. Each candidate
has the complete same-start PDB contribution and declared source producer.
All external fields retain independent bindings; both table-address operands
and every target slot retain authoritative PE relocations. Whole raw maps and
case mappings remain required by the ownership profile. There is no shortened
code-only comparison or additional table-only credit.

The two laser candidates remain 1,748 and 1,720 bytes against their independent
1,588/1,548-byte originals. Texture conversion remains 1,822 against 2,014.
The ECL interpreter candidate is 7,462 bytes against its 7,046-byte original and
still exposes three unbound fields before the audit reaches its extent check.
These four complete original reviews grant no candidate exact credit. Do not
resize originals to candidates or infer missing bindings from equal-looking
addresses.

## Alignment and raw selector coverage

Original alignment includes the complete encodings `66 90` and `0F 1F 00`.
The verifier now decodes each entire zero-to-three-byte alignment interval,
requiring only NOP or INT3 instructions and no undecoded byte. Arbitrary code
remains rejected. A different valid NOP encoding still changes raw primary
bytes and produces a mismatch.

Capstone stops within the byte-map suffix of five otherwise complete candidates.
The existing Oracle data-coverage contract handles these unlinked raw bytes.
The audit now explicitly records only the undecoded suffix of an independently
reviewed complete map and serializes that declaration into the retained unit.
The suffix must be trailing, nonoverlapping and fully covered; code, absolute
table entries and every map byte remain in the full comparison. Neither
`oracle_fields.py` nor the raw replay algorithm changes.

These declarations classify data for coverage; they do not normalize or mask
it. The complete ownership check first requires every map value. A separate
raw-replay control changes an undecoded selector byte in the real 391-byte PDB
owner and obtains 390/391 matching bytes. Normal complete-owner validation
also rejects that altered mapping. Missing, shortened or expanded coverage
declarations remain refused.

## Rejected circle/rectangle source trial

The complete 400-byte circle/rectangle collision helper has 243 matching bytes.
A natural trial writes the two rotation products as matrix coefficients times
coordinates, reversing the multiplication operands. It builds incrementally
but leaves the complete result at 243/400; the trial is rejected and restored.
Full original and baseline/trial/restored owners, instructions and receipts are
retained in `.analysis/circle-rect-source-trial.json` and
`.analysis/circle-rect-{source-baseline,matrix-products-artifacts}/`.

Current source and full build-input identity equal the baseline. Restored outputs
are freshly rebuilt, all four artifact hashes match their receipt and all 192
dependency stamps validate. See `.analysis/circle-rect-restored-check.json` and
`.analysis/circle-rect-restored-build.log`. No clean build or archived-output
substitution is used.

## Validation

All 162 controls pass across seven relevant suites: primary switch ownership
(36), private identities (33), strict Oracle (14), reviewed linkages (26),
focused audit (3), constructor EH (25) and empty EH (25). New controls compare
all six full owners, mutate every map byte on both sides, check multibyte
alignment and raw selector replay, and refuse the four different candidate
extents. Existing relocation, guard, case, ownership and byte-coverage refusals
remain in force.

Evidence includes `.analysis/remapped-owner-{focused,complete-focused}.json`,
`.analysis/remapped-owner-full-audit.log`,
`.analysis/remapped-owner-regression-check.json` and
`.analysis/remapped-owner-{switch,static,oracle,linkage,focused,constructor-eh,empty-eh}-controls.log`.
Source-origin review remains open; Factory acceptance remains unsubmitted.
Nothing is published.

## 2026-12-12 — lower ECL result tails

At `0x00472030`, the retained 7,046-byte interpreter has the original
94-byte remap, but only 51 resolved entries agree. The original integer
arithmetic push is in ADD (50); SUB and MUL jump back to it. The
candidate places that push in MUL and shortens SUB's forward jump. The
integer comparison push similarly lives in EQ (59) in the original and
NEG (83) in the candidate. This moves 35 bytes from 59 to 83, independent
of the operand encodings.

The original float operations use two separate push tails, ADD/SUB and
MUL/DIV. Giving ADD/SUB explicit result words recovers their normalized
172/130-byte sequences, but makes all four operations use one tail.
Changing the write to an integer member, a byte-stream address or `memcpy`
produces the same result. The left operand and result still use `ESP+0x14`
instead of `ESP+0xc`. A separate result word for NEGF (84) restores the
114-byte span but also changes rotation and stack coloring. None is
retained. Keep the two float tail families distinct before trying to
recover their stack homes.

The random-ring arm also needs an SSE multiply with the RNG result as
the register destination. Inlining the interpolation expression at the
call site lets the RNG value stay on the x87 stack through the multiply
and add. Reference parameters preserve the retained SSE sequence but do
not change its operand schedule. See the case reports and build logs in
`.analysis/ecl-boss-focus/dec12-sol-lower-cases/`.

## 2026-12-12 — reuse the floating result word

`49d6491` reuses the decoded left operand's word for ADDF, SUBF and
NEGF. Keeping the raw integer value separate from the reusable word
lets C2 keep the byte cursor in EAX and the operand in ECX; the word
lands at the original `ESP+0xc`. ADDF and SUBF now share their own
172/130-byte pair, distinct from the 172/130-byte MULF/DIVF pair. The
first 167 bytes of ADDF (`0x4726f1`) and all 130 bytes from SUBF to the
next case (`0x47279d`) agree raw. The ADDF tail still enters the zero
stack-reference check instead of jumping directly to instruction advance.
NEGF recovers its own 114-byte body without absorbing SINE's 119-byte
case; two base/index encodings still differ. Naming the remaining
stack-reference count also recovers a raw 64-byte rotation window
starting at `0x47365c`.

The retained owner is 7,042 bytes against 7,046. The 94 remap bytes still
agree; 22 resolved entries agree instead of 51. The old SUBF contained
an extra 42 bytes, shifting later entries toward their original offsets
until the missing 35-byte EQ push caught up. The next layout task is to
move the integer push tails from MUL to ADD and from NEG to EQ.
Restructuring the ring scale in place reaches 7,046 again but substitutes
x87 for the original SSE multiply and changes the ring span from 157 to
165 bytes (target 161); that control is not retained.

The 102-owner replay keeps the other 101 results, extents and binding
identities; `ecl_run` still stops at the independent owner check. The
upper interpreter's case report is unchanged. See `retained-audit.json`,
`retained-lower.json` and `retained-upper.json` in
`.analysis/lower-ecl-push-owners/`.

## 2026-12-12 — trace the integer tail placement

The single-threaded C2 observer reproduces the ordinary 7,042-byte
candidate body and all 77 base-relocation offsets. Moving the common
labels inside the ADD and EQ arm scopes also reproduces those bytes and
relocations. In the ordinary candidate, the EQ writeback stays beside
EQ through `Inline`, `MscFixGotoLinenumber` and `FgBuildFlowGraph`.
`FgDFOReorderLoopRecogEx` moves that same block behind NEG: the EQ tag
store changes from tuple 1692 (NEG 3275) to tuple 3148 (NEG 3099).
The arithmetic writeback already follows MUL in the initial tuples for
the retained source. Both placements survive `GoptSsaBasedTailMerge`,
`Lower` and `FgSwitchTailDup`. To test how the original got backward
branches to ADD and EQ, compare the early and late graphs of separate
source writes; moving a single shared label does not preserve the
source-order placement through DFO.

Explicit per-arm integer writes duplicate the arithmetic tail and grow
this owner by 96 bytes. An inline opcode specialization gives ADD the
original 134-byte span but changes its cursor schedule and leaves SUB
and MUL with their own writes. The random-ring scalar SSE control
reaches the original **owner** extent but grows opcode 93 to 163 bytes
(original 161) and changes rotation. None of these controls is retained.

The ordinary restore reproduces all 102 focused rows apart from the
fresh link's image hash and PDB age. The read-only snapshots, source
variants and replay are under `.analysis/lower-ecl-integer-tail/`.
`dfo-observer/` brackets the reorder call at `c2.dll+0x14c2bc` and
reproduces all candidate bytes and relocation offsets.

### Independent writes reach the late matcher but do not coalesce

With separate integer writes in each arithmetic and expression arm, all
27 integer tag stores survive DFO. Final flow removes four, but retains
those in ADD, SUB, MUL, EQ, NEQ and NEG. This control retains the order of
the switch arms but grows to 7,538 bytes. The ordinary and read-only
linked controls agree on all 7,538 bytes and 78 relocation offsets.

The broader trace reaches `FgDoCommonTailMerge` for SUB/ADD and MUL/ADD:
C2 accepts the last two comparable tuples, then rejects the next move.
For MUL/SUB the last three tuples match, but one arithmetic tuple still
separates a pair of stack writes and prevents merging. EQ/NEQ similarly
matches the final update, then stops at unlike condition-result tuples.
The broad logging timed out later; `merge-focused/` completes the before/
after replay without the broad logging and retains the same tag-store
positions. The next source control must align the allocated result and
cursor lifetimes before the late matcher, not just emit similar stores.
Both traces and the independent source are in
`.analysis/lower-ecl-integer-tail/`.

In the same directory, `addsub-advance-at-writeback.json` tests advancing the
cursor in each ADDF/SUBF arm instead of using `break`. The common block moves
from ADDF to SUBF, giving 127/189-byte arms instead of 172/130. Giving that
advance to MULF/DIVF and sending ADDF/SUBF straight to the normal advance
preserves the first pair, but gives the second pair the same 127/189 split
(`float-families-distinct-advance.json`). Neither 7,058-byte control is
retained. A direct advance alone does not preserve the leading arm's
writeback.

### Generic stack transfers are a source control, not a replacement

TH11's `SecondaryScript.cpp` and TH20's `EclRuntimeTick.cpp` both model
arithmetic as two tagged copies into operand objects, followed by an update
and push of the left object. TH20's generic calls stay out of line; TH16
inlines the copies and conversions.

Applying that shape with TH16's four-byte payload and one-byte tag keeps
ADD, SUB and MUL's writes separate. The integer-only transfer control is
7,138 bytes, 96 larger than the retained candidate. It also puts MULF/DIVF's
memory operands in the original base/index order, but keeps their wrong
`ESP+0x14` operand word. The full expression control is 7,634 bytes.
Neither is retained. Applying the transfer only to SET and SETF reaches 7,046 bytes
but grows the SET arm and changes rotation and the table destinations. See
`.analysis/lower-ecl-generic-stack/` for all three complete bodies and local
offsets.

### Recover the ring interpolation schedule

The baseline ring observer reproduces all 7,042 bytes and 77 base-relocation
offsets. Its multiplication already takes the range subtraction as the
first operand at `PreLowerGlobalOpts` entry. `Lower` leaves the RNG draw
as a memory operand in `MULSS`. Grouping only the draws does not change
that choice. Sharing the radius input between CIRCLE_POS and RAND_RING_POS
instead exposes the sampled scale as a register operand. Keep each
opcode's output path separate: the single-output control shortens CIRCLE_POS
to 43 bytes, while separate outputs preserve its 101-byte case.

The retained ring parameter record, shared range and paired rotation basis
recover the 161-byte RAND_RING_POS arm. Its multiply is `mulss xmm0, xmm1`
and its scalar load, subtraction and add follow the target order. The first
171 bytes of the 175-byte rotation case are unchanged; only the final
jump displacement changes. LEQ's two base/index encodings now match. The
ring's minimum, maximum and scale still occupy `ESP+0x14`, `+0x18` and
`+0x10` instead of `+0x10`, `+0x14` and `+0x18`; the angle remains at `+0xc`.

The candidate is now 7,046 bytes and both dispatch data regions begin at
the original offsets. The code is still one byte short: the compiler emits
`66 90` at `+0x1a1a` instead of the original single-byte NOP at `+0x1a1b`.
The reviewed code boundary cuts that NOP, so the strict replay stops at
`switch code is not completely decoded`. All 94 selectors and the same 22
resolved entries agree. The 126-owner replay preserves the previous 122
results and binding identities outside this owner's extent and rejection
reason, and the four added math/RNG checks pass. The upper ECL case report
reproduces unchanged. See `.analysis/lower-ecl-generic-stack/retained-*`.

### Recover the multiply and divide operand words

MULF and DIVF keep both decoded words local to their cases and overwrite
the left word with the result. Saving the stack cursor before testing the
tag restores the `ESP+0xc` payload and several base/index encodings. The
retained change replaces 13 bytes with their target values: six in MULF,
four in DIVF, two in LESS and one in MUL. All other owner bytes and 77
relocation offsets reproduce the ring checkpoint. The 126-owner local replay
preserves every result and binding identity, and the upper ECL report is
unchanged. See `.analysis/lower-ecl-ring-colors/retained-*`.

The read-only stack-packing trace reproduces the preceding 7,046-byte body.
Removing the `maximum` field in favor of an equivalent local or reordering
the ring fields gives the same three wrong homes. Sharing the ring and
rotation inputs instead shortens rotation by two bytes without correcting
those homes. The allocator must see different live values, not merely a
reordered record.

Counting down with a cursor at each saved instruction-offset member gives
all 178 bytes of the interpolation epilogue apart from the linked `step`
call displacement when aligned at its first `lea`. Applied alone, the loop
still begins one byte early in the owner, and the edit changes rotation's
SSE allocation. The next comparison control should
account for NOT's jump to EQ's `sete` at `0x4729b3`; the other comparison
branches enter the push at `0x4729b6`. Trying to share only the push misses
the three-byte suffix shared by NOT.

### Keep the NOTF boolean out of the OR/AND exits

In the retained source, NOTF branches to OR's zero result, and OR branches
back to NOTF's one result. The original NOTF uses `cmovnp`; OR instead
branches forward to AND's one result. Giving NOTF an explicit result word
and its own source write restores the 78-byte arm and that OR/AND routing:
late merging still shares the comparison push. The owner loses two code
bytes and the table starts four bytes earlier after alignment. Combining
this change with the saved instruction-offset cursor restores the previous
ring and rotation schedules and keeps the target interpolation loop.
The loop and NOTF match their original instruction order; the complete
owner is still 7,042 bytes and the code ends three bytes short. Restoring
SUB and BIT_AND's near branches adds three bytes each, and sharing the
NOT suffix with EQ removes three. These lengths account for the remaining
code boundary once the owning pushes are in place.

Separate EQ and NOT writes make EQ 145 bytes as in the target, but NOT
keeps its own 91-byte arm. C2 schedules the comparison among the tag and
payload stores in each arm, rather than producing a common suffix starting
at `sete`. Sharing the equality inputs emits a shared comparison instead
of the target's separate `cmp` and `test`.

The 127-owner replay in `.analysis/lower-ecl-compare-owner/retained-audit.json`
adds the 473-byte `InterpFloat::step` owner, which passes. The call in the
epilogue resolves to that exact owner; only its displacement differs in the
178-byte loop. The previous rows and 2,929 bindings reproduce apart from
the lower interpreter's extent and rejection reason. The upper ECL case
report is unchanged.

### Separate source result families can move the native join

Giving XOR through NEG their own source push moves the common machine
write from NEG into AND. BIT_AND recovers its 95-byte span and NEG its
51-byte span; both now branch backward. Keeping OR and AND with the
bitwise cases moves the join again, to just before NOTF. Neither puts
it in EQ, and moving the AND tail changes OR's condition sequence. Both
controls also disturb the epilogue's alignment.

An explicit shared retirement of the integer instructions' reference
count reproduces the previous owner bytes. Carrying an already-empty
reference count from ADDF/SUBF instead loses their distinct writeback.
Changing DIV/MOD operand declarations alone gives the same code; the
separate operand-word controls change the 147-byte bodies and the
rotation allocation. See `.analysis/lower-ecl-arithmetic-lifetimes/`.
