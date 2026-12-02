# Sound buffer loading inputs

`SoundBufferEntry::load` (`0x45e990`) now passes all 702 bytes and 37 linked
fields in the local strict comparison. `.analysis/sound-com-final.json`
covers the 26 SoundManager owners and a player-data guard, preserving all
23 preceding SoundManager passes and adding the loader. Factory acceptance
remains `not-submitted`.

## Device receiver and failure flow

The preceding 701-byte candidate did not use EBX, held the filename on the
stack, and reserved `0x58` bytes. Its one-byte extent deficit concealed
substantial frame and control-flow differences. The target saves the filename
in EBX and reserves `0x54` bytes.

Read `g_SoundManager.dsound` into a local pointer immediately before each
of the two COM calls. This restores EBX and the target frame. An inline getter
has the same effect, but neither form alone closes the function: both give
682 bytes, sharing the duplicate-buffer return with the final zero-return
epilogue. The retained local reads do not cache the interface across the
file-loading wait.

All six failures after the wait now jump to one cleanup label. The existing
logging stays at each failure; cleanup frees the current file-data pointer,
clears its slot and returns -1. The successful path retains its own free,
debug log and zero return. This recovers the target's common error block,
separate duplicate-buffer return and complete 702-byte extent.

Putting parsing in an inner block first gives 687/702 bytes: the flow agrees,
but the duplicate file-index spill and Lock output objects have different
homes. Declare the actual parse locals with trivial types at function scope
before the first failure jump, then assign them at their original read sites.
This permits the shared cleanup without jumping past
initializations and restores the stack-slot reuse:

| Value | EBP offset |
| --- | --- |
| Duplicate file index, later chunk size | `-0x40` |
| First sample pointer `p1` | `-0x44` |
| First sample length `n1` | `-0x50` |
| Second sample pointer `p2` | `-0x4c` |
| Second sample length `n2` | `-0x48` |

The pinned reference suggested the global COM-access distinction. The getter
and local-receiver controls independently establish its effect for this
owner; the shared cleanup and declaration scope are also necessary here.

## Evidence

`sound-com-baseline.json` records the fresh 26-owner baseline. The getter,
local-receiver, inner-cleanup and function-scope trials use the corresponding
`.analysis/sound-com-*` sources, build logs, locating dumps and focused
reports. `sound-com-function-locals.json` first records the complete loader
pass alongside the passing 708-byte `SoundManager::initialize` caller.
`sound-com-final.json` binds the final formatted source and affected scope.
All builds retain the incremental graph.
