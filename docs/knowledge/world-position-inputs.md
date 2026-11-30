# World-position parent inputs

`AnmVm::world_pos` (`0x40e490`) remains 289/297 bytes in the local strict
comparison. Both external call fields resolve. The only body difference is the
parent Y addition: the original loads output Y and adds parent Y from the
stack, while the candidate loads parent Y first. X and Z already use the
original operand roles. Keep the current pointer-output wrapper and recursive
call; the target has no stack cookie.

## Address identity before lowering

A read-only v141 C2 link reproduces all four complete AnmManager source
owners, with PDB extents, object/module ownership and every linked field
checked. Six entry/return walks cover `PreLower`, `Lower` and `PreEncode`;
all terminate without reaching their bound. The observer also captures 157
arithmetic sort-key inputs, including thirty parent-add records.

At `PreLower` entry, all three parent additions still read the output first.
By its return, Y has reversed. The output Y address now uses an unnamed
temporary instead of the earlier address definition. The late measured
keys explain why Y differs from its neighbors:

| Addition | Output input key | Parent field key | Order at `Lower` entry |
| --- | --- | --- | --- |
| X | `0x14008` | `0x102c0` | Output, parent |
| Y | `0x10008` | `0x10360` | Parent, output |
| Z | `0x1c008` | `0x10380` | Output, parent |

The parent fields belong to the actual twelve-byte `_parent_pos` object.
`Lower` introduces a load of its Y field before the ADD, and pre-encoding
retains that choice. Follow the output address producer and parent-object
lifetime together; changing the final scheduler is too late.

## Source controls

| Control | Complete owner | Finding |
| --- | --- | --- |
| Add through the recursive call's returned pointer | 315 bytes | Adds a GS cookie and reads parent components through EAX; Y remains reversed |
| Use `D3DXVec3Add(out, out, &parent_pos)` | 289/297 matched | All four complete bodies equal the baseline after field binding |
| Bind the actual output Y reference and write components | 323 bytes | Recovers output-first Y, but adds GS protection and changes initial sum allocation |
| Put those field operations in an inline helper taking the parent by reference | 319 bytes | Recovers output-first Y, but retains GS protection |
| Pass that helper's parent by value | 319 bytes | All four complete bodies equal the reference-helper control |

All controls are restored, and all three previous source-owner passes survive.
The observed GS controls load `__security_cookie` and call
`__security_check_cookie`; these are not padding differences. The reason the
parent object's protection classification changes has not been traced. A
retained source change must recover the Y address identity while preserving
the original frame and complete 297-byte owner.

Evidence is under `.analysis/world-position-input/`. `canonical-control.json`
binds the observed image to the baseline. `parent-canonical.jsonl`,
`parent-add-keys.json` and `phases.txt` retain the compiler records.
`sdk-control.json` and `helper-value-control.json` prove the two neutral
controls. Each trial has a source snapshot, image, map, PDB and strict report;
`final-restored.json` verifies the restored source.
