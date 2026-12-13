# Effect creator callback copies

The current world creator (`0x418af0`) has the complete 171-byte target extent
and matches 161 bytes locally. The UI creator (`0x418ba0`) occupies 175 bytes
against the independent 180-byte target. Both differences concern the last
five callback-index copies: the candidate uses EAX and the target uses ECX.
The first, on-tick copy uses EAX in both. UI's absolute EAX loads use the
shorter A1 encoding, accounting for its five-byte extent deficit.

The 2026-11-30 read-only v141 C2 observation follows both creators through
PreLower, Lower, NColor and pre-encoding. At Lower return and NColor entry,
the six copies are separate scalar temporaries. NColor assigns them to EAX;
this is not a final encoder choice. The hidden return-buffer pointer is read
into EAX after the stores. The observed candidate therefore has no return
pointer occupying EAX across the five differing copies. That observation
does not establish the original source's lifetimes.

The diagnostic link reproduces all eleven EffectManager source owners with
their complete PDB extents and bound linked fields. All sixteen phase walks
terminate without truncation. Evidence is retained under
`.analysis/effect-copy-inputs/`: `baseline.json`, `allocation-control.json`,
the normal and diagnostic owner dumps, and `allocation-owners.jsonl`.
C2 reuses the same FUNC address for the two creators. Associate records with
the chronological entry name, as the latter file does; a final address-to-name
dictionary incorrectly attributes the world records to UI.

Three natural controls were rejected, preserving the other nine local passes:

| Control | World bytes | UI bytes |
| --- | --- | --- |
| Name the selected ANM receiver and script before creation | 175 | 172 |
| Snapshot the returned AnmId after the on-tick copy | 178 | 181 |
| Copy the remaining five contiguous indices with memcpy | 146 | 141 |

The corresponding `creation-inputs`, `callback-result` and `copy-suffix`
source snapshots, build logs, complete-owner reports and dumps are retained.
All controls are restored. Earlier loop, inline-helper, target-pointer and
struct-view controls are already recorded in the source TODO. Follow actual
return-value and callback-field definitions before repeating those forms.
Keep the opaque ANM member-pointer creator wrapper: replacing it with a
direct call previously regressed eleven other owners. No new exact owner or
Factory acceptance results from this investigation.

A fresh 2026-12-02 control makes both table receivers `const EffectData *`;
a separate control reuses one scalar temporary for the last five copies.
Both retain the 171/175-byte world/UI extents and the same register differences,
with all nine other EffectManager passes preserved. They are restored;
reports and source snapshots use `.analysis/effect-const-input*` and
`.analysis/effect-copy-temporary*`.

## Gather snapshot copy (2026-12-13)

The gather callback at `0x405fa0` now keeps the child's ID through the
conditional snapshot creation and publishes it directly into the typed
child array. This removes the separate by-value snapshot helper and makes
both modes operate on the declared array members. The complete candidate
extent drops from 164 to 151 bytes against the independent 146-byte owner.
Mode 0 still spills its loop counter and uses a separate return slot; the
retail path holds the count in EBX and uses the incoming mode slot for the
snapshot result. The target's zero-ID path also joins the writeback at a
different point. This is partial reconstruction, not a complete pass.

The incremental baseline and retained reports under
`.analysis/gpt-web-20261213/gather-{baseline,retained}.json` cover 65 owners
(callbacks, snapshot providers and the ECL/motion guards): 58 exact, four
incomplete and three mismatch in both. The gather extent is the only change
in the scoped verdicts, sizes, matched counts and rejection reasons. The
explicit cursor/countdown control retained the 164-byte extent and was
restored. Factory acceptance remains unsubmitted.
