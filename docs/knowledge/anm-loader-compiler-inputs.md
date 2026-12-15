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
The 28-point gap is not an allocation-address tie.

The completed follow-up in `.analysis/anm-costs-compiler/` observes
`NColPrioritizeCandidates` (`0x2460c5`) at its credit, cost and final-store
sites. Its read-only link reproduces the ordinary raw `.text`, relocations
and all 29 ANM/help PDB owners; both tuple walks terminate and the debugger
exits normally. Every captured term reproduces its final priority, including
the index's 1,466. The maximum block weight is 17, giving a benefit base of 21.

| Contribution | Script total | Sprite total / entry count |
| --- | ---: | ---: |
| Definition, scan loop and intervening blocks | 705 | 705 |
| Allocation/owner stores, block 12 | 64 (two uses) | 96 (three uses) |
| Live across loading-loop blocks 13–16 | -68 | 0 |
| VM allocation, block 18 | 128 | 0 |
| Total | 829 | 801 |

The scan loop contributes 640 equally to all three counts. The difference
comes from the script total surviving to VM allocation, not from a missing
count-loop use. Its later use earns 128 but costs 68 in intervening blocks;
its allocation-block credit is 32 lower. Together these give `128 - 68 - 32 = 28`.

The following follow-up controls are restored. Each complete loader owner
was compared; no control closes it.

| Source control | Candidate extent | Observation |
| --- | ---: | --- |
| Direct returns at the three loading-loop exits | 461 | Unchanged count allocation and loop form |
| Reuse one entry cursor for both traversals | 461 | Variable scope alone makes no difference |
| Extract entry loading and VM allocation into one inline helper | 331 | Helper remains a separate call |
| Force-inline that entry-loading helper | 455 | Changes the receiver, index and count lifetimes; wrong register/frame layout |
| Extract only zeroed VM allocation into a forced-inline helper | 461 | No change |
| Allocate VMs after the successful traversal, with a separate null exit | 461 | No change |
| Keep file contents as `void *` until reading structured entries | 461 | No change to the initial null fact or count allocation |

Snapshots, listings and reports use `.analysis/anm-exits-direct*`,
`anm-cursor-reused*`, `anm-entry-helper*`, `anm-vm-allocation-helper*`,
`anm-terminal-allocation*` and `anm-raw-buffer*`. The restored 30-owner
comparison is `.analysis/anm-costs-restored.json`.

The target still tests the entry pointer before the first loading iteration;
the baseline removes that test and folds the backedge into ADD/JNE.
The completed `.analysis/anm-loops-compiler/` observation locates the loss
between PreLower entry and return. Initial optimization retains the first
check and adds a backedge copy. All eight phase walks terminate; the diagnostic
reproduces the ordinary raw `.text`, relocations and 29 complete ANM/help owners.

The matching read-only watch under `.analysis/anm-guard-compiler/` follows
the first compare and conditional branch. After `GoptCopyPropagation` changes
the compare input, `GoptCommonSubExpression` calls `GoptRemoveRedundantCmp`
(`0x19b9a7`), which removes both nodes. Their frees return to `0x19b9ed` and
`0x19ba1f`. Later writes reuse the freed addresses and are not changes to the
original guard. This link also reproduces the baseline and exits normally.
The watch does not capture which preceding comparison was reused. Record
those inputs before choosing a source change that preserves the first guard.
A shared status result and common function exit expand the loader to 486 bytes
and are restored (`.analysis/anm-result-exit*`).

Explicit counting/loading while loops, an output-parameter count helper,
a forced-inline count record and reuse of the count as allocation bytes all
retain the 461-byte extent and the unwanted count-loop allocation. An
ordinary inline count record stays out of line and gives 408 bytes. Reading
the head and VM count from finalized owner fields gives 433 bytes, but adds
a real head reload and changes the frame to `0x118` instead of `0x120`.
These reports and source snapshots use `.analysis/anm-file-*` and
`.analysis/anm-count-byte-size*`.

Reading only the saved `script_count` for the VM allocation moves the count
loop's EDI assignment from scripts to sprites, not to entries. Reading the
saved `entry_count` separately for both D3D allocation and clearing gives
EDI to the entry count and restores both totals' stack homes after the
count loop. The 455-byte trial still accumulates sprites in EDX and
reloads `entry_count` after `malloc`; caching the D3D byte count removes
that reload but restores the wrong entry-count allocation. Both controls
are restored. `.analysis/anm-load-study/` retains their source and native
listings; the 31 scoped results match baseline in
`.analysis/reconstruction-focus-loader/restored.json`.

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

## 2026-12-15 — reload-texture input and register schedule

`AnmManager::reload_texture` (`0x46c8b0`) remains a 100-byte candidate
against the 101-byte target. The target keeps `d3d`, `data` and `size` in
EBX, EDI and ESI respectively; the candidate keeps `d3d` in EDI and
`size` in ESI, and pushes the image pointer directly from its incoming
stack slot. The target loads the texture through EAX before the field
stores, whereas the candidate caches it in ECX after loading the
manager pointer.

The following local source controls did not close the owner and are
restored:

- `__restrict` on both `d3d` and `data` leaves the 100-byte candidate
  and register roles unchanged.
- Grouping `data` and `size` in a local `ReloadInput` aggregate is
  scalarized and produces the same schedule.
- Reordering the texture/surface declarations and moving the null
  initialization changes stack reuse but produces a shorter owner;
  it is not retained.

The retained source now expresses the read-only API contract as
`const void *data` in both the declaration and definition. This is a
type-correctness improvement only: the focused build still reports
100 bytes and an incomplete owner (`reload-const-final.json`). It does
not claim to recover the target's EBX/EDI/ESI allocation.
