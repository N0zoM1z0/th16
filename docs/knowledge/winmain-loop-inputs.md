# WinMain loop and restart-status inputs

## Retained baseline

The complete local owner at `0x459830` has 2,919 bytes, of which 900 match.
The synthetic `UpdateFuncRegistry` scalar deleting destructor at `0x45a3a0`
passes all 162 bytes. Its reviewed EH identity also requires the complete
WinMain deleting caller; see [the caller proof](single-state-terminate-eh.md).

The December 3 trials compare 210 owners: the existing 111-owner sound scope
plus the annotated WinMain, GameWindow, DSUtil, AnmLoaded, AnmManagerVms and
UpdateFunc owners. The baseline reports 198 exact, 3 incomplete and 9 mismatch.
Evidence lives in `.analysis/winmain-loop-source/`; bulk images and reports
can be recovered using [ARTIFACTS.md](../ARTIFACTS.md). Sources, scope, logs
and native listings remain directly available.

`result` is initialization/frame status. After shutdown, status two requests
a restart at device creation. WinMain itself returns zero; do not model
`result` as its final process return value.

## Rejected whole-loop boundaries

The [December 2 handoff](../HANDOFF_20261202.md) already records three useful
input changes: use the instance parameter directly, write input history in
previous/current order, and read fullscreen dimensions before changing window
style. They produce 2,935 bytes together and remain private trial inputs.
The December 3 variants combine these changes with a forced-inline whole-loop
helper taking the message and restart status by reference. An early helper
return falls through to the original teardown in the caller.

| Source/report prefix | Complete WinMain extent | Observation |
| --- | ---: | --- |
| `loop-output-reference` | 2,935 | Original initialize assignment, frame stores and shared guard keep status in ESI |
| `loop-local-status` | 2,903 | Scoped initialization and per-branch frame status obtain ECX and the shared exit, but change cached imports |
| `loop-shared-peek` | 2,903 | Passing a typed PeekMessage pointer into that helper does not recover the missing cache |
| `loop-joined-status` | 2,935 | A single conditional frame expression and shared guard return to the larger form |
| `loop-shared-device-status` | 2,935 | Reusing cooperative-level HRESULT for frame status has the same extent |
| `loop-message-else` | 2,903 | Wrapping frame work in the message branch's else preserves the smaller form |

The target caches ShowCursor in ESI and PeekMessageA in EDI. The 2,935-byte
forms retain those import choices but keep frame status in ESI. The
2,903-byte forms recover ECX frame status while caching ShowCursor in EDI
and calling PeekMessageA through its import slot. Helper boundaries alone
do not recover both requirements.

All six reports change only WinMain and the dependent deleting-destructor
result; the other 208 owner results, extents, matched-byte counts and reported
first differences survive. Each trial reports 197 exact, 5 incomplete and
8 mismatch because the changed caller extent invalidates its own comparison
and the sibling proof. No EH rule was relaxed.

All trial source is restored. `.analysis/handoff-restored-20261203.json`
reproduces every baseline owner result and the retained raw text. The next
source investigation must explain status lifetime and imported-function
allocation together while preserving the complete 2,919-byte caller.
