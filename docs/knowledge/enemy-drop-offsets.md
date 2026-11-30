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
