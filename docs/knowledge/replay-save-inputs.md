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

`.analysis/replay-save-final.json` records the preceding counter-input
checkpoint. Its 73-owner scope adds the restored ASCII and PosVel/motion
checks and both LZSS guards.
All 62 preceding passes survive, including decompression; every other owner's
verdict, extent and match count is preserved. Save remains incomplete at
2,052 bytes. All builds use the retained incremental graph.

## Header reads change the competing allocator priorities

Two successful read-only v141 observations bind the 2,052-byte baseline and
the 2,069-byte header-reload control. Each reproduces its ordinary raw `.text`,
PE relocations and `.rdata` except debug timestamps and the CodeView identity.
Complete PDB owners agree for 26 baseline functions and 28 reload functions,
including the two added LZSS guards. Four entry/return walks complete in each
case. Evidence is under `.analysis/replay-c2-baseline/` and
`.analysis/replay-c2-reloaded/`, with calibration in `control.json`.

`Globregs` creates fifteen preload markers in each variant, including the
CloseHandle candidate. The following priorities and physical assignments are
recorded inside NColor:

| Value | Cached-header baseline | Header reloads |
| --- | ---: | ---: |
| `compressed_size` | 1,406 | 1,174 |
| CloseHandle import value | 1,204; EAX | 1,188; EDI |

The reload control removes the compressed-size value's use in the
`user_offset` calculation. Its priority falls below the competing import by
14. The encoded control caches CloseHandle in EDI around the first file
writes and moves the compressed size to a stack home. This connects the
header and I/O differences to an observed allocation decision. Follow the
real compressed-length uses and value merges when choosing the next source
control; declaration order alone does not explain this priority gap.

A broader cost-sampling attempt reaches all four owner walks but exceeds
the launcher's 240-second limit before the diagnostic link finishes. Those
partial files remain in `replay-c2-reloaded/costs-timeout/`. The successful
pair records phase boundaries, candidate priorities and actual assignments;
the reload launch has a 480-second limit.

The following source controls are restored:

| Control | Save extent | Finding |
| --- | ---: | --- |
| Snapshot the addressable compression output into a signed or unsigned scalar | 2,069 | Header-reload layout remains |
| Signed byte-count parameter in the write helper | 2,069 | No recovered layout |
| Ordinary inline write helper | 2,069 | Fully inlined, same unresolved layout |
| One FileSystem write implementation shared by Replay, Scorefile and screenshots | 2,069 | All 85 scoped verdicts, extents and match counts unchanged; 79 preceding passes preserved |
| Integer output-buffer addresses in all three copies, without header reloads | 2,052 | Both SIB exchanges remain |

The shared-writer experiment is retained under
`.analysis/replay-shared-stream/`; the narrower controls use
`.analysis/replay-save-size-value*`, `unsigned-size-value*`,
`signed-write-size*`, `ordinary-write-inline*` and `integer-address*`.
A bounded C2 locating dump, `replay-c2-baseline/priority-locating.asm`,
places the per-lifetime loop head at RVA `0x2461ea`. A future cost capture
can enable term probes only for the selected lifetime there, instead of
stopping on every variable's terms.

## Use the existing close routine

Calling `file_close()` at the end of save fully inlines its existing
implementation and permits removal of the private forced-inline copy.
`.analysis/replay-save-shared-close-native-control.json` verifies identical
raw `.text`, relocations and `.rdata` except debug identity against the
2,052-byte checkpoint. The 2,069-byte global-close control also inlines the
routine without changing the unresolved layout; it is restored.

The final `.analysis/replay-save-shared-close-final.json` compares 85 owners:
the four I/O/Replay translation units, both direct save callers and the two
LZSS guards. All 79 preceding passes survive, including the 46-byte
`file_close` owner. Other verdicts, extents and match counts are preserved;
save returns to its retained 2,052-byte incomplete result. This simplifies
the source without closing another exact owner.

## Separate pointer reads from the size read

Re-reading the header pointer after writing `size` grows the candidate to
2,055 bytes. Reading it separately for all three writes, while still using
the local compressed size for `user_offset`, gives 2,058. In that control,
EDI still holds the compressed size. The offset calculation is an early
LEA instead of the target's field load followed by an add. Re-reading that
field restores the header sequence but again gives 2,069 bytes, with the
CloseHandle preload and different write homes. Wrapping the first two file
writes, passing the size by reference, or reusing the size variable for the
later USER writes does not change that extent.

These are restored controls, not new exact results. Sources and native
listings are under `.analysis/replay-save-write-focus/`; the
`header-three-pointer-reads` and `reload-paired-file-write` reports can be
recovered from the later report archive in [ARTIFACTS.md](../ARTIFACTS.md).
The current handoff report puts save back at 2,052 bytes with its pre-trial
code and relocations.
