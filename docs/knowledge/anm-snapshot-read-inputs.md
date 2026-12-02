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
`.analysis/lzss-input-baseline.json` preserves all 41 preceding passes.
