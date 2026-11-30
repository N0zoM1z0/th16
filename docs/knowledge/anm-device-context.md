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
