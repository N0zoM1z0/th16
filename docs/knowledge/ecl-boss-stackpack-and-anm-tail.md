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

## ANM front-helper layout experiments

The explicit `create_vm_front_prepare` plus `anm_play_finish` shared-label
experiment from `edb6595` was re-evaluated against the linked candidate and is
**not retained**. It moved the shared tail after both case bodies instead of
preserving the original layout, reduced the complete candidate owner to
**21,376 bytes**, and changed the prologue allocation to `sub esp, 0x440`.
Its candidate EH action/handler used frame displacements `EBP-0x428` and
`EBP-0x44c`, which fail the independently reviewed ECL EH profile. The main
switch/table/map begins at candidate offsets `0x4de8` / `0x50a0`, rather than
the original `0x4e08` / `0x50c0`; **666 of 702 opcode indices** consequently
resolve to different candidate offsets.

The earlier complete `create_vm_front_at` helper source from `6ecf1ce` is
restored as the current game-source baseline. Its focused build establishes:

- Candidate function owner: **21,408 bytes**, matching the independent target
  extent exactly
- Candidate code/table/map offsets: `0x4e08` / `0x50c0`, matching the target
  suffix starts
- Candidate frame allocation: `0x450` (the original allocates `0x478`)
- The reviewed candidate EH cleanup and double-cookie profile passes
- **184 of 702 opcode indices** still have different case-entry offsets,
  spanning **152 of 174** target table slots
- `ANM_PLAY` (opcode 307) has the exact target case-entry offset

A separate `create_vm_front_inline_at` wrapper trial from `3f8c5d9` was also
measured: it produced a **21,392-byte** candidate and 665 differing opcode
indices, so it is not preferred over the restored 21,408-byte baseline.

The remaining offset differences are not one global table adjustment. They
form distinct compiler-layout clusters: several movement groups are 18–35
bytes late, `ET_CLEAR` / `ET_CANCEL2` / `ET_CLEAR2` are 72 bytes early, and
`HITBOX_RECT` (opcode 712) is 163 bytes late. These are source/codegen
problems, not table data to rewrite.

## Next investigation

Keep the focus on this owner. The current baseline has the correct complete
function extent and passes the candidate EH profile, but the body is not exact.
Start with the largest isolated table outlier, `HITBOX_RECT` (opcode 712,
`+163` bytes), and compare its source block, target/candidate CFG and neighboring
case boundaries. Then work through one offset cluster at a time. Preserve each
experiment and rebuild only the affected candidate graph.


## 2026-12-07 — corrected ECL boss frame and laser base checkpoint

The committed `fedca33` source is not exact. Its focused incremental audit is
in `.analysis/ecl-boss-focus/stack-lifetimes-20261207/restored-head-audit.json`:
21,396-byte candidate PDB contribution against the 21,408-byte target, with
`sub esp,0x4d0` instead of `0x478`. The candidate Fog cleanup pointer is at
`EBP-0x470` and the EH handler reads `[edx-0x4dc]`; the original uses
`EBP-0x420` and `[edx-0x484]`.

The corresponding C2 StackPack trace is
`.analysis/ecl-boss-focus/stack-lifetimes-20261207/restored-head-c2/events.jsonl`.
It places the 0x378-byte `_scratch` union at `EBP-0x414`; `_sky` is at
`EBP-0x4dc`, `_et_offset_rad` at `EBP-0x9c`, and `_dest` at `EBP-0x90`.
The original line/curve/infinite/beam bases are `EBP-0x3e8`, `EBP-0x3e8`,
`EBP-0x408`, and `EBP-0x3e4`. The union's tail views are therefore all 12
bytes too low. Ghidra decompilation of `FUN_00411860` confirms the infinite
record initialization: zero `0x378` bytes and write `8.0f` at offset `0x2c`.

This narrows the remaining storage problem: preserve the typed union and its
natural record views, but recover the original absolute base and Fog cleanup
slot through source lifetimes and StackPack coloring. The earlier statement
that this owner had passed exact audit was incorrect and is superseded by this
checkpoint. The four-address-taken-local control remains rejected because
C2's `ComputeLiveOnDef` makes the four records a clique and grows the frame to
`0xe54`.
