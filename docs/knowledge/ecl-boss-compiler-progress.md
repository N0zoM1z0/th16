# ECL boss compiler progress

Target: `EnemyData::ecl_run_over_300` at TH16 `0x41dcb0`.

This note records the current function-focused reconstruction state. A successful incremental build is not an exactness claim; the independent function audit remains authoritative.

## Current verified baseline

- Target and candidate function extent: `0x53a0` (21,408 bytes).
- Candidate main dispatch table and opcode remap locations: `+0x4e08` and `+0x50c0`, matching the reviewed target layout.
- The 702-byte opcode remap itself is byte-identical. The remaining mismatch is in resolved case destinations: 171 of 702 opcode entries resolve to a different code offset, and 143 of 174 case-table slots differ.
- 23 of 174 case bodies have a different length. The `ecl-boss-cleanup-v1` EH review passes, including the Fog cleanup / double-cookie checks.
- The candidate frame allocation is still `0x450` versus the target's `0x478`; this is not by itself an exactness failure, but remains a useful stack-layout clue.

## Compiler findings retained

### `MOVE_SPEED_TIME`

The target tests interpolation mode before reloading the speed local. The non-volatile candidate allowed C2 to hoist the speed load before the mode branch and selected a different XMM live range.

Declaring the case-local as `volatile f32 speed` while retaining the original sentinel ternaries forces the read to occur at the branch use site. The resulting `MOVE_SPEED_TIME` body is exactly 283 bytes, matching the target. An explicit `if/else` rewrite without the volatile local did not reproduce this ordering; changing the sentinel literal from double to float also changed `comisd` into `comiss` and was rejected.

### `LASER_BEAM_FLAG`

The target compares the object's vptr against `LaserInfiniteInf`'s vtable before making the virtual call. A `kind` field comparison generates a different `[object+0x14]` test; `typeid` introduces an RTTI helper call. The current source uses a symbolic alias to the linker vtable symbol and emits the observed vptr comparison. The candidate vtable address is relocated by the linker, so it must not be hard-coded to the target address.

### Laser origin setup

The beam path copies the `BulletEx` array before reading the origin flag. This order is distinct from the other laser creation paths and should not be generalized into one helper with a single fixed evaluation order. The current candidate beam case is still four bytes longer than the target, so this path is not exact yet.

### Remaining case-layout differences

- `DIFF_F`: one 26-byte branch is outlined elsewhere in the function; it is present, not missing padding.
- `SPELL`: 15-byte body-length difference remains, mostly involving register allocation and loop alignment.
- `LASER_ST_ON`: candidate body is eight bytes longer.
- `LASER_BEAM_ON`: candidate body is four bytes longer.
- `ANM_PLAY`: candidate body remains nine bytes longer. A trial using the alternate inline creator reduced the whole function to `0x53a0 - 0x1c` and failed the EH owner check; the helper-based path was restored.
- `HITBOX_RECT`: source case order was moved next to `ET_CANCEL`; its resolved entry is now within one byte of the target.

## Rejected experiments

- Four independent function-scope laser parameter objects expanded the stack frame dramatically and broke the original EH layout. Keep the shared scratch storage; do not use padding or assembly to simulate the missing frame size.
- Adding an explicit `DIFFICULTY_EXTRA` arm to `DIFF_F` alone did not fix its outlined branch and made the function four bytes too large.
- Making the `SPELL` name-length local volatile changed the loop register allocation in the wrong direction.
- The broad ANM common-tail rewrite changed the EH cleanup layout and was reverted. Keep ANM experiments isolated from laser and movement cases.

## Next focus

Continue with one case inside `ecl_run_over_300` at a time. The next unresolved complex areas are `SPELL` loop register allocation and the remaining laser initialization case bodies. Re-run only the touched function's incremental build and focused audit; do not run a full cold replay for these edits.
