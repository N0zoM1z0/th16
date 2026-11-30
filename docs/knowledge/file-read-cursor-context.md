# File read-all input lifetimes

`file_read_all` (`0x402440`) now passes the local strict comparison across its
complete 444-byte owner and 35 independently bound fields. Keep its path and
output-size pointers ordinary, the cached archive-size input, and the shared
success return. Together they recover the target's `0xc` frame, three local
homes, path in EBX and allocated data in ESI on both paths.

The output-size pointer stays in its own home and is read once in each branch
through a used `output_size` receiver. The archive branch caches its actual
entry size separately from the addressable file-size local. This preserves
the value across the pointer read and output store. The saved original path
supplies the fallback after the second separator search; that fallback still
uses the full original path, as the native code does.

The shared return joins the two allocated data values after their respective
lock releases. The compiler still emits the target's separate native return
tails. Both earlier volatile-home qualifiers are removed; they recovered the
frame but disturbed the remaining allocation. The function stays explicitly
non-inline through `FileSystem.h`. The final focused comparison
covers all seven FileSystem owners plus the critical-section leave helper
and both newly closed Crypt owners. All nine preceding passes survive.
All ten owners pass in `.analysis/file-read-cursors/exact-final.json`.
`ordinary-inputs-common-return` preserves the first passing source and its
seven-owner report; the final report binds the retained comments too. Factory
acceptance remains `not-submitted`.

## The preceding extent checkpoint

At `b7a4790`, the complete candidate matched 396/444 bytes. It kept the path
in ESI and used EBX for the disk allocation; the archive allocation already
used ESI. The target combines the saved original-path read with
`cmove ebx, [ebp-0xc]`. The candidate loaded that home into ECX before its
register-source CMOV. These changes altered the lookup prefix's padding and
the disk path's argument/return registers. The final ordinary-input/shared-return
source closes these differences too; `retained.json` and its owner dump remain
the historical extent control.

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

## Priority construction

The second read-only observation, `priority-costs.jsonl`, follows
`NColPrioritizeCandidates` at RVA `0x2460c5` for the same extent checkpoint.
Its two IR walks terminate, and all ten complete ordinary owners, extents and
bound fields reproduce (`priority-costs-control.json`). The per-block
contributions sum exactly to the previously observed priorities:

| Lifetime | Use benefits | Live costs | Total |
| --- | ---: | ---: | ---: |
| `_path$1` | 952 | -8 | 944 |
| `_name$4` | 944 | -32 | 912 |

For these cross-block lifetimes, a block with weight `w`, depth `d` and `n`
uses contributes `(budget + 4 - w) * n * 8 * 4^d`; a live block without a use
contributes `-w * 4^d`. The observed budget is 17. Every captured contribution
agrees with that calculation. The 32-point difference comprises an eight-point
benefit difference and a 24-point live-cost difference, not one extra read.
Instruction ranges and block weights matter alongside the number of uses.

This observation suggested restoring ordinary inputs and letting the shared
return couple the actual data lifetimes, instead of forcing the local homes.
That combination gives the complete pass. The passing source's priority
construction has not been traced; its normal strict comparison establishes
the result.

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
| Separate separator inputs with the retained volatile homes | 444 | 375 | `separate-separators-retained` |
| Ordinary inputs and shared success return | 444 | 444 | `ordinary-inputs-common-return` |

Forcing only the output pointer home makes the archive path store and reload
the addressable file-size value around that read. An independent archive size
avoids the reload but keeps the size in a register across the log call. The
retained cached input also assigns the real file-size local, recovering the
target's stack argument to `malloc`.

The conditional volatile fallback emits branches instead of the target's
memory-source CMOV. Earlier ordinary saved-path controls lost the extra frame
home while the output-size pointer remained volatile. Sharing the success
return recovered ESI for both data allocations in one context, but adding
the volatile saved-path home changed allocation again. Neither partial
combination closed the owner. The final source removes both qualifiers and
retains the common return.

Removing only the saved-path qualifier also loses the third home. Moving the
lookup out of the force-inline helper preserves the complete owner bytes
after rebasing all 35 fields to identical symbols/addends
(`owner-local-control.json`); that helper boundary does not explain this
candidate's allocation. Source was restored after those controls;
`restored-after-allocation.json` checks that earlier ten-owner scope again.
The later ordinary-input/shared-return source supersedes the extent control.
