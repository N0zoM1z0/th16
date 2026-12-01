# ECL stack-value address inputs

`EclRunContext::get_int_arg_given_value` (`0x473e40`) has a complete
175-byte original owner. An entry-rooted walk reaches all 62 instructions
and four returns; the next entry is `0x473ef0`. The current candidate owns
162 bytes and remains incomplete. Its instruction lookup, variable-mask test,
local-address branch and stack-index range check already agree.

The original computes the stack value's relative byte offset as index times
eight plus four, adds the stack top, then reads the value and the type four
bytes before it. It keeps the value in ECX and the type in AL, writes the
value to the incoming argument slot, converts floats into ECX and shares the
return. The candidate folds the type/value offsets into separate indexed
accesses and directly returns from the conversion branch.

Three natural controls preserve all nineteen earlier passes across the
23-owner source unit:

| Control | Complete candidate extent | Finding |
| --- | --- | --- |
| Assign each type branch to one returned integer | 165 bytes | Recovers ECX/AL and the shared conversion return; address calculation still differs |
| Explicit value byte offset and actual value pointer | 166 bytes | Combines index and stack top first, folding the value offset into the memory displacement |
| Return that byte offset through an inline helper | 166 bytes | Same remaining address form; no exact result |

All controls are restored. Follow the actual relative-offset definition
through address folding before trying another equivalent expression.
The private evidence is
`.analysis/ecl-argument-input/`: `target-cfg.json`, complete original and
candidate disassemblies, source/native snapshots and the three strict reports.
`restored.json` verifies nineteen passes and four incomplete owners, including
the unchanged 162-byte argument resolver. No shared header was changed.
