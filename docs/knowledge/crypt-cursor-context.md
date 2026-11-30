# Crypt block cursors and remainder selection

`zun_decrypt` (`0x402220`) and `zun_encrypt` (`0x402330`) now pass the local
strict comparison across their complete 264-byte and 262-byte owners, with
three independently bound runtime-call fields each. Each uses a `u8 *volatile`
cursor that advances once per block, alongside an
ordinary `end` pointer used by both half-block passes. The encryption input
cursor is assigned from `end`; rereading it for the second pass would introduce
an additional volatile read. A separate remainder input and a complete tail
selection branch recover the prefix. These are used values, with no padding
locals or compiler changes.

The normal incremental comparison covers 58 owners in `Crypt.cpp` and its
direct caller units, `Arcfile.cpp`, `Scorefile.cpp` and `ReplayManager.cpp`.
All 52 preceding passes survive; the final scope has 54 local passes and four
incomplete owners.
Evidence and source controls remain in `.analysis/crypt-tail/`;
`exact-final.json` binds the retained source. Factory acceptance remains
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

Keeping the actual outer cursor volatile prevents that merger. It first restored
the original return/cursor homes, separate end spill, loop alignment and
complete block-processing tail in both functions. At checkpoint `f7046e5`, both
normal owner dumps agreed with their target from offset `0x80` through the end
after rebasing the bound runtime calls. The complete owners still mismatched
at 197/264 and 190/262 bytes (`volatile-final.json`); the final tail-selection
change closes their remaining prefixes too.

## The remainder input recovers the prefix

The target leaves the allocation result in EAX, clears ECX, and conditionally
clears the original EBX remainder with `cmovge ebx, ecx`. The intermediate
candidate copied the allocation result to ECX and used EAX as a fresh zero/default result,
selecting the remainder with `cmovl eax, ebx`. Encryption also stored its input
cursor after the null guard rather than before it.

The retained source preserves `remainder = size % block` and selects a separate
`tail` through both arms of `if (remainder < block / 4)`: the first arm copies
the remainder and the second assigns zero. This recovers the target's in-place
EBX selection and leaves the allocation result in EAX. Encryption initializes
its actual volatile input cursor before the null guard, matching that store
on both paths. The ordinary complete comparison establishes the result; the
passing source's internal select has not been traced.

Reversing that explicit two-arm branch to test `remainder >= block / 4`, with
zero in the first arm, preserves both extents but fails the diagnostic target
comparison (`tail-input-ge`). Keep the passing branch orientation
(`tail-input-less`). A direct greater-or-equal ternary also gives longer owners,
272 and 274 bytes (`ge-tail-select`); named normal or volatile quarter inputs
do not repair it.

The baseline trace already contains the zero-default select after `Lower`:
opcode `0x43b` reads a copy of the remainder and a zero-initialized temporary,
and writes the latter. That form survives register allocation, locating the
preceding failure before the final scheduler.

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
