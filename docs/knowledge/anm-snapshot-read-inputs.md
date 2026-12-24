# ANM snapshot callback inputs

`AnmVm::load_from` (`0x46ffb0`) remains a 650-byte owner matching 647 bytes.
The callback's `read` local occupies the second argument home (`EBP+0xc`)
instead of the target's first argument home (`EBP+8`). Moving its declaration
after advancing `src` does not change that result.

An inline `read_serialized_anm_data(vm, src, callback)` helper recovers the
three `read` references at `+0x258`, `+0x260` and `+0x26b`. It also lets the
source callback-field pointer use the second argument home instead of the
target's `EBP-8` local. The frame shrinks from `0x1c` to `0x18`, moving the
timer temporary, and the complete owner matches only 643/650 bytes. This
exchanges one stack-packing problem for another.

Naming the actual callback-field pointer at function entry instead gives a
653-byte owner: its LEA moves before the initial VM copy and its local slot
exchanges with the saved source pointer. Naming it immediately before copying
the callback field restores the helper's 650-byte extent and 643-byte result.
Neither placement preserves all target homes. All controls are restored.

Sources, disassembly diagnostics, incremental build logs and strict results
are retained under `.analysis/gpt61-motion/` with `serialize-` prefixes. The
combined helper/vector control compares 65 complete related owners; the
pointer-placement controls compare `load_from` alone. The next useful step
is to follow the callback-field pointer and callback output together through
stack packing, keeping their separate target homes and the timer frame.

On 2026-12-24, a separate extra-data pointer instead of advancing `src` gives
637 bytes; advancing `src` as `vm + 1`, or writing `*size = *size + read`,
reproduces the 647-byte result; a local copy of `size` loses one instruction.

Further controls on 2026-12-02 separate initialization from cursor lifetime.
Initializing `read` at entry instead of immediately before the callback retains
650 bytes but matches only 136: the zero moves to entry, `read` occupies
`EBP-4`, and the saved source and callback-field pointer change homes. A named
serialized-data cursor shared by the extra-data copy and callback removes
spills and shrinks the owner to 637 bytes, exchanging ESI/EDI roles. Naming
that cursor only inside the callback branch leaves the original 650/647 result.
All three controls are restored; none isolates the required stack assignment.
Their source, build logs, disassembly and focused reports use the
`.analysis/snapshot-read-init`, `snapshot-data-cursor` and
`snapshot-callback-cursor` prefixes. The restored 43-owner source scope in
`.analysis/snapshot-pack-baseline.json` preserves all 41 preceding passes.

## Coupled stack homes (2026-12-03)

A read-only C2 `StackPacking` trace now distinguishes the two conflicting
homes. Its ordinary/debug-link calibration compares the full native `.text`,
all relocations, `.rdata` except verified debug identity, and all 43 complete
PDB owners in `AnmManagerVms.cpp`. Both tuple walks terminate after 143 tuples.
The trace, calibration and immutable ordinary artifacts are retained in
`.analysis/snapshot-pack-read/`; `control.json` and `graph-summary.json`
summarize the observations.

| Stack element | Ordinal | Bytes | Final EBP offset |
| --- | ---: | ---: | ---: |
| `src` argument | 0 | 4 | +8 |
| `read` local | 1 | 4 | +12 |
| Saved `vm` | 2 | 4 | -4 |
| Callback-field pointer | 3 | 4 | -8 |
| `size` argument | 4 | 4 | +12 |
| Timer temporary | 5 | 20 | -28 |

`ColorStackElements` tries argument homes in ascending order. The live-on-def
graph makes `read` interfere with `src`, so it chooses the second argument
home. The callback-field pointer interferes with both `src` and `read`; with
those occupying the argument homes, it needs the separate `EBP-8` local.
This explains why recovering only `read`'s first argument home can free the
second home for the callback-field pointer and shrink the timer frame, as the
earlier inline helper did. The required change must preserve both homes.

The stack-entry tuples store the advanced cursor at row 99 and reload it into
ESI at row 112. The callback-field pointer is loaded at row 117; `read` is
zeroed at row 122 and its address formed at row 124. This ordering alone does
not explain the conservative `read`/`src` interference. A second calibrated
trace now locates that edge in `ComputeLiveOnDef`; `liveness-summary.json`
retains the relevant operations. The initial interference graphs are empty.
During the backward walk, the extra-data `memcpy` alias definition at row 115
contributes `{read, callback-field pointer}`. The `malloc` alias definition at
row 107 then contributes `{src, read, callback-field pointer}`, introducing
the `src` edge. Both unions return to C2 RVA `0x1da639`. The later callback,
address formation and zero definition add no further element to `read`'s
graph. These sets describe conservative compiler aliasing before callback
initialization. Follow which locals enter the allocation call's alias set
while preserving the callback-field pointer's local home.

Two further source controls are restored. Fetching the callback function into
a named local before zeroing `read` leaves all 650 bytes and the same three
displacements. An inline restore operation taking a byte-buffer pointer and a
reference to the consumed count shrinks the owner to 637 bytes. Their focused
43-owner reports are `.analysis/snapshot-callback-function.json` and
`.analysis/snapshot-byte-reader.json`; every other owner retains its preceding
result.

Representing the public consumed-count parameter as `i32 &` instead of
`i32 *`, with its real caller adjusted, also leaves 650/647 bytes. All header
dependencies were rebuilt incrementally. The entire native `.text` and
relocation table are identical to the ordinary baseline, and the 43-owner
comparison is `.analysis/snapshot-size-reference.json`. The pointer interface
is restored.

Deriving only the callback data from `vm + 1` instead of the advanced `src`
shrinks the owner to 639 bytes. A lexical block beginning after the initial
VM copy, containing `read` and the remaining restoration, leaves 650/647.
Finally, an inline callback helper that also updates the consumed count by
reference gives exactly the earlier helper's 650/643 result: `read` reaches
`EBP+8`, but the callback-field pointer moves to `EBP+12` and the timer frame
shrinks. All three controls are restored. Their 43-owner comparisons use
`.analysis/snapshot-callback-vm-cursor.json`,
`.analysis/snapshot-read-lifetime-block.json` and
`.analysis/snapshot-callback-count-helper.json`; the other 42 results stay
unchanged.

The final restored report is `.analysis/snapshot-pack-final.json`: 41 exact
and two mismatching owners, including `load_from` at 650/647. The build input
identity, full native `.text` and relocations equal the saved baseline. No new
owner closes in these controls.

The later `.analysis/ecl-boss-focus/dec12-sol-snapshot-reader/` comparisons
repeat the same tradeoff on the current link. Returning the count from an
inline helper recovers `read` at `EBP+8` but moves the callback-field pointer
and timer. Binding the callback index or naming the allocated payload
preserves the 650/647 result. The union cursor control shrinks to 643 bytes
and is not retained. The 286-byte `load_vm_tree` caller remains exact.
