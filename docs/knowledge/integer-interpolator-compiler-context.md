# Integer vector construction and interpolation

`InterpInt3::step` at `0x464590` interpolates the two RGB triplets in ANM VMs.
Each scaled integer triplet truncates its three floating-point components
before integer addition. Keep those conversion boundaries, including the
separate weighted triplets in the Hermite branch.

The retained memberwise `Int3::operator+` in `src/ZunMath.h` closes this
complete 926-byte owner and all six linked fields. The ordinary incremental
comparison `int3-memberwise-related-strict.json` covers 154 related owners:
135 local passes, 15 incomplete and four mismatches. Only this verdict changes
from the restored baseline; all preceding passes survive. The scope includes
Interp, AnmVmRun, AnmVmEcl and the earlier GUI, caller and ECL control group.
Factory acceptance remains separate and unsubmitted.

## Remaining operand order

The original and baseline candidate both own 926 bytes. Their complete linked
comparison differs only at `+0x368`, the SIB byte of `lea eax, [...]` at
`+0x366`. The target adds the converted Y delta in EDX to the saved initial Y
in EBX as `[edx + ebx]`; the baseline encodes `[ebx + edx]`. This is an address
operand order, not a branch displacement or missing arithmetic.

The guarded `trace-int3-baseline-address-phases.py` observer reproduces all
31 complete Interp and AnmVmRun owners. Its eight linear walks terminate
without hitting their limits. At AddrModes entry, the relevant ADD already
has the initial-Y operand first and the converted-delta operand second. In
this run their symbol IDs are `0x3ea` and `0x45e`. AddrModes turns it into
native LEA opcode `0x12` with those same base/index roles. Lower and PreEncode
retain the operand nodes, which finally receive EBX and EDX. The differing
order is therefore present before register allocation and final encoding.

Evidence under `.analysis/title-compiler/` is
`int3-baseline-address-phases.jsonl`, `int3-baseline-lea-stages.json` and the
`int3-baseline-phases` guarded image/receipt. Pointer values are local to that
observation; follow the ADD from AddrModes entry onward rather than assuming
a reused tuple address has the same identity at earlier passes.

## Result construction

The baseline `Int3::operator+` implementation returned a three-argument
constructor expression. The memberwise implementation instead creates an
integer result and writes X, Y and Z before returning it. This changes
aggregate construction without changing the vector layout, operands,
conversion points or interpolation formula. A private copied-header baseline
preserves the 926-byte owner and its one-byte mismatch. Changing only the
addition implementation passes all 926 bytes and six linked fields in that
diagnostic. Inputs, complete PDB contributions and comparisons are
`int3-operator-context-inputs.json`, `int3-operator-replay-diagnostic.json`
and the `int3-operator-baseline/` and `int3-operator-memberwise/` folders.
The maintained header then receives the same memberwise implementation and
the affected object graph is rebuilt incrementally for the ordinary strict
comparison above. No comparison rule, compiler profile or type layout changes.

Natural changes to the interpolation expression alone did not repair it:

| Source control | Complete candidate | Result |
| --- | ---: | --- |
| Name the scaled integer delta | 926 | Same SIB mismatch |
| Put initial before the scaled delta in addition | 926 | Same SIB mismatch |
| Assign the scaled delta to current, then use `+= initial` | 948 | Incomplete |
| Put the curve call directly inside the vector expression | 927 | Incomplete |

The inline-call control also reads the three differences before the curve
call and changes later allocation. Its guarded eight-phase observation
reproduces all 31 owners (`int3-inline-factor-phases-control.json`). All four
expression controls are restored. Their focused reports are
`int3-named-delta-strict.json`, `int3-initial-first-strict.json`,
`int3-staged-add-strict.json` and `int3-inline-factor-strict.json`.
