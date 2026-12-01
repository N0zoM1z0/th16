# Infinite laser instruction inputs

`LaserInfiniteInf::run_ex` (`0x436fd0`) remains 188 bytes against the
complete 195-byte target. The target uses EAX for the instruction pointer
and EDX for its type; the candidate exchanges those roles. Three shorter
EAX-immediate comparisons save three bytes, keeping the slot-wait guard's
JNE within short-branch range and saving another four. Register encoding and
branch relaxation account for all seven bytes.

The read-only baseline link in `.analysis/infinite-ex-input/allocation/`
reproduces all 89 complete ordinary owner bodies, PDB contributions,
linked-field inventories and PE relocation footprints. All six register
allocation/NColor/PreEncode walks terminate completely. The type value is
identified by its load from instruction offset `0x20` and its subsequent
zero/opcode comparisons.

| Value | Weighted benefits | Live cost | Priority | Register |
| --- | ---: | ---: | ---: | --- |
| Instruction pointer | 832 | -84 | 748 | EDX |
| Type | 800 | -40 | 760 | EAX |

The native contributions sum to both priorities with budget 7 and depth-1
loop weighting. The pointer gains 32 benefit points but incurs 44 more live
cost points, leaving it twelve points behind. Earlier short EAX assignments
also precede these two allocations; inspect available register regions before
attributing the full selection solely to this priority gap.

Three ordinary controls reproduce all 89 complete baseline bodies and
metadata: an accessor returning the actual instruction pointer, an explicit
readiness predicate, and a reference to the actual integer `a` field without
an early value read. All are restored. The scope covers LaserInfinite,
Laser, AnmLoaded and the newly closed Aya start; all 74 earlier local passes
survive. Factory acceptance remains `not-submitted`.

Source/native snapshots, incremental logs, complete focused reports and raw
controls are under `.analysis/infinite-ex-input/`. The allocation directory
retains the normal-exit trace, `ncolor-control.json` and
`priority-summary.json`. The restoration report is `final-restored.json`.
