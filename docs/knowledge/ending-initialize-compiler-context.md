# Ending allocation lifetimes and the stage linkage frontier

The 2026-11-28 focused audit leaves `Ending::initialize` (`0x4191f0`) and
`StageInner::run_std` (`0x40b3b0`) incomplete. Each has one unreviewed EH
handler field. Neither can be closed by adding a handler-address binding:
both also differ in their primary bodies. No source control from this
investigation was retained.

Evidence below lives under `.analysis/title-compiler/`. The ordinary report is
`linked-frontier-baseline-strict.json`. `capture-linked-frontier-units.py`
captures the normal audit's assembled units before its incomplete refusal;
`linked-frontier-units.json` retains Ending's 24 resolved fields and Stage's
119. The capture does not change either verdict.

## Ending's missing stack color

Ending's complete candidate and target bodies are both 593 bytes. The handler
PUSH field at `+6` remains unbound. A diagnostic comparison using the original
PUSH destination and the candidate's qualified EH static finds 586/593 equal
bytes. The seven differences are the frame allocation at `+0x13` and local
displacements at `+0xbd`, `+0xc4`, `+0xcb`, `+0xe5`, `+0xf2`, `+0x218`.
The candidate allocates `0x10` bytes; the original allocates `0x14`.
This diagnostic role mapping does not validate the auxiliary EH graph.

The read-only `trace-ending-initialize-stackpack.py` observes C2StackPack
at RVA `0x1dc019`. Its guarded link exits normally and reproduces both
ordinary owners byte for byte (`ending-initialize-stackpack-control.json`).
The trace enumerates four objects and packs them into two colors:

| Object | Source ordinal | Size | Candidate slot | Original slot |
| --- | ---: | ---: | --- | --- |
| Draw callback's `new UpdateFunc` allocation temporary | 4 | 4 | EBP-`0x10` | EBP-`0x10` |
| ANM ID return buffer | 14 | 4 | EBP-`0x10` | EBP-`0x14` |
| Protected `new EndingScriptVm` allocation temporary | 7 | 4 | EBP-`0x10` | EBP-`0x14` |
| Loading-animation position | 13 | 12 | EBP-`0x1c` | EBP-`0x20` |

The first allocation temporary has an empty interference set. In enumeration
order the other graph rows are `[1,3]`, `[2]`, `[1,3]`. The original needs a
third color separating the first allocation from the two later four-byte
objects. This is a lifetime/packing question before final scheduling, similar
to the [menu stack investigations](title-menu-compiler-context.md).

The tick callback still uses the out-of-line `create_func`; the allocation
observed here is the subsequent draw callback. `show_now_loading_inline`
creates the position and ANM return buffer. Follow those real producers,
constructor visibility and temporary lifetimes rather than adding padding.

## EH frame evidence still requiring review

The original handler is `0x48a602`, 27 bytes. It reads the cookie at node-`0x24`
and uses FuncInfo `0x49b1b0`: magic `0x19930522`, one state, unwind map
`0x49b1d4`, and final flags `1`. The map is `(-1, 0x48a5f0)`. Its 18-byte
cleanup pushes size `0xf0`, reads the saved allocation at EBP-`0x14`, and calls
sized delete. The candidate handler at `0x48a752` reads node-`0x20`; its cleanup
at `0x48a740` uses EBP-`0x10`. Both the primary and auxiliary frames therefore
need to agree before formal comparison can pass. The existing fixed
`allocation-cleanup-v1` profile does not cover this owner.

Useful rejected source controls, all built privately against the unchanged
ordinary link graph with the unmodified compiler:

| Control | Complete primary candidate | Diagnostic result |
| --- | ---: | --- |
| `new UpdateFunc()` value initialization | 593 | 586 matching bytes; unchanged frame |
| Separate used `draw_func` pointer | 593 | 582 matching bytes; same frame, extra register differences |
| Factor the draw allocation through a real factory helper | 509 | Extent differs |

Sources, recipes and results use `ending-{value-init,draw-pointer,factory-inline}`
and `ending-init-control-diagnostic.json`. Their trial binaries and PDBs were
removed during handoff cleanup; maps, source snapshots, logs and the calibrated
observer image remain. The next useful control must explain why the actual
allocation temporary is kept out of later storage reuse.

## Stage is not a linkage-only closure

Stage's 3,184-byte candidate has an unreviewed handler PUSH field at `+0x19`:
candidate `0x48a42e`, original `0x48a4be`. Its EBX-aligned frame and two-action
EH graph need independent review. Diagnostic handler-role rebasing leaves
only 1,977/3,184 equal bytes, including vector scheduling and timer differences.
Resolve the source and complete graph together; a new pointer binding would
not repair the body. `review-linked-frontier-bodies.py` and
`linked-frontier-body-diagnostic.json` retain both diagnostics, explicitly
marked as lacking EH graph validation.

## 2026-12-14 — typed STD traversal and fractional clock input

The interpreter and the label lookup share a const byte-offset instruction
accessor. The 141-byte `Stage::jump_to_label` remains locally exact; the
105-owner Stage/Player/ECL scope keeps its previous verdicts, extents and
matched counts. The clock now captures the current fractional frame before
choosing the unit-speed or scaled advance and publishes both real results at
the join. This brings `run_std` from 3,200 to the target 3,204 bytes. Both
jump-table offsets (3,084 and 3,168) now agree. The first table still has
20/21 matching starts; the second table's entries are two bytes early rather
than four. The default/timer case has a 129-byte span against 131, and its
normalized instruction alignment falls slightly (0.8308 to 0.8182). The
candidate loads the fraction earlier than the original. This is a partial
boundary and dispatch improvement, not exactness; the EH field at +0x19
remains unbound. The other 104 scoped owner verdicts, lengths and match
counts are unchanged (89 exact, 13 incomplete and three mismatch overall).

Evidence: `.analysis/gpt-web-20261214-r91/stage-shared-cursor.json`,
`stage-clock-current.json`, `stage-clock-current-cases.txt`, and corresponding
incremental builds and images. The related Player focus vector and shared
option-origin trials did not improve their native owners and are restored.
