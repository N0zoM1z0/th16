# Rectangle corner allocation

The current scalar source for `AnmManager::draw_rect` (`0x468c70`) produces
835 bytes against the independent 843-byte target. `draw_rect_outline`
(`0x468fc0`) produces 863 against 869. Neither owner passes the local strict
comparison. The 2026-11-30 controls below retain the original five passing
owners in the eight-owner `AnmPrimitives.cpp` scope. Source experiments are
restored; evidence remains in `.analysis/rectangle-corners/`.

## Constant references describe allocation here

Both baseline x87 blocks already agree with the target: cosine is stored at
EBP-8 and sine at EBP-4. The previous source TODO claiming exchanged homes was
stale. In the filled rectangle, the first floating-point differences start
after that block, at constant loads and the X-anchor switch.

The target caches **negative** half (`0x49471c`, bits `0xbf000000`) and uses
positive half (`0x49449c`, bits `0x3f000000`) as the memory operand of the two
centered-coordinate multiplies. It also caches the sign mask (`0x494890`).
The baseline caches both half constants, increasing register pressure across
the two switches. Two X values spill into dead argument slots, and the sign
mask is loaded again. The target keeps all four X coordinates in registers
and later reuses the height argument's EBP+8 home for a Y coordinate.

Consequently, the different memory-reference counts reported by `constdiff.py`
do not establish a wrong arithmetic literal. Read the constant bytes and the
register uses before changing signs. `target-fill.txt`, `target-outline.txt`
and the restored owner dumps preserve the native instructions, including the
full owned extents.

## Source controls

Each row below changes only the filled rectangle, except for the separately
identified outline-copy controls. Reports use the listed private stem.

| Filled-rectangle source | Bytes | Evidence stem |
| --- | ---: | --- |
| Baseline eight scalar coordinates | 835 | `baseline`, `restored` |
| Four `Float2` corner objects | 849 | `float2-corners` |
| Interleaved scalar declarations | 835 | `interleaved-scalars` |
| Four `Float3` corner objects, using XY | 832 | `float3-corners` |
| Center coordinates written as division by two | 835 | `half-division` |
| Negative centers divided by negative two | 835 | `signed-half-division` |
| Named constant half, negation before multiplication | 835 | `named-half` |
| Mutable half with the same expressions | 814 | `mutable-half` |
| Centered Y assigns top before bottom | 835 | `top-first` |
| Reverse all coordinate assignment chains | 838 | `chain-direction` |
| Assign right X coordinates before left | 837 | `right-first-memcpy` |
| `Float3` corners with sine declared before cosine | 832 | `float3-sincos-whole-position` |

The `Float2` objects introduce an EBX-based aligned frame. `Float3` preserves
the normal EBP frame and the target's X-register/Y-spill pattern, but exchanges
the trigonometric homes and still caches both halves. Swapping the sine and
cosine declarations does not repair those homes. The mutable half combines
each pair of centered multiplications into one multiply and a sign XOR, unlike
the target's two multiplications.

The outline target closes its strip with an eight-byte `movq` load/store.
Replacing the current `D3DXVECTOR2` assignment with an eight-byte `memcpy`
still produces two integer copies and 863 bytes (`right-first-memcpy`).
Assigning the entire position instead produces a 16-byte `movups` copy and
859 bytes (`float3-sincos-whole-position`); its later Z/W stores remain.
Neither copy control is retained.

The switches have no default initialization. Keep that uncertainty explicit
when considering a representation with fewer independent coordinates; the
native fallback paths participate in allocation even though the valid anchors
are center, start and end. Further work should follow constant promotion and
corner coalescing inside the compiler, or a supported corner data layout,
instead of repeating algebraically equivalent half expressions. Complete
owner comparison remains necessary; no new exact owner is claimed here.
