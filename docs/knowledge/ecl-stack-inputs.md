# ECL stack-value address inputs

`EclRunContext::get_int_arg_given_value` (`0x473e40`) has a complete
175-byte original owner. An entry-rooted walk reaches all 62 instructions
and four returns; the next entry is `0x473ef0`.

The current natural C++ candidate owns 166 bytes. Its instruction lookup,
variable-mask test, local-address branch, stack-index range check, global
fallback, integer return, and caller are stable. The focused linked-PE audit
at `.analysis/ecl-argument-input/checkpoint.json` reports the 518-byte
`EnemyData::ecl_enm_create` caller exact and the selected helper incomplete
because its complete PDB contribution is 166 rather than 175 bytes.

## Remaining compiler difference

The original stack branch forms one relative value address in this order:

```text
mov eax, [this + 0x100c]       ; stack_offset
lea ecx, [value * 8]
add ecx, 4                     ; value field within the 8-byte entry
add eax, ecx
mov ecx, [eax + this + 0x0c]   ; raw value
mov al, [eax + this + 0x08]   ; tag, four bytes before value
```

The current candidate instead folds the offset into the memory operands:

```text
mov eax, [this + 0x100c]
lea eax, [eax + value * 8]
mov ecx, [eax + this + 0x10]
mov al, [eax + this + 0x0c]
```

Both address the same 8-byte tagged stack entry, but they are not the same
machine code. The remaining work is specifically to recover the original
compiler's separate `index * 8`, `+ 4`, and `stack_offset` operations while
keeping the natural C++ value/tag accesses and the original integer ABI.

## Controls already explored

- A shared integer result recovers the original ECX/AL conversion and return
  shape, but the compiler still folds the address.
- Explicit integer offsets, an inline offset helper, a pointer to the value
  member, a byte-pointer view, and both pointer-addition orders still fold
  the `+4` into memory displacements.
- A by-value `EclStackItem` parameter keeps the caller exact but produces a
  158-byte helper and different register allocation; it is not the current
  candidate ABI.
- A `float` parameter changes the caller to 542 bytes and is rejected.
- A `float` local gives a 165-byte helper but emits SSE loads and a different
  conversion sequence.

All of these are compiler experiments, not exactness claims. The current
source retains the natural integer parameter and computes the stack value
offset as `stack_offset + value * sizeof(EclStackEntry) + offsetof(value)`.
It then reads the raw value and tag through context-relative byte addresses.
The compiler still folds the `+4` into the final memory displacements. The
initial uncommitted union-signature experiment is preserved as
`.analysis/ecl-argument-input/initial-dirty.patch`; it was not silently lost
or committed as a result.

Do not move to the next function until this 175-byte owner is exact. Continue
with focused incremental builds and compare only this owner plus its direct
caller; do not run a full cold replay for these source controls.

## MSVC 14.10 C2 runtime observations

The pinned compiler is the repository's MSVC 14.10.25017 x86 `c2.dll`
(SHA-256 `3ca2a4f245e00b4535e6b6845274ea064a68f68d89b0339a71f2f0f73e0d7458`). Ghidra
analysis of that exact DLL identified the pre-register-allocation SSA path and
the final-lower / stack-allocation path. A Wine GDB-proxy run of the actual
incremental link reached both internal functions:

- `FUN_50f1240e` at the pre-register-allocation SSA stage.
- `FUN_50eb1018` in the final-lower / stack-allocation path.

The C2 image is loaded at a different runtime base under Wine, so runtime
breakpoints must be relocated from the Ghidra image base (`0x50d60000`) using
the loaded `.text` address. The successful trace used the actual linked C2
module, not an unrelated compiler copy.

The first observed pass context had a UTF-16 pointer at `context + 0x20`, but
that buffer is the link command line containing the full list of LTCG input
objects; it is not a per-object filename. `context + 8` leads to a linked list
of C2 work items. The first observed list had two nodes; each node's `+0x1c`
and `+0x20` fields point to further C2 objects. Their relationship to source
symbol names is not yet established, so they must not be treated as function
identity evidence.

GDB 15's Wine remote multi-thread step-over path can assert in
`finish_step_over` when a breakpoint auto-continues across worker threads.
One-shot software breakpoints that stop and disable themselves are stable.
A manual `stepi`/re-enable loop was not stable and caused a Wine-side fault;
do not reuse it as a filtering mechanism. The next useful debugger target is
the C2 function/work-item metadata reached through the list nodes, not the
link command-line string.

## 2026-12-14 — shared expression-stack operations

The earlier integer getter boundary issue is resolved locally by the retained
`EclStack::peek` implementation (175/175 bytes at 0x473e40). The four
argument-pop routines now call the existing typed `pop_int` and `pop_float`
operations instead of repeating their stack updates and conversions.
The float getters at 0x473d40 and 0x473ef0 also use `peek`, with the original
float-to-byte-offset conversion. Their complete 244- and 229-byte owners
retain local exact comparisons. For the direct integer getter at 0x473c90,
the same peek form produces 181 bytes instead of 172; retain its existing
entry-relative access.

