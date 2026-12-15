# Extra-drop offset operands

The 2026-11-30 incremental baseline for `EnemyDrop::eject_extra_drops`
(`0x41d700`, `src/Enemy.cpp`) matches 497 of its complete 500 bytes. Its
linked fields pass. The three differences are at `+0x8a`, `+0xa6` and
`+0xab`: the target loads origin X into XMM0 and computes the scaled X
in XMM1; the candidate exchanges those roles before `addss xmm0, xmm1`.
The Y product, stack frame and remaining body agree.

The current source captures origin X and reads the distance through a
volatile cast. Removing the cast, with either multiplication operand order,
keeps the 500-byte extent but matches only 455 bytes: the load schedule also
changes. This is not a register-only repair. A copied origin and constructed
3D offset, memberwise offset followed by SDK vector addition, references to
the origin/offset X fields, and a scaled 2D offset all fail the complete
extent comparison. These controls were restored.

Private inputs and results are in `.analysis/enemy-drop/`: `baseline.cpp`,
`baseline.json`, the two variant specifications and their logs. The logs'
instruction scores are diagnostics, not bounded owner comparisons. The
baseline and each trial were built incrementally; no broad audit was needed.

Follow the actual origin-X and scaled-X values through canonicalization and
allocation before changing their source shapes again. The target's early
origin read and the final ADD operand roles must be recovered together;
retaining a volatile cast solely for the first property has not closed the
owner. Factory acceptance is unchanged.

## Native allocation and origin capture (2026-12-01)

The read-only link in `.analysis/enemy-drop-input/allocation/` reproduces all
68 complete Interp/Enemy owner bodies, PDB contributions, linked-field
inventories and PE relocation footprints. It finishes normally and records
six complete GlobalRegAlloc, NColor and PreEncode walks.

NColor gives scaled X (`_offset$1$sroa$225$1`) priority 203 and XMM0,
origin X (`_center_x$1`) priority 199 and XMM1, and scaled Y priority 198
and XMM2. These are not tied candidates. All three take the single-block
priority path: their observed common base is 208, minus the last-minus-first
point spans of 5, 9 and 10. The span calculation and store are visible at
C2 RVAs `0x24621d` through `0x24622b`; the common base's upstream meaning
remains unresolved. The ADD already has scaled X first at NColor return,
with its result coalesced into that value.

Moving the origin capture between the two products reproduces the complete
500-byte baseline after independent strict field binding. Moving it after
both products recovers origin XMM0 and scaled-X XMM1 but delays the origin
load, leaving only 463/500 bytes matched. A scalar addition helper and
updating `center_x` before assigning the result each remain 497/500. All
four controls preserve the 61 earlier local passes in the 68-owner scope.
Their snapshots, incremental build logs and complete focused reports are
under `.analysis/enemy-drop-input/`.

A later origin-vector control reads its X early and Y/Z at their original
uses, but still matches 497/500 with the same three differing offsets.
Constructing actual XY input points and adding them as vectors expands the
owner to 537 bytes. Both controls retain all 61 earlier passes and are
restored. The remaining question is which real input or result definition
changes ADD coalescing while preserving the early origin read.


## Additional source-shape controls (2026-12-15)

The restored 500-byte baseline remains 497/500. Its three-byte difference is
still the origin-X/scaled-X register exchange: the target uses XMM0 for origin
X and XMM1 for the horizontal product; the candidate uses XMM1 for origin X
and XMM0 for the product. The vertical product remains in XMM2.

Additional incremental controls reverse the horizontal multiplication
operands, reverse the X/Y offset assignment order, use direct position-field
expressions, replace the `Float3` offset with `Float2`, use scalar horizontal
and vertical offset locals, construct the offset vector in one expression,
make origin X `const`/`register`/volatile, and mix a direct horizontal write
with a separate vertical offset. None improves on 497/500; several preserve
the 500-byte extent but worsen the instruction match. All controls are
restored. Keep the original captured-origin plus volatile-distance source
shape until a new value-lifetime observation explains the XMM0/XMM1 exchange.
