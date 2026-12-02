# Reconstructed source

The pinned johnthreekay/th16 import is the starting candidate. Reconstruction
changes are maintained in this tree. `config/reference-sources.csv` records
the original imported paths and hashes, not hashes of the current files.
The independent reference checkout remains under ignored `_reference/`.

## Layout

Game implementations and headers live here. Compiler-context callers and
opaque support live in `probes/reference-harness/` and
`probes/reference-support/`; they are not game-function implementations.
`config/reference-sources.csv` and the build driver retain the translation-unit
order and provider graph. Moving source or changing header boundaries changes
compiler inputs and needs the affected consumer comparisons.

The `FUNCTION` and `GLOBAL` annotations bind candidate entries and data to the
original inventory. Their presence does not establish matching code. Complete
PE/MAP/PDB owner extents, linked fields, relocations, EH and switch ownership
are checked by the local strict Oracle.

## Maintenance constraints

Write natural C/C++ and English comments. Preserve the user-owned changes
listed in [the current handoff](../docs/NEXT_AGENT.md). Use incremental builds
and complete affected comparisons after implementation changes.

`decomp.h` contains legacy compiler-context placeholders. Existing dead-double
and `volatile` operand-order constructs have known passing consumers; they are
not evidence of the original source and must not be copied into new work.
Replacing them requires a natural source change and consumer replay. Keep
those investigations separate from routine documentation or artifact cleanup.

Local strict results, source-origin review and Factory acceptance are separate.
The shared Factory snapshot is inventory-only and has no Oracle results.
Start with [AGENTS.md](../AGENTS.md), [NEXT_AGENT.md](../docs/NEXT_AGENT.md) and
[the reconstruction knowledge index](../docs/knowledge/README.md).
