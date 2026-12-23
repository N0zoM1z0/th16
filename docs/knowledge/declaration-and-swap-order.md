# Declaration, swap and write order in float-heavy functions

Operand order inside one expression is usually canonicalized, but these source
orders do reach the output. All were found on the collision predicates
(`Collision.cpp`), and `collision_segment_intersection` (`0x403ec0`) became
exact with the last two.

- Swapping two parameters as `t = b; b = a; a = t;` and as
  `t = a; a = b; b = t;` allocate differently. The first form is the
  original's and moved `0x4049c0` from 380 to 429 matching instructions.
- Declaring `dy` before `dx` moved `0x403ec0` from 135 to 214 of 216, although
  the two initializers are independent.
- The order of the element writes in an unrolled loop matters: writing the
  first rectangle's x and y before the second's moved `0x4049c0` from 328 to
  380.
- Two branches that both end in `return 1` should reach one shared `return`
  (`if`/`else`), or the return value is materialized before the branch.

## Sweeping for these

Swapping adjacent independent statements, flipping a comparison
(`a < b` to `b > a`), rewriting `a += b` as `a = b + a` and inverting an
`if`/`else` were tried across all non-exact owners on 2026-12-22 and 23. Swaps
gave most of the gains, up to 28 instructions in `TextHelper::bleed_color`.
The effect is local and unpredictable, so score each owner separately.
