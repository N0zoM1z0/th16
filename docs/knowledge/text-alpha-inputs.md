# Text pixel inputs

## Color channels and neighbor pointers

`TextHelper::bleed_color` (`0x458730`) has a 954-byte target. The retained
candidate grows from 816 to 933 bytes and remains incomplete. The fresh
before/after comparisons, `.analysis/text-color-baseline-fresh.json` and
`.analysis/text-color-retained.json`, cover all fifteen TextHelper owners
and preserve all thirteen preceding passes. `blur_alpha` remains 366 bytes
against 388. This work closes no complete owner.

The target narrows each halved A4R4G4B4 channel to a byte before merging it
into the packed pixel. Explicit `(u8)(channel / 2)` assignments recover
the low-byte masks and 16-bit shifts/ORs, as in the texture conversion
routine. Byte conversion alone gives 874 bytes. Keep the sums wide: four
neighbors contribute at most 60 to an A4 channel, and averaging leaves
at most 15 before halving.

Each format now checks `x > 0` before forming a scoped left-neighbor
pointer. The first contributing neighbor assigns R, G, B and count rather
than adding to their zero values. In the 32-bit loop this recovers the
target's separate saved pixel cursor and neighbor-channel induction base
at pixel minus two bytes. Keeping the old R/G/B initialization and
column-first increment with this pointer gives 891 bytes. The retained
version clears B/G/R/count and advances the pixel before the column,
giving 933 bytes.

The remaining gap concerns real allocation and scheduling. The target has
a `0x20`-byte frame and never uses EBX; the candidate has a `0x1c`-byte
frame and retains the blue sum in EBX. The target's A4 pixel cursor and
more of its channel state live in stack homes. Follow those actual
lifetimes before further source changes; the missing bytes are not padding.

Separate declarations inside each format case and a typed A8R8G8B8 pixel
view both retain the 933-byte extent and are restored. Iteration sources,
build logs, locating dumps and focused reports use `.analysis/text-color-*`.

## Alpha blur inputs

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

## Retained destination indexing (2026-12-02)

`blur_alpha` now writes `dst[i + w]` while advancing only the source cursor.
The destination remains based at the original buffer; `i + w` identifies the
same pixel as the former separately advanced pointer. This recovers the
0x24-byte frame, a generated destination cursor in the incoming `rows` slot,
a stack-resident RGB mask and the target's counter/destination/source loop
updates. The owner grows from 366 to 389 bytes against the 388-byte target
and remains incomplete. The mask's stack displacement still differs.

The complete 103-owner comparison in `.analysis/text-blur-final.json`
contains all TextHelper and AnmText owners, the four text callers and all
81 Laser owners restored after the curve-state controls. It preserves all
86 preceding passes; only blur's extent changes. The build is incremental.
The first indexed report is `.analysis/text-blur-indexed.json`.

Pre-shifting the destination base and writing `dst[i]` gives 368 bytes,
retains a fixed destination base plus scaled index, and loses the generated
cursor and mask spill. Indexing the source and all eight neighbours as well
gives 457 bytes with several additional neighbour induction pointers.
Both controls are restored. Source snapshots, build logs, diagnostic diffs
and complete reports use `text-blur-shifted-index` and
`text-blur-both-indexed` under `.analysis/`.

The calibrated read-only C2 observation under `.analysis/blur-c2-allocation/`
explains the retained native allocation:

| Lifetime | Priority | Assigned register |
| --- | ---: | --- |
| Source cursor | 2,916 | ECX |
| Pixel counter | 2,320 | EDI |
| Width | 1,856 | EBX |
| Generated destination cursor | 1,533 | EDX |
| Original destination base, through `memcpy` | 512 | EBX |
| Allocated copy, through source-cursor initialization | 435 | EDI |

The initial buffer and width regions do not overlap, so they can reuse EBX.
The target instead reads the original buffer into EDI, keeps the allocation
in a stack home and uses ESI for the loop's fresh width. Its doubled initial
width is also in a stack slot; the candidate reloads that value into ESI.
Follow these initial-width and fresh-global-width lifetimes together.
The different register choices already exist at `NColor` return.

`control.json` verifies all 103 complete PDB owners, identical raw `.text`
and PE relocations, and `.rdata` equality apart from debug identity. All
four blur and four font walks reach their ends; the debug link exits normally.
The observer predates only the final TODO correction, whose ordinary rebuild
retains the same code and relocation records.

## Initial and refreshed width (2026-12-02)

The retained observer's `NColor` entry separates the local `w` copy from
reads of the global width. At return, the initial global read and the reload
after pixel writeback both define `_w$1`. The fixed initial width survives
separately as the doubled offset used for the lower neighbour and initial
cursor positions. The backend name therefore also carries refreshed global
values; it does not mean the original C++ local changes.

A named width local at the modulus, an explicit loop-carried width refreshed
after writeback, six named neighbour-offset fields and a six-element offset
array all retain 389 bytes and the width in EBX. The aggregate forms are
scalarized; neither needs a security cookie. All four controls preserve the
18 preceding passes in the 22-owner text/caller scope and are restored.
Their sources and reports use `.analysis/blur-row-width`,
`blur-width-phi`, `blur-offset-fields` and `blur-offset-array`.

Writing by `src - copy` instead of `i + w` gives 395 bytes. It selects EDI
for the initial buffer but computes a signed halfword offset with SAR inside
the loop. Using a byte difference removes that unit conversion and gives
382 bytes, whether the pixel address is named or written directly. The latter
forms recover ESI for the fresh width, but keep the destination cursor in EBX,
materialize the RGB mask in EDX and use a 0x20-byte frame. A guarded do/while
using the retained `i + w` expression stays at 389 bytes. These controls are
restored; their evidence uses `blur-source-offset`, `blur-byte-offset`,
`blur-byte-expression` and `blur-guarded-loop` prefixes.

