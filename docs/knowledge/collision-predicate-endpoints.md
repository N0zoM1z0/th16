# Collision rejection and endpoint inputs

The retained `segments_cross` rejects the second orientation product with an
explicit `if (c3 * c4 > 0) return 0`, then returns one. This recovers the
target's direct COMISS/JA sequence at `collision_segment_intersection +0x1e7`
instead of materializing a Boolean and testing it again. The old negated
expression returned through an integer conversion; changing only the helper's
return type to `bool` narrows the extra test but does not remove it.

The segment owner (`0x403ec0`) shrinks from 870 to 863 bytes against 860.
The rectangle-pair caller (`0x4049c0`) changes from 2,155 to 2,148 bytes
against 2,168; its allocation differences remain. Neither owner passes.
The first segment's delta spills into an argument slot where the target keeps it in a
register; its intercept instead stays in a register where the target spills
it. Ordinary pointer-output and forced-inline reference-output equation
helpers do not recover these lifetimes and are restored.

`line_endpoints` owns the trigonometric calculation and its four scalar
outputs. This boundary recovers X-before-Y input reads and the complete
947-byte extent of `collision_line_rect` (`0x404600`), replacing the 940-byte
candidate. The earlier strict comparison matched 704/947 bytes; the cursor
binding correction below gives 707/947 without changing native code. The first difference
is at `+0x14a`: the target loads the position pointer into ESI before the
trigonometric calls, while the candidate loads it into EAX afterwards.
Start X/Y stack homes and the distance terms also remain different. The
earlier source TODO about the corner rotation loop was stale; the current
prefix agrees up to that first difference.

A read-only position reference and reuse of the scalar rotation helper both
leave the 940-byte endpoint calculation. Ordering the new endpoint helper's
outputs as start/end rather than end/start leaves its 947-byte result and
remaining differences unchanged. Keep the calculation boundary; these
declaration and view controls do not resolve the input homes.

`.analysis/collision-retained.json` compares 152 complete owners: Collision,
the known Player, PlayerShot and Laser consumers, PosVel's shared trigonometric
providers, and four restored Bomb/Effect controls. All 122 preceding local
passes survive; no new complete owner passes. This is local strict evidence,
not Factory acceptance. The iteration reports and source snapshots use
`.analysis/collision-*` prefixes. The retained segment, line and rectangle
locating dumps use `collision-retained-*.diff`.

Two unrelated controls were restored before the retained build. Passing the
Reimu orb frame into a motion helper leaves both complete bomb baselines
unchanged, and a const effect-table input leaves its callback-copy registers
unchanged. Their reports are `bomb-orb-frame-input.json` and
`effect-const-input.json`. For the bomb owners, 959/1,148 and 937/1,145 are
matching-byte counts, not candidate/target extents.

## Endpoint value controls (2026-12-02)

Three further source controls are restored. These measurements precede the
cursor-binding correction below. A returned `Float3` direction, used through
the position vector's addition operator, loads the position pointer into EDI
at function entry and produces 944 bytes. It does not recover the target's
ESI load after corner rotation. Returning a `LineEndpoints` record containing
two `Float2` values retains 947 bytes but matches 679. Letting LTCG choose
whether to inline the existing scalar endpoint helper retains the ordinary
947-byte, 704-match baseline.

All three compare the six Collision owners, 21 PlayerShot owners and seven
PosVel/trigonometric owners. The other 33 results and extents are unchanged.
Sources, disassembly, incremental logs and reports use the
`.analysis/collision-endpoint-{vector,record,auto-inline}` prefixes.

## Edge-array limit identity

The line owner's comparison immediate at `+0x2c0` coincides with candidate
`_IID_IDirectSoundNotify`. Binding it to that unrelated object replays
`0x48b80c`, while the original compares its edge cursor with `0x490eb0`.
The correct identity is the non-dereferenced end of `g_rect_edges`, whose
original base is `0x490e90`. Its complete 32-byte PDB type and original data
both contain the four edge pairs `{0,1}`, `{1,2}`, `{2,3}`, `{3,0}`.

The existing typed-cursor proof now obtains a base-address initializer's
extent directly from its unique matching PDB type. It also supports a forward
exit to the loop's ordinary fallthrough. Every exit path must discard or reset
the old cursor without reading it. The former linear scan stopped at the first
restore and could miss a read on another branch. A direct game call requires
an independently annotated target binding,
one complete same-start candidate owner and the complete original boundary.
Both bodies must preserve the cursor on every return path.

That preservation check supports framed scalar/SSE leaves with explicit
save/restore flow. It rejects nested calls, unknown instructions, stack-address
escapes, writes to the save slot or frame registers, partial-register clobbers
before saving, paths bypassing a save or restore, and use of the incoming cursor
as an implicit argument. Pointer outputs may write
only through unchanged incoming ECX/EDX; the callee's own frame remains private
under the ordinary C/C++ calling contract. Every instruction must decode and
be reachable in the complete body. This is a cursor-preservation proof,
not an exactness claim for the callee: segment intersection remains 863
candidate bytes against 860 original bytes. Both have five checked returns.

The final 35-owner comparison in `.analysis/collision-cursor-final.json` keeps
the 34 related owners and the existing complete fog-drawing guard. It reports
28 exact, three mismatches and four incomplete owners. Only the line owner's
matched-byte count changes, from 704 to 707. Its native body, every other
result and the complete native `.text` remain unchanged. No new owner passes.
The original/candidate table and callee evidence is
`.analysis/collision-cursor-review.json`. A routing scan of 69 absolute CMP
fields in the prior complete-owner report finds no other changed derivation
(`collision-cursor-routing.json`); this scan is not a full Oracle replay.

The pointer-limit suite passes 29 controls, including mutations of both real
callee bodies, missing/duplicate owners and types, unsafe early exits and
save-slot corruption. The 20 strict Oracle and 48 reviewed-linkage controls
also pass. Logs use `.analysis/collision-cursor-*-tests.log`. The fog fixture
now uses its current PDB candidate address rather than the old ledger's link
address; canonical units and historical receipts are unchanged. Continue with
the line position's load placement and the start-coordinate stack homes.


## Planar hit distances (r115)

Commit `93d4162` recovers the two actual planar offsets used to order
intersections in `collision_line_rect`. The final distance calculation
and return sequence now follow the target; the full 947-byte comparison
improves from 707 to 723 matched bytes. The remaining instruction
differences are before the intersection loop, where the original retains
the position pointer across the trigonometric calls. Separate typed
endpoint outputs or a typed direction value shrink the owner to 940
bytes; retain the scalar endpoint interface. The 159-owner incremental
report `collision-retained.json` and final 223-owner report under
`.analysis/gpt-web-20261214-r115/` preserve all other strict outcomes.
