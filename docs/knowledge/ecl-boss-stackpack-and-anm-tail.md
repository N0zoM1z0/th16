# ECL boss stack packing and shared ANM front tail

This note records compiler and linked-owner evidence for
`EnemyData::ecl_run_over_300` (`0x0041DCB0`). It is an active reconstruction
record, not an exactness claim.

## Laser scratch: branch-local objects do not stack-pack

A controlled branch-local source variant declared separate `LaserBeamInner`,
`LaserLineInner`, `LaserCurveInner`, and `LaserInfiniteInner` objects in their
respective switch arms. MSVC 14.10 C2 assigned symbol IDs 196–199, with sizes
`0x354`, `0x358`, `0x358`, and `0x378`. After `ComputeLocalLiveness`, the first
four interference bitvectors were empty. After `ComputeLiveOnDef`, each of
those first four vectors contained 45 IDs, including all four laser symbols.
`ColorStackElements` therefore saw a four-node clique; the objects could not
share stack storage. The resulting EH funclet referenced frame locations
`EBP-0xE30` and `EBP-0xE60`, rather than the reviewed original frame slots.

The branch-local variant is preserved under
`.analysis/ecl-boss-focus/stackpack-current/failed-separate-locals.cpp` and
`.analysis/ecl-boss-focus/stackpack-current/laser-case402-fieldwise-unverified.cpp`.
Do not reintroduce four independent address-taken locals without changing the
observed liveness graph.

The retained `EclScratchStorage` union gives C2 one `_scratch` stack symbol and
avoids that clique. This is the current natural-C++ storage model; it does not
by itself reproduce the original frame layout.

## ANM_PLAY_POS / ANM_PLAY common tail

The target disassembly has `ANM_PLAY_POS` (`opcode 338`) flow into a common
`AnmVm::run` / front-insert / track tail. `ANM_PLAY` (`opcode 307`) jumps back
to that same tail. The source previously called a complete front-VM helper in
both arms, causing duplicated tails and an incorrect frame allocation.

The retained source now uses a prepare-only helper for those two cases and an
explicit shared C++ label for the run/insert/track tail. The `ANM_PLAY_ROTATE`
case retains its separate complete helper. This restores the candidate's
`sub esp, 0x478` frame allocation, matching the target, and the reviewed EH
profile passes. Focused case instruction counts are:

| Case | Target | Candidate |
| --- | ---: | ---: |
| `ANM_PLAY` (307) | 39 | 39 |
| `ANM_PLAY_POS` (338) | 67 | 65 |
| `ANM_PLAY_ROTATE` (315) | 70 | 70 |
| following ANM case (339) | 38 | 38 |

The complete candidate owner is still 21,424 bytes against the independent
21,408-byte target boundary. The strict local audit therefore remains
incomplete; the main switch table also still has 150 of 174 case-entry offsets
different. The candidate remap/table suffix begins 16 bytes later than the
target suffix. No exact credit or Factory acceptance is claimed.

## Next investigation

Keep the focus on this owner. The ANM common tail and frame are now grounded;
next isolate one laser setup case at a time, starting with `LASER_ON` (402),
using its target/candidate instruction sequence and C2 symbol/liveness data.
Preserve each experiment and rebuild only the affected candidate graph.