The retained allocation record exposes another distinction to follow: the
initial buffer lifetime spans locations 5–56, while the pixel counter begins
at 49. Its selected register regions split the buffer around `memcpy`.
Native destination induction is initialized after the first count test and
counter zeroing. The target forms that cursor before zeroing EDI, allowing
the initial buffer and counter to use EDI in succession. Inspect induction
preheader placement and these overlapping lifetimes before more width-local
spellings.

## Separate read and write cursors

An explicit pixel cursor initialized to `dst + w` before the loop does not
recover the preheader. Advancing it alongside `src`, reading through it and
writing through `dst[i + w]` gives 395 bytes. Exchanging the read and write
forms gives 396 bytes. Both exceed the target's complete 388-byte extent.
Naming `&dst[i + w]` only at writeback and using that pointer for both accesses
instead reproduces every byte of the retained 389-byte owner, including its
PDB extent and object identity (`.analysis/blur-pixel-local-control.json`).

All three controls are restored. Their sources, incremental logs and strict
reports use `.analysis/blur-cursor-read`, `blur-cursor-write` and
`blur-pixel-local` prefixes. Each compares 48 complete related owners, combining
the 22 text/caller owners with the contemporaneous title controls and two
providers. All 38 preceding local passes survive. The restored report is
`.analysis/title-text-restored.json`. These pointer spellings do not resolve
the initial-buffer/counter overlap.

## Absolute indexing and loop-entry controls

Starting the destination index at `w`, using `i - w` for the trip test and
column modulus, and writing `dst[i]` preserves the pixel addresses but still
generates 389 bytes. The complete diagnostic listing shows real scheduling
changes: counter zeroing moves inside the positive-trip branch, the doubled
width's spill precedes source-cursor formation, and the allocation remains in
EDI through the final null check and free. Destination induction is still
initialized after the trip guard. The target forms both the destination and
zero counter before that guard. This control does not recover its entry.

Subtracting the two excluded border rows from `rows` immediately after the
copy, then using `rows * g_TextHelper.width` as the loop bound, gives 375 bytes.
Exchanging `i++, src++` for `src++, i++` instead reproduces all 389 baseline
bytes, the complete PDB extent and object identity.

Sources, incremental logs, strict reports and selected diagnostic listings use
`.analysis/blur-absolute-index`, `blur-interior-rows` and `blur-cursor-first`
prefixes. `blur-absolute-diagnostic.diff` records the absolute-index schedule;
`blur-cursor-first-owner.json` records the complete baseline equality control.
All three trials preserve the eighteen preceding local passes in the 22-owner
text/caller scope. The source is restored and compared in
`.analysis/blur-entry-restored.json`. The remaining input question is the
preheader that owns destination initialization, rather than update spelling.

## Strength-reduction boundary

The read-only `.analysis/blur-loop-preheads/` observation narrows destination
initialization to `LoptStrengthReduce` (C2 RVA `0x18ede5`). Its entry still has
the indexed destination expression inside the pixel body. At return, a new
cursor (`0x3d58cbc` in this run) is initialized by
`dst + 2*i + 2*w` after the trip guard. Induction elimination simplifies the
zero-index terms to `dst + 2*w`, and the later combine/eliminate calls retain
that conditional preheader. At Lower entry the guard is row 43 and the cursor
definition is at rows 45–46. Counter zeroing remains before the guard.

The debugger link exits normally and reproduces the ordinary complete text,
relocations and rdata outside debug identity fields, plus all 22 selected
complete owners. All twelve walks terminate. `control.json`, `loop-summary.json`
and the phase snapshots preserve this boundary. The bounded
`strength-listing.txt` identifies the insertion and cleanup calls followed
below.

Two further source controls are restored. A top-tested infinite `for` with an
explicit trip-condition `break` retains 389 bytes. A real pixel helper owning
the transparency checks, blending and advancement of a destination passed by
reference instead gives 366 bytes. Neither matches the 388-byte target.
Reports and source snapshots use `.analysis/blur-top-break` and
`blur-pixel-reference` prefixes; both retain the eighteen preceding passes in
the 22-owner text/caller scope. `.analysis/blur-prehead-restored.json` checks
the restored source.

## Destination insertion inside strength reduction

The completed `.analysis/blur-iv-placement2/` observer follows the three
`LoptInsertIVUpdates` calls (C2 RVA `0x88777`) and their three
`LoptOptimizeBlocks` calls (`0x18e911`) inside the selected strength-reduction
invocation. The third insertion directly creates `dst + 2*i + 2*w` at rows
68–72 of `05-insert-return.json`, after the trip guard at row 42. The final
cursor is `0x3d58cbc`; the following cleanup removes redundant body
expressions without moving its initialization. Thus internal cleanup does
not turn an unconditional initialization into the candidate's conditional
one. Follow the insertion block selected for this destination expression.

The fixed observer disables its hooks at the selected invocation's return.
It exits normally; `control.json` verifies identical complete `.text`, PE
relocations and `.rdata` outside debug identity, plus all 22 complete selected
owners. All twelve inner walks terminate. The earlier attempt under
`blur-iv-placements/` missed that outer scope fence and timed out after C2
reused the FUNC address for other functions; its partial observations are
excluded.

Reading the original destination pixel at the top of the loop, before both
skip guards, reproduces the complete 389-byte baseline. Binding its address
there instead does too. Both agree in raw bytes, extent and PDB object with
the ordinary image saved in `blur-iv-placement2/normal.*`. The compiler does
not retain an earlier destination initialization for either spelling. Their
sources, incremental logs, 22-owner strict reports and raw owner controls use
`blur-header-pixel` and `blur-header-address` prefixes. Both are restored.
