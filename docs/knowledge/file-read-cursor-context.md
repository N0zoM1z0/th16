# File read-all input lifetimes

`file_read_all` (`0x402440`) now occupies the complete 444-byte target extent
and matches 396 bytes in the local strict comparison, with 35 independently
bound fields. It remains a mismatch. The retained source recovers the
target's `0xc` frame and the three homes at EBP-4 (file size), EBP-8 (output
size pointer) and EBP-`0xc` (original path).

The output-size pointer stays in its own home and is read once in each branch
through a used `output_size` receiver. The archive branch caches its actual
entry size separately from the addressable file-size local. This preserves
the value across the pointer read and output store. The saved original path
supplies the fallback after the second separator search; that fallback still
uses the full original path, as the native code does.

The volatile pointer declarations implement these observed homes in this
candidate; the original declarations are unknown. The function stays
explicitly non-inline through `FileSystem.h`. The retained focused comparison
covers all seven FileSystem owners plus the critical-section leave helper
and both newly closed Crypt owners. All nine preceding passes survive.
Evidence remains in `.analysis/file-read-cursors/retained.json` and the
corresponding full owner dump. Factory acceptance remains `not-submitted`.

## Remaining allocation and fallback load

The target keeps the path in EBX and uses ESI for the allocated data on both
success paths. The retained candidate keeps the path in ESI and uses EBX for
the disk allocation; the archive allocation already uses ESI. The target also
combines the saved original-path read with `cmove ebx, [ebp-0xc]`. The candidate
loads that home into ECX before its register-source CMOV. These changes alter
the lookup prefix's padding and the disk path's argument/return registers.
The three recovered homes and complete extent alone do not close this owner.

## Source controls

The initial ordinary candidate occupied 443 bytes with an eight-byte frame.
All controls below preserve the six existing FileSystem passes.

| Control | Bytes | Matching bytes when complete | Private stem |
| --- | ---: | ---: | --- |
| Output-size pointer home and branch receivers | 452 | — | `volatile-size` |
| Independent archive-only size variable | 439 | — | `separate-archive-size` |
| Saved path home and cached archive-size input | 444 | 396 | `path-and-size-inputs` |
| Current name initialized before a reused separator result | 444 | 330 | `name-and-separator` |
| Read volatile fallback only in the null arm | 444 | 392 | `direct-fallback` |
| Shared success return, ordinary saved path | 444 | 337 | `common-return` |
| Shared return with the saved path home | 444 | 384 | `common-return-path-home` |
| Separate backslash and slash result inputs | 444 | 344 | `separator-inputs` |

Forcing only the output pointer home makes the archive path store and reload
the addressable file-size value around that read. An independent archive size
avoids the reload but keeps the size in a register across the log call. The
retained cached input also assigns the real file-size local, recovering the
target's stack argument to `malloc`.

The conditional volatile fallback emits branches instead of the target's
memory-source CMOV. The ordinary saved-path controls lose the extra frame
home. Sharing the success return can recover ESI for both data allocations
in one context, but adding the saved-path home changes allocation again; it
does not compose into a pass. Follow the actual pointer lifetime preferences
and memory replacement in the compiler before repeating these source controls.
