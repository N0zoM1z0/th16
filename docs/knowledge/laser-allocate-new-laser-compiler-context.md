# LaserManager::allocate_new_laser compiler context

`LaserManager::allocate_new_laser` at `0x00431760` is a small but unresolved
leaf in `src/Laser.cpp`. The reviewed target owner is 252 bytes: 236 bytes of
code followed by its four-entry switch table. The current ordinary candidate
is 248 bytes and remains incomplete. The target prologue is
`push ebp; mov ebp, esp; push ecx; push esi`; the candidate saves ESI but does
not reserve the extra four-byte slot.

The target disassembly and Ghidra decompilation show four constructor arms
followed by a shared link/initialize tail. The independently imported source
uses duplicated link/initialize statements in each arm; the v141 optimizer
merges those copies. A source control that moved the common tail explicitly
after the switch was built and audited, but it still produced a 248-byte
candidate. The control was restored; its diff is retained at
`.analysis/web-laser-alloc-common-tail.diff`. The maintained source remains
the duplicated-case form, which also matches the independent reference source.

## Candidate C2 StackPack observation

A read-only C2 debugger link of the ordinary candidate captured
`.analysis/web-laser-alloc-stackpack/laser-alloc-stackpack.jsonl`. It reached
the actual `allocate_new_laser` StackPack invocation and recorded nine
`AddElement` calls, six final elements and two colors:

- `_kind` is a four-byte argument at EBP+8; `_params` is a four-byte argument
  at EBP+12.
- Four unnamed four-byte branch temporaries have source ordinals 7, 9, 11 and
  13. Their pre-color offsets are -16, -24, -32 and -40.
- After coloring, all four temporaries reuse the now-dead `_kind` argument
  slot at +8. The observed interference graph has only the `_kind` / `_params`
  edge; the four branch temporaries do not conflict with one another.

This explains why the current C2 graph has no independent local slot for
those branch temporaries. It does not yet explain the target's `push ecx`.
The next question is which original local lifetime or compiler context keeps a
four-byte slot live through the constructor arms. Compare real caller/callee
visibility and the relevant source lifetimes; do not add a dummy local or
hand-align the frame. The focused ordinary audit is
`.analysis/web-laser-alloc-duplicated-audit.json` (248-byte candidate,
incomplete boundary).

## Real call boundaries (2026-12-01)

The first-frame boundary closes the neighboring
[ANM script setter](anm-script-start-inputs.md) without a new stack object,
but does not transfer directly to Laser allocation. An inline helper owning
ID assignment, list insertion and initialization reproduces all 149 complete
baseline bodies, PDB contributions, linked-field inventories and PE relocation
footprints. The scope includes every Laser source unit, the ECL caller,
BulletManager and AnmLoaded; all 126 earlier local passes survive.

An inline typed construction helper returning the actual allocated pointer
instead expands allocation to 512 bytes; the same 126 passes survive.
Both controls are restored. Retain the duplicated constructor arms and
follow this owner's actual alignment or allocation inputs before assuming
the ANM boundary applies here. Evidence is
`.analysis/laser-allocation-input/`: `finish-helper.json`,
`finish-helper-control.json` and `constructor-helper.json`, with complete
source/native snapshots and incremental build logs.

## 2026-12-11 — typed allocation selector

The allocation selector is the same signed 32-bit `LaserKind` enumeration
used in `LaserDataInf::kind`. All four ECL calls pass that enumeration's
named constants; the dispatcher now accepts the actual type rather than an
unrestricted integer. The candidate allocation owner remains 248 bytes
against the independently reviewed 252-byte target. The ECL case report is
identical to the preceding infinite-origin checkpoint (21440 bytes, 0x4b0
frame). The constructor and beam-flag controls retain their local exact
results. The incremental 95-owner Laser/ECL scope reports 77 exact, 16
incomplete and two mismatches. See `dec11-web-round2/laser-kind-scope-audit.json`
under the ECL analysis directory. This restores a source interface, not the
remaining allocation frame.

## 2026-12-12 — the unused frame slot

A fresh linked disassembly confirms that, apart from address operands,
the 248-byte candidate already has the target constructor arms and
common initialization tail. The target adds a `push ecx` and resets
`esp` from `ebp` on both returns; no instruction addresses the extra
slot. The candidate instead has a one-byte alignment NOP before its
switch table. Explicit null initialization and a common null guard
reach 252 bytes by changing the dispatch and tail, not by recovering
that frame. The strict switch check rejects that control. Keeping ID
assignment in the individual arms grows to 264; a reference to the
manager and separate per-arm returns keep 248. None is retained.
See `alloc-*-audit.json` under `.analysis/ecl-boss-focus/dec12-sol-diff-tail/`.
All four constructors stayed exact in the six-owner comparison.

An inline typed constructor that writes through a `LaserDataInf *&`
expands the dispatcher to 512 bytes. Separating the raw allocation from
placement construction expands it to 548. Neither recovers the unused
slot; the four constructors still pass and the upper ECL extent is
unchanged. The focused reports are in
`.analysis/ecl-boss-focus/dec12-sol-allocation-lifetime/`.
