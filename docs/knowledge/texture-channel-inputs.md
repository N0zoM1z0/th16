# Texture channel writes and neighbor inputs

`AnmManager::convert_texture` (`0x46c0d0`) now passes the complete local strict
comparison: all 2,014 bytes, nine bound fields, the five dispatch targets and
the 30-byte remap. The original 1,822-byte candidate omitted the target's
narrow channel operations and used a different pixel-address dataflow.
`.analysis/texels-final.json` checks the full AnmTexels and AnmLoader
scope: 18 owners, all 13 preceding passes preserved, and this new pass.
Factory acceptance remains `not-submitted`.

## Retained source

Keep the sums as `u32`, then convert each averaged channel to `u8` before
assigning the texel's fields. The target's packed 16-bit formats use low-byte
masks and 16-bit shifts/ORs; assigning the wide sums directly instead lets
MSVC merge them with 32-bit operations. Four opaque neighbors contribute at
most 1,020 per channel. After averaging, or with zero/one neighbor, the
result fits a byte. The conversion therefore preserves the computed color.

All four format loops clear B, G, R and count in that order. The 16-bit
writeback then retains the target's blue value in EBX and its masks in EDX,
rather than exchanging their roles. This also recovers the original API
output-object homes and the `0x50`-byte frame.

The left-neighbor test uses a scoped typed pointer after checking `x != 0`.
This recovers the target's two address values in the 32-bit loop: a saved
pixel pointer and a separate register base for neighboring channels. Writing
every left access as `texel[-1]` instead gives one different induction base,
changes register allocation and starts the next case one byte too early.
With the scoped pointer, all five case offsets agree: `0x61`, `0x1d4`,
`0x3c6`, `0x5b6`, `0x787`.

That form first matched 2,010/2,014 bytes. Only the two loop-state stores at
`+0x1ac` and `+0x1af` were exchanged. Advancing `texel` before `x` in the
for-expression recovers their order and closes the owner. The other format
loops remain exact.

## Rejected controls

- Computing each pixel from a row and column index gives 1,882 bytes; a byte
  row view has the same result. Combining it with byte channel conversion
  gives 2,038 bytes and an oversized frame. Retain the cursor loop.
- Byte conversion alone recovers the 2,014-byte extent but leaves the
  dispatch mapping different. Equal length was not a complete pass.
- Sharing the row/column variables across cases or declaring the API output
  objects earlier leaves the remaining differences unchanged.
- A helper owning the 32-bit pixel operation gives 2,230 bytes and introduces
  stack realignment absent from the target. It is restored.

The private iteration reports, source snapshots and locating dumps use the
`.analysis/texels-*` prefix. `texels-pointer-first.json` is the first complete
pass; `texels-final.json` binds the final formatted source and known
callers. No comparison, ownership or linkage rule changed.
