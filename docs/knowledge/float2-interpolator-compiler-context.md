# Paired 2D interpolation returns and Hermite operands

The original `InterpFloat2::step` (`0x463d40`) and radial entry (`0x425570`)
have the same complete 757-byte body after rebasing their one curve call.
Each contains 207 reachable instructions, returns with `ret 4`, and ends
before eleven INT3 padding bytes. Their only differing field is REL32 at
`+0x29f`; both call `interp_common_methods` at `0x4033f0`.
The original-only traversal and byte comparison are
`.analysis/title-compiler/review-float2-original-clones.py` and
`float2-original-clones.json`. Candidate sizes are not inputs to that review.

The maintained-source result is
`.analysis/title-compiler/float2-value-related-strict.json`: 203
related owners, with 180 local passes, 17 incomplete and six mismatches.
No preceding pass is lost and no new exact owner is claimed. The ordinary
2D entry changes from a 758-byte incomplete candidate to a complete 757-byte
mismatch; the radial entry recovers the fifteen output-copy bytes. Both now
match 603 of 757 bytes with six independently bound linkages. Their replayed
bodies are identical at one virtual base. All 154 differing bytes lie between
`+0x1c5` and `+0x288`, inside the Hermite branch. The complete caller retains
all 1,692 bytes and 48 linked fields, and integer RGB interpolation keeps
its complete 926-byte pass. The build is incremental; Oracle rules and broad
historical ledgers are unchanged. Factory acceptance remains unsubmitted.
See `float2-value-remaining.json` for the full-body comparison and residual
range.

## Value return and complete caller

The old radial declaration used a void output parameter. Returning the vector
by value restores EAX as the output address in all three copy exits, recovering
15 bytes of the full comparison. An explicit pointer return generates the
same code in a separate control, so these bytes do not uniquely identify the
original source signature. The retained value-return form is consistent with
the other vector step methods and the two original bodies.

Enemy interpolation now initializes each real radial-result local from the
returned vector, then writes distance and speed to the motion fields. The
paired ordinary 2D step uses the radial copy's nested timer branches and
goal-first acceleration addition. No type layout changes. The target writes
the integer frame before fractional time; the nested timer preserves that
source order.

The private copied-source baseline reproduces all 67 complete Enemy/Interp
owners after linked fields are excluded. Its direct complete comparisons are:

| Source form | Radial owner | Enemy interpolation caller |
| --- | --- | --- |
| Void output parameter | 588/757 matching bytes | 1,692-byte pass |
| Vector value return | 603/757 matching bytes | 1,692-byte pass |
| Explicit pointer return | 603/757 matching bytes | 1,692-byte pass |
| Same value-return body in both 2D entries | Both 603/757 | 1,692-byte pass |

These controls use `radial-return-*` and `radial-clone-*` under
`.analysis/title-compiler/`. Their private producers are diagnostic evidence;
the maintained-source comparison is recorded in `float2-value-related-strict.json`.

## Remaining multiplication order

The value-return change leaves the Hermite machine bytes unchanged. The
following keys belong to the preceding ordinary void-return baseline.
The successful read-only `trace-radial-canonical.py` observation exits normally
and reproduces all 67 ordinary owners. Six complete phase walks and 473
key observations place the remaining X-component choices before native
lowering. In the inlined SDK multiplications, the relevant keys are:

| Product | Coefficient key | X memory key | Candidate first operand | Target first operand |
| --- | --- | --- | --- | --- |
| First tangent | `0x10180` | `0x10008` | Coefficient | Vector component |
| Final tangent | `0x101a0` | `0x1a008` | Vector component | Coefficient |

These operand orders are present before Lower. The native body loads the
final tangent's X before DIVSS and folds the first tangent's X into coefficient
multiplication; the target has the opposite choices. The later register
allocation also differs throughout the Hermite calculation. The receiver-address
ordinals for those two SDK products are `0x128` and `0x125`; they belong to
this compiler observation, not to the reconstructed source.

Preserve `radial-canonical.jsonl` and the `radial-canonical` guarded image,
map and receipt. The earlier two-entry phase observation also reproduces the
67 owners and completes all sixteen walks (`float2-baseline-phases-*`). One
debugger launch timed out before connecting; its separate
`radial-canonical-start-failed-*` logs contain no operand evidence. The
successful retry ran after this game's private compiler jobs finished.

## Rejected controls

A shared value-return helper generates 758-byte entries, whether its weighted
vectors use scalar-first or vector-first multiplication. Explicit component
construction in that helper gives 736 bytes. A reference to the final tangent
gives 758; four input references keep 757 but fall to 593 matching bytes.
Moving only the final scalar to the left keeps the 603-byte result.

Naming three real Hermite basis values gives 760 bytes; naming four gives
761. These are used arithmetic values, but their changed lifetimes also move
the early 1.0f constant and alter earlier branches. They do not repair the
complete owner and are not retained. Inputs and full private comparisons use
the `radial-common`, `radial-value-expressions`, `radial-basis` and
`radial-input` prefixes. Follow actual operand definitions and their surviving
address symbols before trying further coefficient declarations; compare the
whole owner and its caller together.

Using `D3DXVec2Scale` for the four weighted vectors gives 750-byte entries.
Accumulating those terms through `D3DXVec2Add` gives 749 bytes. Both controls
preserve the complete 1,692-byte caller, but neither reaches the independently
recovered 757-byte extent. Their source, build inputs and comparisons use the
`radial-sdk` prefix; neither form is retained.
