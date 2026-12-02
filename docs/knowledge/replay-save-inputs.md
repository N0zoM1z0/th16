# Replay save input lifetimes

`ReplayManager::save` (`0x448400`) now builds to 2,052 bytes against the
2,061-byte target, up from 2,020. It remains incomplete. The retained change
reloads the stage snapshot before each counter update and reads the chunk
through `node->entry` again for the data-size calculation.

The target loads a snapshot pointer inside the chunk loop for both
`data_size` and `num_frames`, at `+0x1c1` and `+0x1f5`. The preceding source
keeps the outer loop's snapshot pointer for both writes. Re-reading the owning
slot alone gives 2,036 bytes, but still reuses the earlier input-byte count
and exchanges the receiver and counter registers.

Reading the chunk afresh in the `data_size` expression restores the target's
second signed division by six. It also recovers EBX's initial zero, ESI's replay
receiver and the original stack homes. The chunk pointer itself is still
shared in the emitted code, which nevertheless repeats the arithmetic: a
fresh source read matters even when it adds no final pointer load. Reusing
the actual `gamestate` local for both fresh reads gives the same diagnostic
result as separate casts and keeps the source readable.

Three areas remain in the 2,052-byte body:

- Snapshot-load scheduling at `+0x1b3..+0x207` differs.
- The output-buffer LEAs at `+0x2e9` and `+0x37c` exchange base and index.
- Header writes at `+0x428..+0x445` cache the receiver and compressed size.
  The target performs two more header-pointer loads and one compressed-size
  field load, accounting for the nine-byte extent deficit.

Restoring those header reads directly produces 2,069 bytes. That version
recovers the header sequence but changes stack packing and caches CloseHandle
in EDI around the first file writes. Reassigning a real header local before
each write, or extracting the writes into an inline helper, leaves the same
result. These controls are restored. Follow the header reads together with
the file-write output homes and import promotion; the header sequence cannot
be assessed in isolation from the rest of this owner.

Moving `num_stages = 0` to entry gives 2,052 bytes with the wrong prefix and
registers. Typed `RpyFrameInput` pointer differences leave the snapshot-only
control at 2,036 bytes with shared arithmetic. An unsigned output offset
leaves the retained 2,052-byte diagnostic unchanged. Those controls are
restored too.

Source snapshots, incremental build logs, disassembly and strict reports use
the `.analysis/replay-save-*` prefixes. `count-baseline.json` checks all 24
ReplayManager translation-unit owners and both direct save callers; it has
22 preceding passes. The other open owners are recording tick, PauseMenu's
open tick and the title replay-save screen.

`.analysis/replay-save-final.json` binds the formatted source. Its 73-owner
scope adds the restored ASCII and PosVel/motion checks and both LZSS guards.
All 62 preceding passes survive, including decompression; every other owner's
verdict, extent and match count is preserved. Save remains incomplete at
2,052 bytes. All builds use the retained incremental graph.
