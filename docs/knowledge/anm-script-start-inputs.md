# ANM script start boundary

`AnmLoaded::set_vm_script` (`0x45f160`) now passes its complete 365-byte
owner and three bound linked fields in the local strict comparison. Keep
`run_first_script_frame` in `src/AnmLoaded.cpp`: it runs the VM, increments
the started-script count, and transfers the first-run freeze request to the
world-freeze flag. Script selection, timer reset and visibility remain in
the caller. The public signature and headers are unchanged.

The preceding 362-byte candidate already had the target's instruction body.
It lacked only the entry's `push ecx` and the corresponding `pop ecx` at
both exits. Moving the actual first-frame operation into the inline helper
recovers all three padding instructions without adding a stack object.
The preceding 362-byte alignment graph was not traced. A later observation
of the retained source is described below.

The 124-owner comparison covers every annotated owner in AnmLoaded,
BulletManager and Laser, including both direct caller units. All 104 earlier
passes survive and script start becomes the 105th local pass. A separate
complete comparison at that checkpoint kept the `AnmVm::run` provider's
existing switch-mapping refusal and unchanged 14,177 candidate bytes.
The [later interpreter closure](interpreter-and-laser-complete-owner-trials.md#share-the-scalar-writeback-and-advance)
passes all 14,177 bytes, both reviewed switch tables and 583 linked fields in
local strict comparison. Factory acceptance remains `not-submitted`.

Evidence is `.analysis/anm-script-input/`: `baseline.cpp/.txt/.json`,
`first-frame-helper.cpp/.map/.json`, incremental build logs and
`run-provider.json`. Historical native copies were pruned in the handoff
cleanup; see [ARTIFACTS.md](../ARTIFACTS.md) before replaying an old control.
For other missing-pad owners, inspect actual call
boundaries before attributing the gap to a missing local object.

In the later [menu-BGM observation](pause-menu-compiler-context.md#game-over-bgm-capture-and-global-alignment-2026-12-01),
the retained first-frame helper receives global node flag `0x1000` and the
setter receives `0x1800` during `CgNewDoubleAlignDecision`; both flags survive
the final decision and hoisting return. The same read-only link reproduces
all 176 selected owners, including this exact setter. The frameless game-over
entry also has `0x1800`, so these global flags do not by themselves determine
whether a native function retains EBP.
