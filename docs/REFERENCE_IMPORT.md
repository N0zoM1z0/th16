# Reference candidate import and strict comparison

Candidate source comes from
[johnthreekay/th16](https://github.com/johnthreekay/th16/tree/2b846da735ac71f68b1dc74e8194c8c8d98e2869).
The pinned target is the same original Japanese v1.00a executable. Source paths
and upstream SHA-256 hashes are recorded in `config/reference-sources.csv`.
The original clone remains unchanged under `_reference/`.

## Local layout and build

Game C++ and headers live in `src/`. Stand-in callers live in
`probes/reference-harness/`, and opaque compiler-context support lives in
`probes/reference-support/`. These support files are not game implementations.
The source manifest preserves the upstream translation-unit order. Relative
includes in moved support files were adjusted; Japanese diagnostic comments
were translated to English. Binary string payloads remain escaped source data.

`scripts/build.py` adapts the upstream build and symbol-discovery logic to our
shared historical tools and game-owned Wine prefix. It does not import either
upstream comparator. The candidate graph retains its LTCG, non-LTCG support,
stand-in callers and `/INCLUDE` choices so their effects remain visible. This
graph is an experiment, not a recovered production translation-unit partition.

Build outputs live in `build/reference-candidate/`.
The build receipt binds source inputs, profiles and PE/MAP/PDB/function-map
hashes and records whether the full output graph was cleaned.
Use incremental builds for source iterations. Reserve `--clean` and a broad
replay for a meaningful milestone or a demonstrated dependency/cache problem.
Focused comparison reuses the current build and checks its input identity.
After a source change, build and select the complete affected owner scopes:

```sh
scripts/repo-python scripts/build.py
scripts/repo-python scripts/audit-reference.py --address 0x407900 --json .analysis/masked-switch-focused.json
```

The address is an example. Repeat `--address` for a focused batch, including
all annotated owners in the edited translation unit and known affected callers.
All independent bindings remain available;
each selected candidate still requires a complete owner. Focused output cannot
replace the canonical report, units or ledgers. Refresh those with a full audit
after a coherent milestone. Wait for linking to finish before starting an audit,
and for the audit to finish before changing its inputs.

For an already retained unit, `scripts/compare-linked-function.py <unit-name>`
replays its stored comparison; select a unit from `config/match-units.toml`.
`scripts/audit-reference.py --write-units` refreshes the canonical full report,
units and ledgers. It is a catalog-maintenance operation, not an iteration gate.
Run `scripts/run-tests.py` for relevant tooling changes. Documentation edits
need diff review without compiler or receipt refreshes.

Use `scripts/check-frontier.py --report .analysis/<audit>.json` to check a
separately saved full audit. For a focused report, also pass the frontier
addresses to check. The checker verifies coverage and input freshness before
applying the ratchet.

## Refreshing the progress chart

Reuse the current incremental build. If the source has changed, run
`scripts/repo-python scripts/build.py` first.

```sh
scripts/repo-python scripts/audit-reference.py --json .analysis/progress-audit.json
scripts/repo-python scripts/progress.py --report .analysis/progress-audit.json --svg resources/progress.svg
```

The chart uses the full audit of the annotated candidates, not a focused
`--address` report. It checks that the report belongs to the current build
and covers all annotations. No `--write-units`, ledger refresh or Factory
submission is needed. The exact bar uses original target spans for
annotated functions, so a missing candidate size does not change the
denominator. The review bar counts candidates with both a classified origin
and a completed boundary comparison.

## Independent Oracle

The Oracle reuses PE/MAP/PDB readers, complete decode coverage and linkage-field
replay from the local TH10 reconstruction, commit
`54fbd717d78537c773c8663470115cf93c558ff3`. It does not use upstream similarity,
instruction-text normalization or upstream exact labels.

The strict path requires:

- the canonical target SHA-256 and a build current with its recorded inputs;
- matching PE CodeView/PDB GUID and age, MAP timestamp and image base;
- one same-start PDB contribution belonging to the selected source object;
- the complete independent target candidate extent, dense control flow and
  no conflicting function entry inside it;
- every PE relocation and external relative branch/call field, with a unique
  symbol, fixed target address and preserved addend;
- complete byte/decode coverage, including explicitly declared trailing data.

The local link adds `/FIXED:NO` because the upstream link strips relocations.
Without the relocation table, absolute fields cannot be exhaustively identified.
This diagnostic setting is recorded in the build profile.

Function/global annotations provide explicit candidate address bindings, fixed
independently of each compared operand. Imports are bound by DLL and import
name. Single-unit replay checks the stored target and symbol against the
current function map and verifies each stored linkage against the independent
bindings used by the audit. Literal storage requires either a unique complete
payload or an explicit reviewed fixed instruction witness with its full
storage proof. Runtime identities require complete extents, pinned library
ownership and reviewed
target evidence. See [shared linkage evidence](knowledge/reviewed-linkages.md).
Explicit runtime interior CALL identities additionally require a complete
reviewed code contribution, its complete data contribution from the same
pinned producer, exhaustive fields/relocations and original call witnesses.
The current conversion profile binds two fixed interior entries without
inventing smaller PDB owners or granting runtime primary credit. Unreviewed
interiors remain incomplete. See [the complete review](knowledge/conversion-runtime.md).
Reviewed primary vftables additionally require complete PDB storage, the locator
prefix, full supported RTTI inheritance graphs, every relocated slot and fixed
callee identities. These data bindings do not grant exact credit to the tables
or their callees.
Unknown or ambiguous destinations are incomplete. The
Oracle never selects a target destination merely because it would make the
current operand match.

If a reviewed EH graph fails, its parent remains incomplete. A failed
candidate private-function proof withholds that function's binding from
callers. Independent owners can still undergo complete comparison.

Reviewed bounded switches include their entire inline absolute-address table
and alignment bytes. The original unsigned guard, indexed dispatch and all
case slots establish the full scope; the candidate requires every table and
dispatch relocation. Full byte replay includes all of those bytes. Other
indirect dispatches remain incomplete. See
[bounded switch evidence](knowledge/switch-ownership.md).

`exact` means the complete declared owner passed this local strict byte
comparison. `mismatch` means that complete comparison found a difference.
`incomplete` means ownership, boundary, decode or linkage evidence is missing.
These local results do not establish original source authorship, physical
storage ownership, whole-product closure or Factory Truth Kernel acceptance.
The isolated Factory v141 pilot accepted a complete cold replay of
`AnmManager::restore_snapshot`. The shared Web service uses the TH16
inventory adapter. See the handoff for the pilot's evidence location.

The historical per-function findings and artifact identities are retained in
`.analysis/reference-audit.json`. See the handoff for the current report.
Canonical source mappings and local match
rows are organized separately from the origin-review ledger. Source origins
remain under review even when a local code comparison passes.
The current handoff is [NEXT_AGENT.md](NEXT_AGENT.md); historical reports and
safe cleanup rules are described in [ARTIFACTS.md](ARTIFACTS.md).

## Wine PDB dependency

Full `/DEBUG` linking requires Wine's NTLM RPC helper. Without `ntlm_auth`, this
Wine 9/MSVC 14.10 combination reports `LNK1101: incorrect MSPDB140.DLL version`
even though all compiler DLL versions are correct. Supplying the helper fixed
the link and produced a readable PDB.

On this host the Ubuntu packages in `config/wine-auth-packages.csv` were
downloaded with APT and extracted without root into Factory's shared tools.
`.tools/wine-auth` selects that installation; its `bin/ntlm_auth` wrapper adds
the private extracted library directories. The helper and extracted payload
hashes are pinned in `config/tools.lock.toml`. No system service was installed
or started. The game compiler prefix uses Wine's null graphics driver.

## Attribution

Credit for the imported candidates, annotations, readable types, build-context
experiments and toolchain package research belongs to johnthreekay and the
upstream contributors. Their CC0 dedication is retained in
`docs/licenses/johnthreekay-th16-CC0.txt`. Game data and strings remain ZUN's
work; the upstream project identifies its DirectX sample-derived code separately.
The local TH10-derived Oracle tooling remains covered by the repository MIT
license. README includes the upstream project link and credit.
