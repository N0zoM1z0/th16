# ASCII position updates and character reads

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

The fresh `.analysis/ascii-tick-input-baseline.json` compares all nineteen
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
