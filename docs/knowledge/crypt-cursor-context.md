# Crypt block cursors and remainder selection

The retained `zun_decrypt` (`0x402220`) and `zun_encrypt` (`0x402330`)
candidates now occupy their complete target extents, 264 and 262 bytes.
Each uses a `u8 *volatile` cursor that advances once per block, alongside an
ordinary `end` pointer used by both half-block passes. The encryption input
cursor is assigned from `end`; rereading it for the second pass would introduce
an additional volatile read. These are used pointers, with no padding locals
or compiler changes. Both owners still fail the complete local comparison.

The normal incremental comparison covers 58 owners in `Crypt.cpp` and its
direct caller units, `Arcfile.cpp`, `Scorefile.cpp` and `ReplayManager.cpp`.
All 52 preceding passes survive. The two complete mismatches have 197/264 and
190/262 matching bytes, with three bound runtime-call fields each.
Evidence and source controls remain in `.analysis/crypt-tail/`;
`volatile-final.json` binds the retained source. Factory acceptance remains
`not-submitted`.

## The missing home is a coalescing decision

The preceding ordinary candidates occupied 261 and 259 bytes. Their saved
return pointer and advancing cursor had the opposite stack homes from the
target. More significantly, the target stores the computed block end twice:
once in the cursor home and once in the now-dead step argument at EBP+`0xc`.
It reloads that separate end between the two half-block loops. The candidate
instead reloads the cursor home and omits the second store.

A read-only v141 compiler observation follows the baseline decrypt owner
through `PreLower`, `Lower`, `NColor` and scheduling. `_end` and `_out` remain
distinct through `Lower` and at `NColor` entry. At `NColor` return, the end
definitions and reads have merged into `_out$1`. The missing native home is
therefore not explained by a source statement having disappeared before
lowering. See `phases.jsonl` and `cursor-phase-summary.txt`.

Keeping the actual outer cursor volatile prevents that merger. It restores
the original return/cursor homes, separate end spill, loop alignment and
complete block-processing tail in both functions. Both normal owner dumps
agree with their target from offset `0x80` through the end after rebasing the
bound runtime calls. The remaining differences precede those loops.

## Remaining prefix

The target leaves the allocation result in EAX, clears ECX, and conditionally
clears the original EBX remainder with `cmovge ebx, ecx`. The candidate copies
the allocation result to ECX and uses EAX as a fresh zero/default result,
selecting the remainder with `cmovl eax, ebx`. Encryption also stores its input
cursor after the null guard rather than before it.

The baseline trace already contains the zero-default select after `Lower`:
opcode `0x43b` reads a copy of the remainder and a zero-initialized temporary,
and writes the latter. That form survives register allocation. Further work
should follow conditional conversion into this select, together with the
allocation-result lifetime, rather than trying to fix the final scheduler.

## Focused controls and probe boundary

The small diagnostic link uses the normal pinned flags, keeps both original
symbols, and supplies opaque non-LTCG implementations of the three runtime
calls. Linking the current ordinary block-end object this way reproduces both
complete ordinary bodies. PDB contribution extents agree, and each direct call
binds to the same `malloc`, `memcpy` or `free` symbol. Only those call displacements
are rebased for this diagnostic comparison (`probe-control.json`).

A separately compiled copy of the block-end source also reproduces those
bodies (`probe-block-end-copy`). The read-only compiler link reproduces the
original scalar probe bodies, including extents and the same three calls;
all eight phase walks terminate without truncation (`phase-control.json`).
These controls support using the probe to investigate code generation. The
normal strict owner comparison decides whether a retained source passes.

Rejected controls include a saved return pointer with the parameter itself
advanced (288/263 bytes in the normal build), independently updating a named
block end and cursor (261/259), early or parameter-based remaining counts,
named quarter-block inputs, allocation assignment chains, named key inputs,
postincremented byte cursors and read-only input pointers. Most preserve the
decrypt extent; several substantially change encryption allocation. Replacing
the tail branch with a ternary or conditional subtraction can also happen to
give a 262-byte encrypt owner while changing much of its prefix. None passes
the target body comparison. Probe sources, owned bytes and disassembly retain
the individual controls.

The named block-end control changes encryption registers despite retaining
its extent and incomplete verdict. A report comparison that prints only
verdict, size and matched-byte totals cannot establish identical code for two
incomplete owners; use their complete bytes when validating a compiler probe.