The r73 ordinary XY pointer change preserves every byte of the upper
interpreter at 21,408 bytes. The scalar Z accumulator is neutral; the
direct-component variant gives 21,404 bytes and a 150-byte 416/417 arm,
but changes the native sequence and loses the restored whole-owner extent.
The vector addition variant gives a 157-byte arm. Neither is retained.
The r74 ordinary call_sub stack-offset reference gives 607/632 bytes,
down from 611, and loses two aligned instructions (136 to 134 of 177).
The ordinary grouped-enemy do/while traversal gives 313/305 bytes,
with poorer alignment. Both are restored.

The final r75 79-owner Enemy/ECL comparison preserves 71 exact, seven
incomplete and one mismatch; both large interpreters and call_sub retain
their complete native bodies. The reports, trial sources and builds remain
in .analysis/gpt-web-20261214-r73 through r75. No new complete exact owner
is claimed.

## 2026-12-14 — typed interpolation and expression stack operations

The saved interpolation loop now walks `EclLocation` records directly,
rather than copying two fields through a byte cursor. All 26 ECL and
associated enemy owners retain their previous local results. Reusing
`pop_raw` for MULF/DIVF's payload preserves the lower interpreter's extent
and case diagnostics. The common integer expression writeback now uses
`EclStack::push_int`, like the other integer pushes. The complete lower
owner reaches the target 7,046 bytes (previously 7,042); 39/67 primary
case starts agree rather than 22/67, with mean absolute drift 12.15 rather
than 12.52. The reviewed switch mapping still fails. The EQF and NEQF
arms shrink from 146 to 142 bytes and the POINT_ROTATE arm's normalized
instruction alignment regresses, so the extent and dispatch improvement
is a tradeoff, not a complete match. The other 25 scoped owners retain
their verdicts and extents, including 22 local exact owners.

The local integer-address accessor experiments lose both direct integer
getter passes; the range-for visibility loops regress the upper owner;
ordinary origin flag reads and the call-frame push variants also regress
case or instruction alignment. Those controls are restored. Evidence and
trial sources are in `.analysis/gpt-web-20261214-r88/`, including
`typed-location-scope.json`, `typed-push-expression.json` and the
corresponding case reports. No Factory acceptance is claimed.

The direct integer getter and pop getter now read the existing
`EclStackItem::i` member at the local byte address, preserving the original
base-address calculation order. Unlike routing that address through
`local_word` or the local-pointer accessor, this keeps both complete owners
raw-equal: 172/172 at 0x473c90 and 171/171 at 0x473fe0. The final 26-owner
report `local-word-address.json` preserves all verdicts, extents and
matched-byte counts from `typed-push-expression.json`. Explicit ANM
screen-copy manager receiver variants give 118/119 bytes and are restored
(the 121-byte baseline remains). No new exact owner is claimed.

## 2026-12-14 — r89 operand representation and payload writes

ADDF and SUBF now publish their existing raw payload through `push_raw`.
The lower interpreter retains its 7,046-byte extent and 39/67 matching
primary starts. Its 175-byte POINT_ROTATE (opcode 90, not FLOAT_TIME)
span recovers full normalized instruction alignment; ADD and NEQ also
improve from 0.7059 to 0.7451 and 0.8462 to 0.9231, respectively. EQF
and NEQF remain short, and reviewed switch ownership still fails. Applying
the same write to NEGF in combination, or to the other tested float
operations, regresses integer comparison cases and is not retained.

The call decoder now uses a readonly view of the argument area for both
the byte-addressed type tags and aligned payload words. This preserves
the complete candidate bytes of `call_sub` and both ECL interpreters.
`EclStack::peek` copies the integer payload into a typed scalar before
converting it to a float and publishing the result. The reverse conversion
retains its previous source because the analogous scalar-copy control
reduces the integer given-value getter to 168/175 matched bytes. Both float
getters and the integer getter retain their local exact results in the
retained version.

The final incremental report `final.json` in
`.analysis/gpt-web-20261214-r89/` compares 88 affected and guard owners:
75 exact, eight incomplete, five mismatch. All prior scoped verdicts,
extents and matched-byte counts are preserved. The source trials and
case reports are in the same directory. No new complete exact owner or
Factory acceptance is claimed.

## 2026-12-14 — r90 shared float stack payload operations

`EclStack::push_float` publishes the raw payload through `push_raw` and
`EclStack::pop_float` obtains it through `pop_raw` before the existing tag
conversion. Each checkpoint retains all 26 complete scoped raw owner
bodies, including 22 exact owners. The lower interpreter keeps its
7,046-byte extent and 39/67 primary starts; the upper interpreter remains
21,404 bytes. No new exact owner is claimed.

Applying the shared raw operations to integer pushes or pops regresses
comparison cases. The alternate float payload memcpy conversion loses
local exactness for the two 229-byte float pop owners. Explicit second
operand tag branches for EQF/NEQF expand the lower owner to 7,122 bytes and
reduce matching primary starts to 22/67. These controls were restored.
The trial snapshots and reports are in `.analysis/gpt-web-20261214-r90/`.
