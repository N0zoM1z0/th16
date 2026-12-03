# Vertex drawing device and vtable allocation

The 2026-11-30 focused baseline leaves two complete ANM drawing owners open:
`draw_vertex_strip` (`0x4681f0`, 316/339 bytes matched) and `draw_vertex_fan`
(`0x468350`, 309/313). Both use ESI for the Direct3D device and EDI for its
vtable around SetTexture; the target uses EDI and ESI. Strip additionally
loads the device before the texture-index shift instead of after it. Fan's
old TODO about its `this` register was stale: the current candidate already
uses EDI with the target's stack copy.

A read-only v141 C2 link follows both owners through PreLower, Lower, NColor
and pre-encoding. NColor assigns strip's device and vtable lifetimes equal
priority 134, and fan's equal priority 105. In both observed pairs the device
lifetime precedes the vtable lifetime in the priority comparator's address
tie-break, receiving ESI before the vtable receives EDI. The register
difference is present at NColor return, before final scheduling. This
explains the current allocation, but does not identify the original source
property that selects the opposite pair.

The diagnostic link reproduces all 22 complete `AnmRender.cpp` owners,
including their PDB extents, exhaustive linked fields and internal switch
destinations. All sixteen phase walks terminate without truncation.
`.analysis/anm-device-inputs/allocation-control.json` binds the retained
normal and diagnostic images; `allocation.jsonl` retains the phase and
allocation records. `texture-lifetimes.json` selects the relevant tied
comparisons and physical assignments. The private control script preserves
every byte outside verified fields and re-encodes each verified field at its
normal destination; it does not mask arbitrary addresses.

The following natural source controls failed to close either owner:

| Control | Complete result |
| --- | --- |
| Name the selected ANM and texture pointer | Same 316/339 and 309/313 mismatches |
| Name the selected ANM and device receiver | Same mismatches |
| Bind through cached last_texture_id with a u8 entry cast, as adjacent drawing code does | 341/339 and 315/313 bytes; extra byte-field read |
| Read cached last_texture_id through an integer mask | Same baseline mismatches |
| Name the sprite receiver and read its texture ID in the changed-texture branch | Same baseline mismatches |

The latter three reports also compare the known `draw_vm` and curve-laser
drawing callers, preserving all 21 preceding passes in that 24-owner scope.
Source snapshots, reports, build logs, complete baseline/target dumps and
diagnostic differences remain under the same ignored directory. All
functional controls are restored; only the stale TODO is corrected.
Follow creation and coalescing of the device and vtable lifetimes inside
NColor before repeating these field-read forms. These findings add no exact
owner or Factory acceptance.

## Fan lifetime numbering (2026-12-02)

The new read-only observation in `.analysis/render-device-life/` follows the
fan through lowering, lifetime numbering, allocation and encoding. Its
`control.json` verifies the entire ordinary `.text`, PE relocations, `.rdata`
outside explicit debug identity fields, and all 24 complete AnmRender and
known caller owners. All ten tuple walks terminate below the 2,400-row limit.
The older `anm-device-inputs` packet cited above is absent and is not in the
December 2 evidence archive; the new packet supplies current fan evidence.

`NColInitializeSyms` (C2 RVA `0x23fb8f`) assigns the promoted device read
`g_Supervisor$2` ordinal 15 and its anonymous vtable ordinal 16. The corresponding
lifetimes occupy adjacent 0x5c-byte array entries. Neither is passed to the
one observed `NColCombineLifetimes` call; that merge concerns another pair.
The ordering therefore precedes that lifetime merge.

Both candidates enter group 2 at priority 105. Their initial tuple intervals
are 45–57 and 46–58: each spans twelve positions in the 117-tuple function.
The single-block priority formula in `NColPrioritizeCandidates` gives
`117 - 12 = 105`. The group list initially holds the vtable before the device.
`NColMdAdjustPriority` leaves it unchanged, then `NColSortAndOrderLists` reverses
the pair through its equal-priority lifetime-address comparison. Device gets
ESI, then vtable gets EDI. Later processing extends the vtable endpoint to 59;
that later endpoint does not explain the earlier priority. `pair-summary.json`
and the complete snapshots retain these distinctions.

Further natural-source controls are restored:

| Fan source control | Complete result |
| --- | --- |
| Invoke SetTexture through its C++ member-function pointer | 297-byte owner; additional unresolved call target |
| Inline wrapper receiving the device and texture pointer | Same 309/313 mismatch |
| Inline wrapper receiving the D3D image record | Same 309/313 mismatch |
| Read the device immediately before the changed-texture condition | 313 bytes, 23 matching; different frame and receiver allocation |
| Read the device inside that branch, before writing last_texture_id | 313 bytes, 287 matching; recovers EDI/ESI but loads the device too early and changes the cache-store receiver |
| Read device, then texture pointer in separate statements after the cache write | Same 309/313 mismatch |
| Perform the cache assignment in the texture argument's ANM index | Same 309/313 mismatch |

The member-pointer trial compares 23 owners; the others compare all 24, adding
the curve-laser drawing caller at `0x438750`. Every result outside the fan
is unchanged. Reports, source snapshots and incremental logs use the
`.analysis/render-fan-` prefixes. The final restored comparison is
`.analysis/render-device-final.json`: 21 exact and three mismatches, with the
fan still matching 309 of 313 bytes.

Moving the device read before the cache write changes the allocation in the
needed direction but fails the complete owner. The remaining source question
is how virtual-call expansion and earlier optimization can shorten the vtable
interval while preserving the target's cache-store and device-load order.
Naming both inputs alone does not preserve such a separation.

## Screen-copy receiver

`copy_screen_to_sprite` (`0x440cd0`) owns 121 candidate bytes against 119 in
the target. Calling `get_vm_with_id` on the member receiver and clearing the
local ID explicitly removes the frame slot but keeps the candidate's EBX
manager, leaving a 118-byte owner. The target keeps the frame slot and uses
EDI for the manager. Naming the source ANM slot and sprite reference with
the existing lookup helper leaves the complete 121-byte result unchanged.
Both trials are restored. The 29-owner reports under
`.analysis/screen-copy-receiver/` preserve all 25 passes and the other owner
results. The restored build has the same source input identity as baseline.
