# ECL boss sincos helper identity

The original private `enemy_ecl_sincosmul` entry at `0x00426260` is the same
32-byte x87 `fsincos` helper that every other object file keeps
(`ZunAsm.h`). Written with `ZUN_ASM_SINCOSMUL` it is byte-identical under the
`x87-sincos-scale-v1` private profile; the boss's direct call binds to it.
The earlier C++ form (`cos`/`sin` through `__libm_sse2_*_precise`, 73 bytes)
was only a semantic stand-in and did not affect `ecl_run_over_300`.
