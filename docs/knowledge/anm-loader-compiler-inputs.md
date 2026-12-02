# ANM loader allocation inputs

`AnmLoaded::load` (`0x46cdd0`) remains 461 bytes against the complete
430-byte target. `reload_texture` (`0x46c8b0`) remains 99 against 101 bytes.
All source controls below are restored. `.analysis/anm-loader-final.json`
checks AnmLoader, AnmTexels, HelpManual and the sound-loader guard: 30 owners,
with all preceding verdicts, extents and match counts preserved. The texture
conversion and sound-loader local strict passes remain intact.

## Entry counts have different allocator priorities

The completed read-only C2 observation is under
`.analysis/anm-count-compiler/`. Its `control.json` verifies identical raw
`.text` and PE relocations against the ordinary incremental build, plus
identical complete PDB owners for the 29 ANM/help functions. The final source
input equals the pre-trial baseline. The debugger exits normally; both tuple
walks terminate, with 148 tuples before NColor and 154 after it.
The diagnostic retains `/DEBUG` and uses an equal-length PDB output path,
preserving the ordinary image layout.

The actual assignments are recorded immediately before the physical-symbol
store at pinned C2 RVA `0x78e58`. In the count loop:

| Value | Allocator priority | Register |
| --- | ---: | --- |
| Script total, `_num_scripts$1` | 829 | EDI |
| Entry count, `_num_entries$1` | 801 | EDX |

The target instead keeps the entry count in EDI and both totals on the stack.
The 28-point gap is not an allocation-address tie. Follow the use-benefit and
live-cost contributions in `NColPrioritizeCandidates` (`0x2460c5`) before
trying more equivalent loop forms.

Explicit counting/loading while loops, an output-parameter count helper,
a forced-inline count record and reuse of the count as allocation bytes all
retain the 461-byte extent and the unwanted count-loop allocation. An
ordinary inline count record stays out of line and gives 408 bytes. Reading
the head and VM count from finalized owner fields gives 433 bytes, but adds
a real head reload and changes the frame to `0x118` instead of `0x120`.
These reports and source snapshots use `.analysis/anm-file-*` and
`.analysis/anm-count-byte-size*`.

## Texture reload must also recover the receiver lifetimes

The target reloads `d3d->texture` before conversion; the baseline reuses its
cached COM receiver. Re-reading it gives 100 bytes with no EBX save, D3D state
in EDI, data pushed from its incoming stack home and an eight-byte local
allocation. This does not reproduce the target's EBX/EDI/ESI roles or its
four-byte local allocation. A local receiver, a texture accessor and a helper
owning GetSurfaceLevel leave that result unchanged. The historical note about
an otherwise matching body with different padding does not describe this
fresh compiler context. Preserve the `.analysis/reload-input-*` controls.

The first observer pilots are retained under `pilot/` and `failed-return/`
and are excluded from the allocation conclusion. Their temporary return
breakpoint repeated, and deleting it inside its stop handler crashed GDB.
The completed observer uses a normal breakpoint disabled at its first hit,
checking the explicit return PC. Local names require the VAR metadata
indirection; there are also two distinct lifetimes named `_entry$1`, so names
alone do not identify them. These observations add no exact owner or Factory
acceptance.
