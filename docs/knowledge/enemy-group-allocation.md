# Grouped enemy deletion and register allocation

`EnemyManager::kill_all_in_group` (`0x41da30`) remains incomplete at 301
candidate bytes against the original 305. The original-only walk reaches all
72 instructions and the sole return. The original snapshots the next link
into the incoming argument slot, keeps the group in EBX during the loop, and
uses EDI first for the list node and then for its enemy entry. The candidate
already keeps the group in EBX and uses that same spill slot. Its node instead
uses ECX separately from the enemy in EDI, changing the flag-test register
and the EDI save/restore positions. The old timer/argument-register TODO was
therefore stale.

## Allocation precedes the load reordering

A read-only v141 C2 link reproduces all 69 complete Enemy/GameThread/BGM
owners, their PDB extents and module/object identities, linked-field
inventories and PE relocations. All six entry/return walks of global register
allocation, NColor and PreEncode complete without truncation.

At NColor entry, the tuple order already snapshots next before reading the
entry. NColor return retains that order but assigns these lifetimes:

| Value | Priority | Register |
| --- | ---: | --- |
| Enemy entry | 1996 | EDI |
| List node | 1194 | ECX |
| Manager, before and after the loop | 669 | EBX |
| Group argument, during the loop | 277 | EBX |

PreEncode entry still has the next snapshot before the entry load; by its
return the entry load has moved ahead of both the next load and its store.
The final scheduling choice is consistent with the separate physical node
and entry registers. Moving the source reads alone does not explain why the
original shares EDI. Follow the node's available register regions and
preference decisions inside NColor, while retaining the pending-link snapshot.

## Rejected source controls

All controls preserve the fifty preceding passes across the 54-owner Enemy
unit and are restored:

| Control | Complete candidate extent | Finding |
| --- | ---: | --- |
| Ordinary next pointer | 313 | Node/entry can share a register, but next occupies EBX and the group is read from the stack |
| Keep the original register keywords with ordinary next | 313 | Complete body and fields equal the preceding control |
| Advance the cursor through a real entry-return helper | 311 | Does not recover the target allocation |
| Order the entry read after the volatile next store | 316 | Snapshot order is enforced, but node stays in ECX and timer code also changes |
| Advance through `node->next` after the body | 311 | The next read remains after the death call, unlike the target |
| Inline helper receiving the real manager and group | 301 | Complete body and fields equal the baseline |

Evidence is under `.analysis/kill-group-input/`: `target-cfg.json`, source and
native snapshots, strict reports and `neutral-controls.json`. The paired
normal/debug link and six complete walks are in `baseline-trace/`;
`ncolor-control.json` binds the observer to the ordinary build and
`allocation-summary.json` retains the selected lifetimes. No source variant
closes the owner.


## 2026-12-14 — ordinary traversal and protection guard close the owner

Commit `763d91b` combines an ordinary next-link pointer and cursor with
an early continue for protected enemies, followed by the group comparison.
Unlike the earlier ordinary-pointer-only experiment, this source restores
the original EDI node/entry lifetime and keeps the group in EBX. The entire
305-byte owner passes the local strict comparison; all 72 normalized
instructions align. Commit `87e3ab9` reuses the protection predicate in all
three cleanup paths without changing their results. The complete 137-owner
reports are `group-retained.json` and `cleanup-retained.json` under
`.analysis/gpt-web-20261214-r110/`. The no-death-script timer residual remains
open. These results supersede the incomplete grouped-owner baseline above;
Factory acceptance remains unsubmitted.


## 2026-12-14 — sampled no-death-script timer

Commit `3e4aa92` recovers the 301-byte extent of `kill_all_no_set_death`
with 298 matched bytes. The sampled multiplier and common result stores
retain the scaled branch's original XMM1 addition. The whole-frame path
still chooses XMM1 rather than XMM0 for its fractional load, addition and
store. The r112 separate-return, branch-writeback, common integer and
aggregate-result trials do not close this difference. Preserve the ordinary
source at the 301-byte checkpoint; do not force a register or insert padding.
