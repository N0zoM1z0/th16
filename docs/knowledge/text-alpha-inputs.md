# Text alpha inputs

`TextHelper::blur_alpha` (`0x458af0`) has a complete 388-byte target and a
366-byte candidate. The fresh 15-owner TextHelper scope has thirteen local
passes; `bleed_color` and `blur_alpha` remain incomplete. Evidence is under
`.analysis/text-blur-input/`. Factory acceptance remains `not-submitted`.

The target keeps the destination pointer in the dead incoming `rows` slot,
the RGB mask `0xfff` at EBP-0x20, and the allocated copy at EBP-4. It never
uses or saves EBX. The candidate keeps the destination in EBX and saves the
copy in EDI across `memcpy`, retaining another copy in a stack home for
`free`. Its RGB mask is materialized in EDX inside the loop. These differences
affect the complete frame and loop; the missing 22 bytes are not padding.

Four ordinary controls reproduce all fifteen complete baseline bodies,
PDB contributions and object identities, linked-field inventories and PE
relocation footprints:

- Separate 16-bit alpha and RGB input values before the pixel writeback.
- A private helper that allocates and copies the actual source rows and
  returns the copy.
- Write the alpha through the existing `A4R4G4B4::alpha` bitfield.
- Read all eight neighbour alpha values through that bitfield as well.

The corresponding reports, source/native snapshots and `control-*.py` /
`*-control.json` files are retained. All controls are restored.

Reading the actual member fields through `this`, instead of the explicit
global, gives 376 bytes and retains an EBX receiver. It moves the destination
and mask to stack homes, but the receiver-relative field accesses differ from
the target's globals. It also changes the passing `draw_text` owner from
868 to 872 bytes. This is a failed source control, not a neutral alias. Its
complete report is `member-inputs.json`; the raw baseline-equality check
correctly refuses it.

Follow the destination and RGB mask through native allocation and loop
constant hoisting before adding more aliases. The target's absence of EBX
alone does not establish a reserved register or a compiler option.
