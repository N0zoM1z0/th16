# LZSS bit-result lifetime

`lzss_decompress` (`0x457f00`) passes its complete 469-byte owner and four
linked fields in the local strict comparison. The retained source uses one
`u32 bits` accumulator for the token flag and all three bit-reading loops.
It writes literal bytes from that accumulator and copies completed position
and length values into their separate locals. TH10's reconstructed
`DecompressData` supplied the common-accumulator lead.

The preceding 517-byte candidate accumulates directly into `c`,
`match_position` and `match_length`. Its `0x24`-byte frame and spilled loop
values differ from the target. The common accumulator recovers the target's
`0x20`-byte frame, EDI result, ESI bit weight, ECX input cursor and EDX byte
cache. It also recovers the window/output store order and the complete extent.

The first common-result control matches 460/469 bytes. Only initialization of
the four-bit length loop differs at `+0x134..+0x13f`: the candidate clears EDI
before copying the cursor, then derives eight with `lea esi, [edi+8]` and adds
a two-byte NOP. Set each loop's weight before clearing `bits`, then use a
`while` loop with the weight shift at its end. This restores the target's
`mov eax, ecx`, `xor edi, edi` and immediate `mov esi, 8` sequence. The loop
still advances the byte mask before shifting the weight.

Narrower loop-variable scopes leave the 517-byte baseline unchanged. A shared
inline bit reader taking state by reference produces 533 bytes despite a
smaller frame. A local reader object with the same real state also produces
533 bytes: both spill bit results and weights. Those controls are restored.
The observed fetch-before-length-check behavior is preserved throughout.

Evidence uses the `.analysis/lzss-*` prefixes: `input-baseline`, `loop-scopes`,
`bit-reader`, `reader-object`, `shared-result` and `weight-first` retain the
sources, incremental build logs, diagnostic disassembly and strict results.
`weight-first.json` first records the complete owner pass.

`.analysis/lzss-final.json` binds the final source after removing the obsolete
allocation TODO. It compares all eight LZSS owners and six archive, scorefile
and replay callers: all 12 preceding passes remain exact, and decompression
adds the thirteenth. `ReplayManager::save` remains incomplete at 2,020 bytes.
The full baseline is not replayed.
