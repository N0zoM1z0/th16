# Vector component order and inline null returns

Two source forms took `LaserInfiniteInf::on_tick` (`0x4352f0`) to exact.

The original loads, multiplies and adds a velocity step with the X and Y
registers in the order given by naming the Y product first:

```cpp
const f32 step_y = inner.velocity.y * g_game_speed;
const f32 step_x = inner.velocity.x * g_game_speed;
Float3 v(step_x, step_y, inner.velocity.z * g_game_speed);
position += v;
```

`operator*`, a three-argument constructor and `D3DXVec3Add` all produced the
X-first order. The same form did not fully match the similar sites in
`ItemManager::on_tick_body`.

The inlined boss lookup must `return NULL` when the boss id is zero. Falling
through to a shared `return e` leaves one conditional jump aimed at the
caller's null test instead of past it.
