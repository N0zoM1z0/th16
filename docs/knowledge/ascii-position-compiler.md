# ASCII drawing and string compaction

`AsciiInf::draw_string` (`0x408650`) has a 2,128-byte target owner. The retained
source reduces the candidate from 2,220 to 2,204 bytes; it still fails the
complete extent comparison.

Reading the current character through `*p` rather than a cached `char` restores
the target's ECX receiver and 0x18-byte local frame. The alphabet checks use
unsigned byte comparisons, matching the target's separate lower and upper
tests. This change alone produces 2,232 bytes, so it is not an extent closure.

Passing coordinate deltas to a local inline `ascii_add_offset` helper preserves
the multiply by negative two followed by addition when undoing the shadow
offset. Direct `pos += scale * -2.0f` is folded to multiplication by positive
two and subtraction. Applying the helper consistently to coordinate updates
reduces the complete candidate to 2,204 bytes. Scale setup, sprite-dimension
address reuse, other arithmetic scheduling and register allocation remain open.

The negative-two literal has a fixed target witness: `mulss` at `0x408ddd`
reads four bytes at `0x494730`, with payload `00 00 00 c0`. The second shadow
coordinate uses the same literal. `config/linkage-bindings.csv` binds the
candidate's typed `__real@c0000000` public to that storage using the existing
literal checks. There were no bound consumers of this symbol in the preceding
full scan. The binding does not permit a different payload or instruction.

Inline scale and sprite-size setters do not close the owner; the scale setter
introduces another SSE load instead of the target's integer load. Those setters
are restored. A helper used only for the shadow reversal and vertical end
alignment retains the original 2,220-byte extent; all-coordinate use is smaller.
Reports, source controls and disassembly are under `.analysis/ascii-draw-*`.
The final affected comparison is `.analysis/reconstruction-focused.json`.
All seventeen preceding ASCII passes survive. The restored Stage/menu controls
and Player work bring the affected scope to 107 owners, preserving all ninety
preceding passes. Existing reviewed-linkage positive and wrong-witness controls
also pass with the new literal row.

## Tick cursor inputs

The earlier `.analysis/ascii-tick-input-baseline.json` compares all nineteen
ASCII owners: seventeen pass, while `draw_string` and the 119-byte `tick`
remain incomplete. The target tick owns 120 bytes and keeps its index in EAX
and timer cursor in EDX; the candidate exchanges those registers. Both now
save ESI below the initial loop guard.

Replacing the independent timer cursor with `src->remaining_time` reduces
the owner to 104 bytes. It combines the two source cursors, removes the saved
string-pointer home, and derives the copy source from the timer cursor only
when needed. The target retains both cursors. All seventeen preceding passes
survive; the control is restored. Source, build log, disassembly and strict
report use the `.analysis/ascii-tick-field-cursor` prefix.

## Register promotion in compaction

The preceding 119-byte `AsciiInf::tick` owner (`0x408fb0`) already saves ESI
after its initial guard. Its index occupies EDX and independent timer cursor
occupies EAX. The target exchanges them. Adding the record stride, `0x138`,
to EAX uses a five-byte accumulator instruction; the EDX form uses six bytes.
That accounts for the complete extent difference. The source TODO's older
ESI statement was incorrect and is corrected without changing native code.

Both read-only links, `.analysis/ascii-color-phases/` and
`.analysis/ascii-color-order1/`, reproduce complete ordinary text,
relocations, rdata outside debug identity and all 130 selected PDB owners.
All eight phase walks in each link terminate. The scope contains all nineteen
ASCII owners and the 111 restored sound/caller owners.

`NColPrioritizeCandidates` (`0x2460c5`) assigns priority 841 to both
`_i$1` and `_remaining_time$1`, initially in group 3. Before the machine
adjustment, that group's linked list is source cursor, timer cursor,
destination cursor, retained count, index, receiver. Their priorities are
533, 841, 637, 807, 841 and 443, respectively. Group 2 starts empty.

`NColMdAdjustPriority` (`0x2465c1`) scans group 3 with a strict greater-than
maximum test. The timer becomes the first 841-point candidate; the equally
ranked index cannot replace it. The selected timer moves to group 2.
`NColSortAndOrderLists` (`0x24652e`) sorts within each group and concatenates
groups in order, so the timer now precedes the index. Actual register-choice
returns give the timer EAX and the index EDX. The baseline's index lifetime
has an earlier address than the timer lifetime, but their final groups differ;
the ordinary same-group address tie-break therefore does not resolve this pair.
The compiler routines are decompiled in `priority.c` and `sort.c` beside the
observations.

Current complete source controls:

| Control | Tick owner | Observation |
| --- | ---: | --- |
| Explicit `memcpy` for the record copy | 119 bytes | Complete raw text unchanged |
| Array indices for all record accesses | 104 bytes | Different extent |
| Declare the timer pointer before the index, keep initialization inside guard | 119 bytes | Complete raw text unchanged |
| Initialize both cursors before the index | 120 bytes, 85 matching | Desired registers; different prefix |
| Initialize the index inside the nonempty branch after the timer cursor | 120 bytes, 90 matching | Desired registers; different prefix |

Sources, logs and strict reports use `ascii-tick-memcpy`,
`ascii-tick-indexed`, `ascii-tick-declaration-order`,
`ascii-tick-early-cursors` and `ascii-tick-guarded-index` prefixes.

## Matching the source traversal

Keeping the destination and timer cursors but reading the copy source as
`strings[i]` closes the complete 120-byte tick owner. Remove the separate
`src` declaration and increment; the loop still advances its timer cursor
independently. This is distinct from indexing every record access, which
produces 104 bytes. Moving declarations alone reproduces the 119-byte baseline.

The ordinary `ascii-tick-indexed-source.json` comparison passes all 120 raw
bytes, with no linked operands, and preserves every other ASCII owner result,
extent and matched-byte count. Its native image, map, PDB and receipt are in
`.analysis/ascii-tick-indexed-source-native/`. The output keeps the target's
EAX index, EDX timer cursor and separate source traversal across the record
copy. The baseline allocator observations above describe the preceding input;
the winning source is established by the complete native comparison.

The final incremental build, after replacing the obsolete TODO, is verified
in `ascii-tick-final.json`: eighteen complete local passes and the unchanged
2,204-byte `draw_string` incomplete owner. Tick again passes all 120 raw bytes.
Complete raw text equals the winning native snapshot, and the three protected
dirty files remain unchanged. Only the nineteen ASCII owners were replayed
for the final source change; the initial receiver/restoration controls also
covered the 111 sound-related owners.
