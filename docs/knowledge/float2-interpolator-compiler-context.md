# Paired 2D interpolation and compiler input context

> Status update (2026-12-02): Both `0x463d40` and `0x425570` now pass local
> strict comparison (`9371059`) using a `volatile` cast on `a.x` in vector
> addition. The compiler-context notes below remain relevant if replacing that
> cast with a natural non-volatile C++ form.

A later cleanup control passes the helper's first vector by value and removes
the volatile read. Both complete owners become 758 bytes and change Hermite
scheduling as well as the acceleration sum. Writing the acceleration addition
directly into `self->initial` with `D3DXVec2Add` instead produces 747-byte
owners, losing the target's temporary stores. Both controls are restored;
reports are `.analysis/gui-sound-interp-trial.json` and
`.analysis/gui-sound-interp-cache.json`.

Before `9371059`, `InterpFloat2::step` (`0x463d40`) and the radial entry
(`0x425570`) generated complete 757-byte candidates matching 747 bytes each, with six
independently bound linkages. All ten remaining differences are at
`+0x145..+0x153`, in the constant-acceleration X addition. The Hermite branch
and every other byte agreed after replay. Neither complete owner passed at
that checkpoint.

The incremental report
`.analysis/title-compiler/float2-curve-inputs-related-strict.json` covers 203
related owners: 180 local passes, 17 incomplete and six mismatches. Only these
two owners improve from the preceding 603-byte result; no preceding pass is
lost. Enemy interpolation retains all 1,692 bytes and 48 fields, Float3 step
retains 906 bytes and six fields, and Int3 step retains 926 bytes and six fields.
Factory acceptance remains unsubmitted; broad historical ledgers are unchanged.

## Original pair and retained source

The originals have the same complete 757-byte body after rebasing one curve
call. Each has 207 reachable instructions, returns with `ret 4`, and ends
before eleven INT3 padding bytes. Their only differing field is REL32 at
`+0x29f`; both call `interp_common_methods` at `0x4033f0`. The original-only
traversal is `review-float2-original-clones.py`, with results in
`float2-original-clones.json` under `.analysis/title-compiler/`. Candidate sizes
are not inputs to that review.

Both methods return `D3DXVECTOR2` values. Enemy interpolation initializes its
radial-result locals from those values, then writes distance and speed. The
ordinary 2D method uses the radial copy's nested timer branches and goal-first
acceleration update. The target writes integer frame before fractional time;
the nested timer preserves that source order.

The latest source names the three actual curve-call inputs in the ordinary
branch: floating duration, fractional frame and interpolation mode. Its final
return constructs the pair from current X and Y. The Hermite formula is
unchanged. These source definitions alter the inlined vector operands in the
other branch, recovering 144 matching bytes while leaving only the acceleration
addition unresolved. No unused declarations or type-layout changes are involved.

The preceding void-output declaration matched 588 bytes. A vector value return
recovered fifteen output-copy bytes and retained the complete caller. An explicit
pointer return generated the same code in a private control, so those exits do
not uniquely identify the original source signature. The retained value return
is consistent with the other step methods and the two identical original bodies.
Copied-source controls reproduce all 67 complete Enemy/Interp owners after
linked fields are excluded (`radial-return-baseline-owner-comparison.json`).

## Operand definitions before Lower

Read-only `trace-radial-near-canonical.py` reproduces all 67 ordinary Enemy/Interp
owners and exits normally. Its six complete phase walks contain 473 key
observations. The paired methods have the same residual; the observer follows
the radial copy. Preserve `radial-near-canonical.jsonl`, the guarded image/map
and `radial-near-canonical-control.json`.

Earlier read-only observations of the 603/757 and void-source contexts also
reproduce their 67-owner scopes. The current source changes the two Hermite
receiver keys as follows:

| Product | Coefficient key | Earlier receiver / X memory key | Current receiver / X memory key | Current first operand |
| --- | --- | --- | --- | --- |
| First tangent | `0x10180` | `0x128` / `0x10008` | `0x12b` / `0x16008` | Vector component |
| Final tangent | `0x101a0` | `0x125` / `0x1a008` | `0x128` / `0x10008` | Coefficient |

