# Unused arguments and tail merges

Code generation levers found on 2026-12-22.

## A constant passed to an unused parameter is still pushed

`Globals::collect_extend`, `collect_bomb_fragment` and `collect_season_item`
ignore their argument. The original `ItemManager::on_tick_body` pushes ECX at
all three call sites; passing `0` gives `push 0`. Passing any non-constant value
(`item->item_type`) gives `push ecx`, and the callees stay exact. Removing the
callees from `/INCLUDE` instead drops the parameter and `ret 4` from them.

## A store to memory scheduled after the argument pushes blocks a tail merge

`ecl_run_over_300`'s `angleToPlayer` ends with
`push 0; mov ecx, edi; movss [slot], xmm0; call get_float_arg_ptr`. A plain
`f32` result is stored before the push, so `diffF`'s easy case merges into that
tail. Storing into the function-wide `planar.x` scratch gives the original
order, and all four `diffF` cases stay separate. A block-local `Float2`,
`ZunAngle`, array or `const f32 &` helper does not.

## Object order decides whether a caller knows a parameter is dead

`EnemyManager::allocate_new_enemy` sits in a recursion cycle with its callers.
With `BulletManager.obj` ahead of `Enemy.obj`, the inlined stage restart pushes
a fresh `0` for the unused argument. Linking `Enemy.obj` first, together with a
direct call in `Bullet::run_ex`, leaves `memset`'s size argument in that slot as
the original does. Without the direct call the order alone changes nothing.

A sweep moved each annotated object to the front or back of the link order
(114 of the planned moves ran). Only the two moves that undo this pair changed
any audited size or match count.

## A local for the first product sets a float sum's operand order

In `StageInner::step_fog`, `r2 - (d.x * d.x + d.y * d.y)` adds x into y's
register. Naming `d.x * d.x` in a local adds y into x's, as the original does.
Swapping the operands in the source has no effect. An extra local elsewhere in
the function can also flip unrelated commutative operations, so recheck the
whole owner.

## A helper that takes a member function's address keeps its parameters

An inline function that returned `&AnmLoaded::create_vm_front` had no caller,
yet LTCG treated the member as address-taken and stopped dropping knowledge of
its dead parameters. Deleting the helper made the direct call sites push ECX
again, as the original does.

## Accumulating into an existing operand

`LaserCurveNode::get_state` adds one velocity into the other (`b.y += a.y`,
`b.x += a.x`) and uses `b` afterwards. A separate `sum` local reads the operands
in the wrong order and assigns different slots.

## Return slots are ranked by use

In `TitleInf::do_title_screen`, a named placement slot sits below the compiler
temporaries when three calls use it and above them when two do. The original
needs three calls in the upper slot, so one byte remains: the source must give
the temporaries more weight or the named slot less.

## Where a switch loop keeps its shared tail

In a probe, case blocks are laid out in source order and the merged loop tail
follows the last case. The original `LaserLineInf::run_ex` keeps the tail after
its first case instead, and `EclRunContext::ecl_run` keeps the result push in
the ADD case. Moving the label or the shared statement does not change this.
Giving `run_ex`'s first case its own increment and bound test moves part of the
tail there; the full match is still open.

## Still open

- `WinMain`: copying the fullscreen resolution into locals and writing
  `prev` before `cur` in the dialog input update leave one difference: `result`
  takes ESI in the frame loop, where the original splits it through ECX. The
  change is not committed because the 2,935-byte owner loses the exact
  `??_GUpdateFuncRegistry` EH sibling. Ternary, inline-helper, struct, array,
  `else` and `break` forms do not move the allocation.
