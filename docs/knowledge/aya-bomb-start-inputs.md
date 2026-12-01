# Aya bomb first-animation input

`BombAyaAInf::begin` (`0x40e780`) now passes its complete 578-byte owner
and 23 bound linked fields in the local strict comparison. Capture
`player->anm_file` as `primary_anm` immediately after the sound call, then
use that receiver for the primary VM creation. This recovers the target's
player-in-ESI / position-in-EDI assignments, delayed EDI save and sound-ID
push after the first horizontal-scale multiplication. Keep the primary VM
lookup through `get_vm(anm_id)`.

The preceding candidate matched 500/578 bytes. Its position pointer used
ESI and player used EDI, with the sound ID pushed before the position copies.
The read-only baseline link under `.analysis/aya-bomb-input/allocation/`
reproduces all 128 complete ordinary owner bodies, PDB contributions,
linked-field inventories and PE relocation footprints. All six register
allocation/NColor/PreEncode walks terminate completely.

Both pointers take the single-block priority path:

| Value | Scoring first / last point | Priority | Register |
| --- | --- | ---: | --- |
| Bomb position | 9 / 40 | 149 | ESI |
| Player | 7 / 44 | 143 | EDI |

The observed common base is 180, minus each point span. Player's first
point later becomes 10 on the same lifetime record while retaining priority
143; use the scoring input when following that cost. At NColor return,
the origin argument is pushed before the player animation-file load.
PreEncode later schedules that load before the push. Binding the actual
animation receiver resolves the complete emitted owner; the passing input's
new priority values have not been traced.

Three ordinary controls reproduce all 128 complete baseline bodies and
metadata: a position-copy/value-return helper, a helper owning sound and
primary-VM startup, and a Player reference instead of its pointer snapshot.
An explicit early position pointer still matches 500/578 but changes the Y
store's address base. All four controls are restored.

The focused scope includes every annotated Bomb, BombMain, BombSub,
ScreenEffect, SoundManager and AnmLoaded owner, including the virtual start
caller. All 121 preceding passes survive and Aya start becomes the 122nd
local pass. Factory acceptance remains `not-submitted`.

Evidence is `.analysis/aya-bomb-input/`: source/native snapshots, incremental
build logs, `primary-receiver.json`, the final report `exact-final.json`,
and the three complete raw controls. The allocation directory retains the
normal-exit observer, `ncolor-control.json` and `pointer-priorities.json`.
