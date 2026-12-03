# 東方天空璋 ～ Hidden Star in Four Seasons

Agent workflow: follow the highest-priority requirements in [AGENTS.md](AGENTS.md). Use incremental builds and focused complete-owner comparisons; prose edits need no build or audit.

<p align="center">
  <img
    src="resources/title-screen.png"
    width="640"
    alt="TH16 title artwork composited from the original title.anm textures">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH16 historical local strict-audit progress snapshot">
</p>

The chart is a historical full-audit snapshot. See the current handoff below
for later focused results; the chart does not describe the current whole tree.

This project reconstructs C++ source for the original Japanese TH16 version
1.00a executable. The source is built with the historical MSVC 2017 (v141_xp)
toolchain under whole-program optimization (/GL, /LTCG). The intended
strict comparison covers complete owned extents and relocations, but the
current candidate has not received fresh Factory-accepted Oracle results.
Similarity scores and upstream labels grant no exact credit.

## Exact target

Supply your own legal copy at the ignored path `resources/th16.exe`.

| Property | Required value |
| --- | --- |
| Version | original Japanese 1.00a |
| Size | `683,520` bytes |
| SHA-256 | `c11776019f083978e66027e7394dafb1fb9543afca986f28049a49417e341929` |
| MD5 | `cb9caf54ce5738f70086e783ec88fd2a` |
| Image base | `0x00400000` |
| Entry point | `0x0047537B` |

The pinned [thcrap version database](https://github.com/thpatch/thcrap-tsa/blob/25acfe37f0bed5008eb8b94afc3d72679fd50384/base_tsa/versions.js)
classifies this exact SHA-256 as `th16`, `v1.00a`, `(original)`; the Steam
release and patched executables have different digests.

```bash
scripts/repo-python scripts/verify-target.py
```

Original executables, game data, Ghidra projects, decompiler output, build
outputs and downloaded tools are private and never committed. The title image
above is composited from the game's own textures for identification only.

## Current status (2026-12-03)

The latest full local strict linked-owner report
(`.analysis/current-scan.json`, December 2) records
**1,100 / 1,215 exact**, **29 mismatch** and **86 incomplete**. This is the
annotated candidate comparison set; target-inventory and whole-image closure
remain separate work. It precedes the later sound count-accessor improvement
and the complete 120-byte `AsciiInf::tick` closure. No full audit was repeated
after those changes. The handoff restoration used an incremental build and a
210-owner affected comparison; failed trials are restored.

Recent complete local closures are `lzss_decompress` (`0x457f00`, 469 B),
`SoundBufferEntry::load` (`0x45e990`, 702 B) and
`AnmManager::convert_texture` (`0x46c0d0`, 2,014 B). The complete affected
comparisons and source findings are linked from the
[current handoff](docs/NEXT_AGENT.md).

The ANM interpreter (`AnmVm::run`, `0x45f980`) covers its complete 14,177-byte
extent and reviewed switch mapping with 583 bound fields (`14,142 / 14,177 B`
matched; 35 bytes differ). The ECL boss owner (`EnemyData::ecl_run_over_300`,
`0x41dcb0`) remains `21,424 / 21,408 B`; its reviewed EH and switch mappings
pass.

The older `.analysis/reference-audit.json`, `config/reference-functions.csv`
and `resources/progress.svg` retain historical checkpoints. They are not the
current full-audit totals. The [current handoff](docs/NEXT_AGENT.md)
summarizes the current build, recent closures and next targets, and the
[roadmap](docs/ROADMAP.md) orders the remaining subsystem work. Ordinary
iterations use incremental builds and affected scopes.

These local results have not been submitted to Factory. The current shared
accepted snapshot is inventory-only and returns no Oracle results. Historical
pilot receipts are separate evidence; full production closure remains open.

For the next agent, read [AGENTS.md](AGENTS.md), then the
[current handoff](docs/NEXT_AGENT.md) and
[artifact and recovery notes](docs/ARTIFACTS.md). The
[detailed 2026-12-02 notes](docs/HANDOFF_20261202.md) preserve earlier candidate
leads. Older dated handoffs are historical records; their checkpoint
hashes and measurements do not describe the current worktree.

## Project map

- [`AGENTS.md`](AGENTS.md) — mandatory session and evidence rules.
- [`src/`](src) — reconstructed game source; [`src/decomp.h`](src/decomp.h)
  holds the clearly marked compiler-context placeholders.
- [`probes/`](probes) — toolchain smoke inputs, compiler-context callers and
  opaque support kept outside the game source.
- [`config/target.toml`](config/target.toml) — target identity and PE facts.
- [`config/tools.lock.toml`](config/tools.lock.toml) — compiler, linker, SDK,
  analyzer and linked-code decoder lock.
- [`config/match-units.toml`](config/match-units.toml) — retained strict
  comparison units; [`config/frontiers.toml`](config/frontiers.toml) — the
  non-exact ratchet.
- [`docs/NEXT_AGENT.md`](docs/NEXT_AGENT.md) — current handoff.
- [`docs/REFERENCE_IMPORT.md`](docs/REFERENCE_IMPORT.md) — comparison scope and
  the reference import.
- [`docs/knowledge/`](docs/knowledge/README.md) — evidence cited by the Oracle
  review profiles and the source.
- [`docs/ARTIFACTS.md`](docs/ARTIFACTS.md) — private inputs, retained evidence
  and cleanup policy.

## Credits

This project imports candidate C++ source, names, structures, build-context
harnesses and historical toolchain research from
[johnthreekay/th16](https://github.com/johnthreekay/th16), pinned to commit
`2b846da735ac71f68b1dc74e8194c8c8d98e2869`. Credit belongs to johnthreekay and
the upstream contributors. Their original project work is dedicated under
[CC0 1.0](docs/licenses/johnthreekay-th16-CC0.txt). The game, its data and strings
remain the work of ZUN / Team Shanghai Alice; upstream also identifies its
`DSUtil.cpp` as an adaptation of a Microsoft DirectX SDK sample.

Our strict PE/MAP/PDB readers and Oracle method derive from the MIT-licensed
[TH10 reconstruction](https://github.com/N0zoM1z0/th10) and the Touhou
Reconstruction Factory series. The upstream comparison scripts are not used by
the strict Oracle.

## License

Repository-authored code and documentation are provided under the MIT License.
This does not grant rights to the original game or its assets.
