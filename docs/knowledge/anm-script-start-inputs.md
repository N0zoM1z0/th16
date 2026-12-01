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
The compiler's internal alignment decision was not traced for this input.

The 124-owner comparison covers every annotated owner in AnmLoaded,
BulletManager and Laser, including both direct caller units. All 104 earlier
passes survive and script start becomes the 105th local pass. A separate
complete comparison of the `AnmVm::run` provider retains its existing switch
mapping refusal; all 14,177 candidate bytes are unchanged from the baseline.
Factory acceptance remains `not-submitted`.

Evidence is `.analysis/anm-script-input/`: `baseline.cpp/.txt/.json`,
`first-frame-helper.cpp/.exe/.map/.pdb/.json`, incremental build logs and
`run-provider.json`. For other missing-pad owners, inspect actual call
boundaries before attributing the gap to a missing local object.
