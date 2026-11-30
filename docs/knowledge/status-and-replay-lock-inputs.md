# Status filling and replay callback inputs

## Preserve callback selection across the lock

`ReplayManager::~ReplayManager` (`0x447c80`) now captures each callback in its
null check and passes that value to `unregister` after entering the registry
lock. The original loads the tick, fast-forward and draw pointers into EBX at
offsets `0x81`, `0xd6` and `0x11e`, respectively, and keeps each selected value
across `EnterCriticalSection`. The preceding source tested the member before
locking but read it again for the call. Waiting for the lock can separate
those reads; retaining the selected pointer recovers the original input
behavior.

The retained older diagnostic image confirms three post-lock memory PUSHes
at offsets `0xb3`, `0xfd` and `0x147`. Its complete 415-byte PDB owner and
image identity are recorded in `old-source-diagnostic.json`, with the full
body beside it. This confirms a generated input difference as well as the
two-read source pattern.

This source checkpoint remains incomplete. The original owns 416 bytes;
the preceding candidate occupied 415, while the retained snapshots occupy
437. Current C2 caches the EnterCriticalSection import in EBX and spills the
callback inputs, requiring another local word. The original keeps those
callbacks in EBX and reloads the enter import. The changed prologue also
changes two earlier loop alignments. No exact credit is added.

Giving the three branches separate scoped inputs or reusing one callback
cursor produces the same 437-byte owner. Moving lock entry into a small inline
helper is also neutral at that extent. The retained source uses the scoped
inputs without the helper. Retain the pre-lock selection when addressing the
frame and import-pointer lifetimes.

The original EH root is the complete 27-byte handler at `0x48a8e0`, followed
by five INT3 bytes. Its complete 36-byte FuncInfo at `0x49b4a4` has magic
`0x19930522`, no states or tables, and flags 5. The original frame reserves
one local word and saves EBX/ESI/EDI; the retained candidate reserves two
words. The existing saved-register empty-EH3 checks cannot certify that
different frame. No new EH binding or verifier exception is registered.

Evidence remains in `.analysis/replay-unregister-inputs/`: the original full
owner, source snapshots, owned candidate dumps and focused reports. The
`caller-scope.json` scope includes the ReplayManager unit, Scorefile/RNG
restoration, registry unregister and every located deletion caller, including
the replay-list inline creation failure path. Final evidence is
`retained-callback.json`.
That final comparison also checks all 81 Laser owners after circular-source
controls were restored: all 106 preceding passes in the 125-owner scope
survive, and the destructor's extent is the only changed verdict/size result.

## Status padding and import caching

`ScorefileStatus::init` (`0x449720`) remains 181 bytes against the 183-byte
target. The original caches EnterCriticalSection outside its padding loop;
the candidate calls its IAT slot inside the loop. Three controls preserve
the other ten Scorefile/RNG local passes:

| Control | Complete candidate | Finding |
| --- | ---: | --- |
| Name the RNG receiver | 183 bytes | Still loads the enter import in the loop; 36/183 bytes matched |
| Move the padding loop into an inline helper | 181 bytes | Same baseline result |
| Expand the RNG lock and state update directly in the loop | 181 bytes | Same baseline result |

The equal-length receiver control does not recover import caching. Its
complete strict report binds the import at offset `0x51`, inside the loop.
All three controls are restored. Sources, build logs and complete reports
remain under `.analysis/score-status-rng/`; `expanded-rng.json` additionally
checks restoration of the ReplayManager unit. Earlier exposure of the RNG
body alone does not explain the missing import cache.