Both current roles agree with the target. The SDK receivers come from
`self+0x10` and `self+0x18`; `radial-value-key-definitions.json` records those
field definitions in the preceding context. These ordinals describe individual
compiler observations, not identifiers to encode into source.

For these zero-offset reads, the [curve step-back hash derivation](curve-step-back-compiler-trace.md#closing-the-zero-offset-memory-hash-wrap)
explains the period-eight keys. Only the address ordinal's low three bits
survive the memory hash. Naming arbitrary declarations is not a source-recovery
method; follow the real values, address definitions and complete consumers.

The remaining acceleration ADD has the copied initial-X field at key `0x131a0`
and the indirect velocity-X read at `0x18008`, through SDK `_v` ordinal `0x124`.
Descending sorting puts velocity first. The candidate loads `[self+0x18]` before
the initial-X integer copy, then adds the stack field. The target copies initial
X first, loads that stack field and adds velocity from memory. The resulting
instruction sequences have the same extent. `radial-near-acceleration-x.json`
retains the actual ADD tree; the strict report lists all ten differing offsets.

Keep the original whole-vector snapshot when following this field. Constructing
the velocity branch's initial snapshot from components instead drops required
integer stack copies and changes its frame from `0x10` to `0x14`.

The later read-only `trace-radial-field-origin.py` follows the fields back to
their parent symbols and reproduces all 67 ordinary owners with a normal exit.
It confirms that key `0x131a0` belongs to X at offset zero of the actual
eight-byte acceleration `_tmp` (source ordinal 6), not an unrelated result.
Its Y field has key `0x131c0`. The velocity branch's separate eight-byte `_tmp`
has ordinal 4 and X/Y keys `0x12700` / `0x13140`.
`radial-snapshot-field-origins.json` summarizes this evidence; retain the
`radial-field-origin` trace, image, map and control report.

## Repeated sorting and counterfactuals

Changing just the two Hermite X-memory keys at `FactCanonSort`'s store
(RVA `0xdd1f9`) changes that routine's resulting operand order. Both baseline
orders are then restored before PreLower returns, leaving the complete radial
body unchanged at 603 matching bytes. A single sorting hook therefore misses
subsequent decisions.

The `radial-key-watch` counterfactual observes both actual source-list heads.
It completes six phase walks, twelve key changes and 41 head writes, while
retaining the baseline body and the full enemy caller. The writers include:

- `FactCanonSort`: store at `0xdd5c5`, observed at `0xdd5c8`.
- `OptTree`: restoring store at `0xd70ba`, observed at `0xd70bd`.
- `OptLeftWeightTree`: restoring store at `0xd6815`, observed at `0xd6818`.
- `OptBuildTree` and `OptRebuildTuples`: further tree/list reconstruction.

`radial-key-watch-writers.json` resolves the captured stacks using the pinned
C2 symbol map. Follow all relevant sorters when testing an input-definition
hypothesis; a FactCanonSort return does not fix the final order.

Exchanging the two actual X input pairs at Lower entry improves the earlier
radial body from 603 to 727 matching bytes. Thirty differences remain in the
Hermite product schedule and Y/X allocation. Starting instead from the X/Y
return-construction source control and exchanging those same pairs reproduces
all 757 bytes, six linkages and 207 instructions. Its unchanged ordinary 2D
control remains at 630 matching bytes; the caller still passes. Evidence uses
`radial-lower-order-counterfactual*` and `radial-result-lower-counterfactual*`.
These modified compiler processes are diagnostic evidence, not source matches.

## Source controls not retained

All rows below preserve the complete 1,692-byte enemy caller. Each candidate
is compared with the independently recovered 757-byte target extent.

| Source control | Complete 2D candidate | Result |
| --- | ---: | --- |
| Shared value-return step helper, either scalar/vector term order | 758 | Incomplete |
| Component result construction inside that helper | 736 | Incomplete |
| Reference to the final tangent | 758 | Incomplete |
| Four input references | 757 | 593 matching bytes |
| Move only the final scalar coefficient to the left | 757 | 603 matching bytes |
| Three / four named Hermite basis values | 760 / 761 | Incomplete; earlier branches also change |
| Four SDK scales / SDK accumulation | 750 / 749 | Incomplete |
| Inline Hermite helper with four vector references and time | 742 | Incomplete |
| Name the final returned vector copy | 758 | Incomplete |
| Construct only the final return from current X/Y | 757 | 630 matching bytes |
| Name the ordinary branch's vector delta | 757 | 603 matching bytes |
| Put all four coefficients directly in the weighted expression | 756 | Incomplete |
| Construct the velocity snapshot from components, on the X/Y-return base | 756 | Incomplete; snapshot copies and frame differ |
| Reverse the acceleration position addition, on the 747/757 baseline | 757 | 743 matching bytes; velocity update also changes |
| Bind velocity / position storage, with two named floating call inputs | 759 | Incomplete |
| SDK addition into a real next-position temporary, on the 747/757 baseline | 757 | 743 matching bytes |
| Copy-assign the actual snapshot, in acceleration only or both motion branches | 757 | 747 matching bytes; unchanged |
| Shared acceleration helper / one used snapshot across motion branches | 759 / 758 | Incomplete |
| Component additions through real X/Y velocity references, either declaration order | 758 | Incomplete; repairs position X but changes velocity and Hermite code |
| Component additions with direct field reads | 757 | 598 matching bytes |
| Memberwise next-position construction | 758 | Incomplete |
| Component-reference form with named ordinary-branch delta | 758 | Incomplete, including reversed velocity-sum control |
| Component-reference form with integer end-frame input | 757 | 616 matching bytes; reversed velocity sum gives 620 |
| Direct-component form with staged basis values / real curve-field references | 757 | 608 matching bytes in either control |

Inputs, source snapshots and complete comparisons use the `radial-common`,
`radial-value-expressions`, `radial-basis`, `radial-input`, `radial-sdk`,
`radial-hermite`, `radial-result`, `radial-branch`, `radial-inline`, `radial-copy`,
`radial-call`, `radial-acceleration`, `radial-velocity`, `radial-position` and
`radial-add` prefixes under `.analysis/title-compiler/`. The combined curve-input
and X/Y-return form is retained in ordinary source; the standalone return
control is not its complete result.

The later controls use `radial-accel-helper`, `radial-snapshot`,
`radial-lifetime`, `radial-components`, `radial-component-direct`,
`radial-component-basis`, `radial-memberwise` and `radial-curve-fields`.
All retain the complete enemy caller. The 2026-11-28 cleanup removed redundant
native trial binaries, objects and PDBs; source snapshots, maps, recipes,
diagnostic reports and guarded observer images remain. See
[artifact availability](../ARTIFACTS.md) before rerunning old comparison scripts.

Continue from the acceleration ADD's actual temporary field and SDK receiver.
Compare both complete paired owners and their related callers after a retained
change, including any alias or allocation effects in the other branches.

## Position-input boundary controls (2026-12-01)

A local inline sum helper keeps the existing whole-position snapshot, copies
that position into its own input value and constructs the velocity input
from X/Y before adding them. It recovers the target's output-first X ADD,
but both complete step owners grow to 768 bytes and reserve `0x14` stack
bytes instead of `0x10`. Taking the position as a value parameter instead of
making the local copy also produces 768-byte owners; these equal extents do
not make the two complete bodies identical. Moving the snapshot and position
write into a void helper with a mutable position reference produces 769 bytes.
None closes the full owner.

All three controls are restored. The 68-owner Interp/Enemy comparison retains
all 61 preceding passes and both unchanged 747/757-byte mismatches. Evidence
is `.analysis/float2-position-input/`: source/native snapshots, focused reports
and `restored.json`, which also confirms the original source-input identity.
Follow the additional stack color in the returning-helper control before
retaining its local ADD improvement; the input boundary must preserve the
other branches and complete frame as well.
