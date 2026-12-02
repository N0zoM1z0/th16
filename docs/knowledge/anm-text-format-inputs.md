# ANM text formatting inputs

`AnmManager::draw_text` (`0x46d990`) owns 281 bytes and matches 255.
The differing prefix reads the font index and saves the security cookie in
another order. The target loads the index into EDI, saves the cookie, then
loads the height into EDI between the formatting call's argument pushes.
The candidate saves the cookie first, reads the index into EAX and loads the
height into EDI before preparing those arguments. The remaining body agrees.

Four natural source controls retain the same result:

- Initialize the font height before `va_start`, as the exact right and center
  methods already do.
- Read the height through an inline getter.
- Format through an inline helper that returns the selected font's height.
- Call `_vsprintf_l` with a null locale instead of `vsprintf`.

Each incremental build is followed by the same 22-owner strict comparison:
all three AnmText owners, all fifteen TextHelper owners and four direct
callers of the left-aligned method. All eighteen preceding passes survive;
all verdicts, extents and matching-byte counts remain unchanged. The controls
are restored. Sources, logs, diagnostics and reports use the private
`.analysis/anm-text-height-` prefix; `baseline.json` and `restored.json`
record the retained source before and after the controls.

A read-only C2 observation now locates the register choice at `NColor`.
The height has priority 474 and receives EDI over lifetime locations 9–100.
The font argument has priority 179 over locations 8–93; its initial
single-use region at location 9 receives EAX. Its later region uses EDX.
These assignments establish the differing input/result registers before
final instruction scheduling. The observation does not identify the source
property that would separate that initial index use.

The observer exits normally, finishes all eight font/blur IR walks, and
reproduces all 103 complete related owners. Its raw `.text` and relocation
records equal the ordinary image; `.rdata` differs only in debug identity.
The calibration, source snapshots and allocation records are retained under
`.analysis/blur-c2-allocation/`. Follow the initial font region and height
definition through coalescing before another formatting-wrapper change.
