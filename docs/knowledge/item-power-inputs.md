# Item power input copies

`Item::collect_big_power` (`0x4304a0`) still differs in one byte of its complete
373-byte owner. All 24 linked fields resolve. At `+0xe2`, both images load
`Globals::power_per_level` into ECX and copy it to ESI. The original then uses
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
ADD input. The earlier propagation decision has not been traced.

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

All controls are restored. Keep the existing generic helper and score-value
lifetime. A useful next observation is the inlined argument's propagation
before `PreLower`, where the addition already names its saved copy; repeating
local names or sum expressions does not answer that question.

Evidence is retained under `.analysis/item-power-input/`. `baseline.json` and
`allocation-control.json` bind the normal and observed bodies; `allocation.jsonl`
contains the native records, with readable pickup tuples in `allocation.txt`.
The source reports are `amount-local.json`, `value-after.json`, `named-sum.json`
and `positive-guard.json`. `helper-baseline.json` and `final-restored.json`
cover the complete 60-owner helper/caller scope. The last guard control also
checks fourteen angle/PosVel/library owners after their source controls were
restored. `final-guard-restored.json` rechecks all 74 owners with both source
files restored.
