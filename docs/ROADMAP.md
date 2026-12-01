# Remaining reconstruction roadmap

Updated 2026-12-01. Start with [NEXT_AGENT.md](NEXT_AGENT.md) for current
source and focused evidence. `config/reference-functions.csv` records an older
broad comparison; `config/functions.csv` is the independent target inventory.
Neither supplies current project totals or Factory acceptance. Recheck each
selected owner against the retained incremental build.

## Execution order

The Bullet manager passes all 502 bytes and nine linked fields; wrap update
passes all 519 bytes and eight linked fields after recovering the predicate
control flow that feeds scheduling. Move update now passes all 597 bytes and
12 linked fields after restoring the shared scalar/vector state layout.
Clear-all now passes all 500 bytes and 11 linked fields after recovering the
constructed vector between its two scaling operations. Difficulty selection
now passes its complete 1,180-byte owner after sharing the cancellation exit.
The shared `zun_fabsf` helper now passes all 25 bytes and its sign-mask field
through a real double intermediate. Its ECL caller's cleanup pointer is
rechecked at EBP-`0x418` in that historical control. The retained branch-local
opcode-601 vector assignments are committed at `ef65dfc`; the complete
dispatch owner is now 21,424/21,408 bytes (candidate/target), still incomplete.
Its reviewed EH3 and switch mappings pass. The earlier 21,412-byte checkpoint
and target-sized but EH-rejected experiment are superseded.
Its private sincos helper (`0x426260`) is exact again as inline asm. See
[the math context](knowledge/math-runtime-identities.md).
The shared integer-vector addition now constructs its result through X/Y/Z
assignments. This closes `InterpInt3::step` (`0x464590`) at all 926 bytes and
six linked fields, with its interpolation source unchanged. The previous LEA
SIB difference was already ordered before native allocation; local expression
rewrites did not repair it. Preserve this shared implementation and read
[the integer-vector context](knowledge/integer-interpolator-compiler-context.md).
The two original 2D interpolation entries (`0x425570` and `0x463d40`) have
identical 757-byte bodies after rebasing their curve call. Both maintained
value-return implementations now occupy that complete extent and match
747 bytes; no exact credit is added. Naming the actual inputs to the later
curve call and constructing the returned pair recover the Hermite branch.
Only ten bytes in the acceleration X addition remain. Preserve the 1,692-byte
enemy caller and follow
[the paired 2D context](knowledge/float2-interpolator-compiler-context.md).
Historical isolated controls attribute the earlier ECL extent/Fog-slot change
to opcode 601 rather than the absolute-value helper. Use the retained
[branch-local ET_ON evidence](knowledge/ecl-boss-eh.md#2026-11-29-et_on-branch-local-vector-lifetime)
for the current owner instead of treating that old dirty hunk as pending work.
The current menu focus covers `PauseMenu::take_snapshot`, whose complete
464-byte owner matches 443 bytes after recovering the surface-copy exits, and
`PauseMenu::tick_open`, whose complete 4,676-byte owner matches 4,675. Both
remain mismatches. `Bullet::on_tick` remains open. Follow
[the compiler-context evidence](knowledge/bullet-compiler-context.md) when
choosing allocation or scheduling controls. The clear-all traces show how
first definitions and coalescing feed allocation before the final scheduler;
apply that method to Bullet tick's remaining movement branches.

1. **Bullet leaves and update loop.** Continue the remaining movement/data
   layout in `Bullet::on_tick` (`0x411e70`), together with its collision callee
   (`0x4124b0`). The read-only canonicalization trace now explains why timer
   and position operand choices change across movement-source controls;
   investigate those input values before final scheduling. Preserve clear-all
   (`0x416f40`), manager (`0x412860`), wrap (`0x415d80`) and move (`0x415f90`)
   updates. Compare every annotated owner in `src/BulletManager.cpp` after a
   retained change, including helper callers. Shared transform-state changes
   also require the complete Laser and LaserLine consumer scopes.
   The integer-interpolator closure demonstrates that a shared aggregate's
   result construction can determine a distant operand order even when its
   consumer's formula is unchanged. Check the relevant vector implementation
   alongside those input lifetimes before further expression substitutions.
   Keep the two 2D interpolation entries together. Their Hermite code now
   agrees after recovering real curve-call inputs and returned-pair
   construction. The remaining acceleration X ADD sorts a copied initial
   field (`0x131a0`) behind its velocity read (`0x18008`). Follow that field
   and SDK receiver in the current source context. Source ordering is
   rebuilt by OptTree and OptLeftWeightTree after FactCanonSort; observing
   just one sorter misses later decisions. Preserve the whole-vector
   snapshot and compare the complete pair and caller together. The later
   field-origin observer confirms this is X of the actual eight-byte `_tmp`
   (source ordinal 6). Component references repair the local ADD but disturb
   velocity/Hermite code and extend the owner to 758 bytes; snapshot assignment
   is neutral. Follow actual field/receiver definitions before repeating those
   controls.
2. **Menu control flow and real local lifetimes.** Follow the remaining
   temporary/rectangle stack placement in `PauseMenu::take_snapshot`
   (`0x43ef20`, 443/464 matching bytes) alongside the Bullet collision packing question.
   Preserve its surface-copy exit helper. Revisit `PauseMenu::tick_open`
   (`0x43f980`, one remaining copy SIB byte) from
   [the compiler-context finding](knowledge/pause-menu-compiler-context.md).
   Preserve `TitleInf::do_difficulty_select` (`0x44fe20`, 1,180-byte local
   pass): its shared cancellation exit restores the load address before the
   switch table without changing target ownership. Follow
   [its compiler context](knowledge/title-menu-compiler-context.md) when
   examining shared tails. `TitleInf::do_title_screen` (`0x44b5f0`) remains
   3,899/3,964 bytes: the validated compiler trace packs 27 objects into three
   colors, while the target uses four distinct slots. Its first four returned
   handles do not have the snapshot's extended alias lifetime. Local value,
   reference, reset and helper controls do not repair it; retain the restored
   source and the evidence in the title context instead of repeating them.
   The `TitleInf::on_tick` caller and `do_practice_stage_select` (`0x450ef0`)
   have now been observed together. The selector's 1,292-byte candidate uses an
   EBX-based alignment prologue, while the 1,232-byte target uses EBP and an
   aligned ESP frame. Hiding the caller's weight-2 creation edge fixes its
   prologue but leaves the selector at 1,220 bytes and regresses the key-config
   cursor. The native reference weights are zero; the target's selecting source
   property remains unknown. Preserve the restored group. The phase trace of
   `do_replay_save` (`0x453c10`) now identifies the late displacement fold in
   `PpSsaAddImmed`. Its earlier invariant regrouping already exists at
   AddrModes entry: `(Scorefile - initial_source) + field_offset`, unlike the
   target's field addition before subtraction. Trace the loop/address
   expansion inside OptPureExpr within `OptFuncExpr` immediately after
   GlobalOptimize, using source location 0xa9. OptBuildTree expands the field
   definition; FactCanonSort and OptFinalPeeps regroup the three operands.
   The earlier loop-address constructor still preserves the target's grouping. The complete 1,432-byte candidate still fails the
   reviewed switch mapping. Combining the two menu source units in either order
   does not repair its copy or the caller/selector frame sizes.
   Resolve its folded destination offset and BOMB store together before
   claiming the owner. `do_score_name_entry` (`0x4532f0`, 1,460 B) now passes
   local strict comparison (`65bee27`) after replacing wrapper `create_effect`
   calls with direct `title_anm->create_effect(...)`, and `do_player_data`
   (`0x452330`, 2,304 B) now matches target size and alignment (2 bytes remain
   in the vectorized cheat-key OR loop). Do not introduce dead arithmetic or
   dummy locals for stack alignment.
   `Ending::initialize` (`0x4191f0`) offers another measured lifetime question:
   its 593-byte body has seven diagnostic differences, all in the frame and
   local displacements. StackPack merges the draw allocation temporary with
   later ANM and script VM storage, while the original uses a separate slot.
   Value initialization, a separate draw pointer and a real factory helper do
   not recover it. Read [the Ending context](knowledge/ending-initialize-compiler-context.md)
   and review its complete EH graph after a justified source change. Ending
   and `StageInner::run_std` each remain incomplete on an EH field; Stage also
   has substantial body differences. Neither is a binding-only closure.
3. **Large ECL dispatch.** Preserve the committed branch-local opcode-601
   vector assignments (`ef65dfc`). Compare
   `EnemyData::ecl_run_over_300` (`0x41dcb0`) as one complete owner, including
   its three switch tables, opcode map and EH cleanup. Work through movement
   cases, bullet positioning and laser cases using the retained case traces.
   The complete owner remains 16 bytes longer than the target. Earlier
   scalar/vector controls locate effects beyond that case, but their extent
   reduction and Fog slot describe the older checkpoint. Use the current
   complete build when interpreting local deltas; the absolute-value helper
   did not cause that historical ECL change.
   Keep target switch mappings independent of candidate offsets. Partial case
   improvements do not establish a matching dispatch owner.
   The preserved vector context also changes opcode 416 and later alignment;
   its 150-byte movement region already has the target extent. Follow the
   branch-local Y/Z and slot-address lifetimes in 601 together with the complete
   owner rather than restoring the scalar form just to recover its length.
4. **Projectile and collision owners.** Continue `LaserLineInf::run_ex`
   (`0x431fe0`) from its compiler-trace note, then remaining laser, infinite
   laser, bullet, player-shot, bomb and collision candidates. Prioritize
   `sht_on_tick_laser` (`0x446260`) and
   `BombMarisaAInf::cancel_bullets` (`0x40fe80`) when evidence explains their
   missing alignment. Resolve shared helper consumers together.
5. **Remaining subsystem candidates.** Take one translation unit at a time:
   ANM loading/rendering/callbacks, player/enemy/item/GUI, stage/game/replay,
   then sound/file/score/text/window/runtime helpers. Within each unit, close
   reviewed-boundary or linkage gaps before changing already matching code.
   The ledger supplies the individual remaining functions; do not treat a
   reference annotation or similarity score as a completed function.
   The GUI frontier now has an independently recovered 896-byte notice extent,
   replacing Ghidra's 24-byte dispatch prefix; its candidate remains 888 bytes.
   Investigate notice, score and season gauge with their actual callers and
   effect providers. The guarded C2 observation reproduces all 47 selected
   owners and finds zero native reference weights in both frame walks.
   Flag-width, direct-creator and score-callback controls do not repair this
   group. Preserve the 945-byte GameThread tick and 236-byte world creator;
   see [the GUI context](knowledge/gui-compiler-context.md).
   The global observer places score's final alignment flags in
   `CgNewDoubleAlignDecision`. Removing notice's old placeholder loses three
   caller passes; hiding the lookup or GameThread definitions does not recover
   the group. Preserve the restored source and follow the real weighted call
   graph and compilation-unit boundaries.
6. **Inventory closure.** Reconcile target functions absent from the imported
   candidate ledger, recover their ownership and source, and compare their
   complete extents. Only after source and ownership closure is a clean build
   and broad milestone replay useful. Whole-image and runtime validation remain
   later work, not consequences of matching selected functions.

## Iteration and checkpoints

Treat this ordering as a starting point, not a requirement to tune each
function in isolation. When several differences suggest a common compiler
cause, follow the real caller/callee graph, shared definitions and source
lifetimes before rewriting the visible instruction site. TH09's
`docs/RE_WORKFLOW.md` compiler-context procedure and TH10's ECL subroutine
entry investigation in `docs/KNOWLEDGE_BASE.md` are useful methodological
references. Their VC7.1 offsets and thresholds do not apply to TH16's v141 C2.

For a stubborn difference, keep the full carrier and ordinary build inputs,
then use a private control that hides one real callee definition or observes
C2 pass entry/return. Trace the competing live ranges through allocation and
scheduling; an early source load need not survive to the emitted instruction.
Confirm that a read-only debugger link reproduces the ordinary complete owner
before relying on the trace. Diagnostic compiler modifications and alternate
visibility controls are not acceptance evidence.

Use `scripts/build.py` without `--clean`, then repeat `audit-reference.py
--address ... --json .analysis/...json` for the affected complete owners.
Diagnostic disassembly can explain a difference but cannot relax extent,
relocation, EH or switch requirements. Keep useful unsuccessful experiments
under ignored evidence and retain only justified source changes.

Record the result and next unresolved question in `docs/NEXT_AGENT.md`.
Checkpoint coherent changes using the user's requested commit prefix. Push only
when requested. Refresh broad ledgers at a justified milestone; routine focused
iterations do not require a full audit or cold replay.
