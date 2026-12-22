# Unused arguments and tail merges

Two source-level levers found on 2026-12-22.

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

## Still open

- `WinMain`: copying the fullscreen resolution into locals and writing
  `prev` before `cur` in the dialog input update leave one difference: `result`
  takes ESI in the frame loop, where the original splits it through ECX. The
  change is not committed because the 2,935-byte owner loses the exact
  `??_GUpdateFuncRegistry` EH sibling. Ternary, inline-helper, struct, array,
  `else` and `break` forms do not move the allocation.
