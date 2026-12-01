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
cost points, leaving it twelve points behind. The read-only region trace
confirms how this ordering reaches the physical register selection.

The second matched link in `.analysis/infinite-ex-input/regions/` reproduces
the same 89 complete bodies and metadata, with normal compiler exit and six
complete phase walks. All 23 region/order calls have paired returns; their
bit-vector and range lists terminate without a cap or decoding error. Both
values reach the availability selector with candidate registers EAX, ECX,
EDX, EBX, ESI and EDI. The default order is EAX, ECX, EDX, EBX, EBP, ESI, EDI;
EBP is absent from the candidate vector.

Type occupies points 17–35 and selects EAX first. The instruction pointer
has ranges 15–40 and 62–64 and an explicit EAX preference, but the selector
returns EDX. Its first range overlaps the assigned type range. The earlier
short EAX temporaries occupy 14–15, 44–47, 56–57 / 68–72 and 64–65; none
overlaps the type's 17–35 range. The pointer's EAX preference is insufficient
to displace the type; candidate-vector filtering did not remove EAX first.

Three ordinary controls reproduce all 89 complete baseline bodies and
metadata: an accessor returning the actual instruction pointer, an explicit
readiness predicate, and a reference to the actual integer `a` field without
an early value read. All are restored. The scope covers LaserInfinite,
Laser, AnmLoaded and the newly closed Aya start; all 74 earlier local passes
survive. Factory acceptance remains `not-submitted`.

Source/native snapshots, incremental logs, complete focused reports and raw
controls are under `.analysis/infinite-ex-input/`. The allocation directory
retains the normal-exit trace, `ncolor-control.json` and
`priority-summary.json`. The latest restoration report is
`regions-restored.json`. Region selection is retained in
`regions/region-summary.json`, beside `regions-control.json`.

An actual `a` value capture after the readiness guards, used by both INVULN
and BLEND, produces a 184-byte owner. It hoists the argument read ahead of
the opcode comparisons, folds the pointer addition into addressing and keeps
type in EAX. The 89-owner report preserves all 74 earlier passes, but the
control is restored because the complete instruction owner still differs.
Using the existing `AnmVmFlagsLoFields::blend_mode` bitfield reproduces all
89 complete baseline bodies and metadata. An ordered INVULN/DELETE/BLEND
`if` chain instead produces 180 bytes. Both retain all 74 earlier passes and
are restored. The remaining source question is how to change the pointer/type
lifetimes without moving the argument read or changing dispatch topology;
field aliases and an early scalar snapshot have now been ruled out.
