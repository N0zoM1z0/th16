# Item power input copies

`Item::collect_big_power` (`0x4304a0`) now passes all 373 bytes and 24 bound
linked fields locally. Keep the dedicated one-level operation: its addition
reads `power_per_level`, while a saved size survives the notice callback for
the later level comparison. The returned integer result preserves the
pickup's conditional layout. The generic `Globals::add_power` is unchanged.

The earlier baseline at `2f14639` differed in one byte. At `+0xe2`, both images
load `Globals::power_per_level` into ECX and copy it to ESI. The original then uses
`add edi, ecx` at `+0xea`; the candidate uses `add edi, esi`. Both preserve ESI
across the possible full-power notice call and subtract it at `+0x11f` before
the level divisions. The differing operand is therefore the addition's input,
not a missing saved value or an extra global read.

## Native compiler observation

A read-only v141 C2 link reproduces all 24 complete Item/helper bodies after
binding every linked field, checking PDB extents and matching object/module
ownership. This includes the 373-byte pickup and the 93-byte out-of-line
`Globals::add_power`; the private link does not improve either candidate.

At `PreLower` entry, the pickup already copies the actual global field at
offset `0x5c` into the inlined `_amount` parameter. Its integer addition and
later subtraction both use `_amount`. `Lower` retains that identity. At
`NColor` entry, the field load and parameter copy are separate live values;
the ADD still consumes the parameter. Allocation assigns the power value to
EDI, maximum power to EAX, the level-size field to ECX, and `_amount` to ESI.
The same copy and ADD operands survive `NColor` return and pre-encoding.
Changing final instruction scheduling cannot by itself recover the original
ADD input. The follow-up below locates the copy's creation in `Inline`.

The observer captures entry and return for `PreLower`, `Lower`, `NColor` and
`PreEncode` in both functions. Every captured linear walk reaches its end
without hitting the traversal bound. Associate records with their matching
entry episode; C2 can reuse function and tuple addresses.

## Source controls

| Control | Complete pickup result | Other affected passes |
| --- | --- | --- |
| Name the actual level-size value before calling `add_power` | 372/373 bytes matched | All 20 preceding Item/helper passes survive |
| Assign the 100-point value after the power-up branch | 346-byte candidate; wrong extent | All 20 preceding passes survive |
| In `Globals::add_power`, name `amount + power` before storing it | 372/373 bytes matched | All 53 preceding passes survive across 60 Item, Globals and PauseMenu owners |
| Put the helper's successful work inside `if (power < max_power)` with a final zero return | 372/373 bytes matched | Regresses the complete 93-byte out-of-line helper; restored |

These controls are restored. Keep the existing generic helper and score-value
lifetime; the retained one-level operation is described below.

Evidence is retained under `.analysis/item-power-input/`. `baseline.json` and
`allocation-control.json` bind the normal and observed bodies; `allocation.jsonl`
contains the native records, with readable pickup tuples in `allocation.txt`.
The source reports are `amount-local.json`, `value-after.json`, `named-sum.json`
and `positive-guard.json`. `helper-baseline.json` and `final-restored.json`
cover the complete 60-owner helper/caller scope. The last guard control also
checks fourteen angle/PosVel/library owners after their source controls were
restored. `final-guard-restored.json` rechecks all 74 owners with both source
files restored.

## One-level operation and propagation (2026-12-01)

The follow-up read-only link reproduces all 24 complete Item/helper bodies.
It captures 36 entry/return snapshots across expression optimization,
`Inline`, `PreLower`, global optimization and single-use copy propagation;
every linear walk terminates without hitting the bound. Before `Inline`,
the pickup passes the actual global field to the generic helper. At its
return, `_amount` has one definition and two reads, in the ADD and SUB.
Both single-use propagation calls retain those reads. Global optimization
removes the redundant full-power guard but still leaves the ADD using
`_amount`; `PreLower` finally lowers it to the native integer operation.

The retained `add_item_power_level` uses the actual level-size field for the
addition and preserves its earlier value separately for subtraction after the
notice callback. This is the same one-level pickup operation, including the
maximum-power clamp and the comparison after that callback. It recovers ECX
as the ADD input and ESI as the saved size. Directly expanding the operation
inside the pickup instead gives a 366-byte owner with different branches,
frame and register roles; the returned helper result is part of the retained
source shape.

All twenty preceding Item/helper passes survive, and the pickup becomes the
twenty-first local pass. The final replay also covers the known generic-helper
callers in Globals and PauseMenu, because replacing this call changes that
helper's incoming call graph. All 53 preceding passes survive across those
60 owners, giving 54 local passes. The other three incomplete Item owners remain
open; this change does not close their extents.

The new evidence is under `.analysis/item-power-propagation/`.
`propagation-control.json` binds the normal and observed complete bodies;
`propagation.jsonl`, `propagation.txt` and `amount-propagation.json` retain the
phase records and selected parameter uses. `level-field.json` records the
rejected direct expansion, `level-helper.json` is the first complete pass,
and `retained.json` compares the final source and known callers.
