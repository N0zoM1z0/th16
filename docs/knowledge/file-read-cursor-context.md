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

## Read-only allocation observation

The compiler link for `b7a4790` reproduces all ten ordinary owner bodies and
their PDB extents after rebasing every bound field to the same symbol and
addend. All six IR walks at register allocation, `NColor` and pre-encoding
entry/return terminate without truncation (`allocation-control.json`). The
observation changes no compiler memory; its 17 physical updates and 32
relevant priority comparisons remain in `allocation.jsonl`.

The global pointer allocation order explains the two disk-path registers:

| Lifetime | Priority at allocation | Register |
| --- | ---: | --- |
| Archive lookup counter `_i$1` | 1,993 | ESI |
| Archive entry `_entry$1` | 1,866 | EDI |
| Input path `_path$1` | 944 | ESI |
| Final basename `_name$4` | 912 | EBX |
| Disk handle `_h$1` | 836 | EDI |
| Archive allocation `_data$1` | 544 | ESI |
| Disk allocation `_data$2` | 513 | EBX |

These are priorities of this candidate, not measurements of the unavailable
original compilation. The path is assigned after the counter/entry and before
the final basename. Its priority exceeds the basename's by only 32. The pinned
`NColColPriorityCompare` at RVA `0x2585b3` sorts descending by the lifetime's
word at `+0x48`; equal priorities use the lifetime pointer difference divided
by `0x5c` (`priority-comparator.txt`). An equal score therefore still has an
allocation-order tie-break.

An earlier physical update already assigns `_fallback_path$1` to ECX. At
`NColor` return, its original-path load is still a separate move feeding CMOV
opcode `0x433`; both survive pre-encoding (`fallback-phase-summary.txt`). The
fallback difference is present before final emission. Follow the real path
and basename uses that establish these lifetimes and priorities, rather than
trying to exchange the final native register names.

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
| Remove only the saved-path qualifier | 444 | 337 | `ordinary-path-home` |
| Write the archive lookup directly in this owner | 444 | 396 | `owner-local-lookup` |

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

Removing only the saved-path qualifier also loses the third home. Moving the
lookup out of the force-inline helper preserves the complete owner bytes
after rebasing all 35 fields to identical symbols/addends
(`owner-local-control.json`); that helper boundary does not explain this
candidate's remaining allocation. Source is restored after these controls;
`restored-after-allocation.json` checks the same ten-owner scope again.
