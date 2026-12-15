# Snapshot discriminator scheduling

The fresh 2026-11-30 comparison of `AnmManager::allocate_snapshot_vm`
(`0x46f720`) covers its complete 235 bytes and four independently bound
linked fields. It matches 227 bytes. In the heap-allocation branch, the
target copies the next discriminator from EAX to ECX at `+0x2d` before
writing EAX to `next_snapshot_discriminator`; the candidate performs the
member write first. The eight differing bytes end at `+0x34`. The rest of
the owner agrees.

A signed or unsigned local discriminator, used for both the member write and
the output ID, changes the complete owner extent and is rejected. Splitting
the existing member update into increment and mask statements preserves
235 bytes and the same 227-byte result. All three controls are restored.

Inputs and logs are in `.analysis/anm-snapshot/`; the untouched-source strict
baseline is also included in `.analysis/ecl-anm-front/baseline.json`. These
were incremental builds and focused comparisons. Observe the competing
member-store and ID-construction values in C2's scheduler before further
source controls; a real local value alone does not recover their order.

A 2026-12-02 control computes the output ID from a local discriminator before
publishing that discriminator to the member, while preserving the two memory
writes' order. This produces 234 bytes, changes the discriminator to EDX and
uses EAX for the fallback value one. Pure-expression placement does not recover
the target's EAX-to-ECX copy. The control is restored; its source, incremental
build log, disassembly and strict result use the
`.analysis/snapshot-id-before-publish` prefix. The restored owner remains
235/227 in `.analysis/lzss-input-baseline.json`.

## 2026-12-15 — discriminator copy order

The complete 235-byte `allocate_snapshot_vm` candidate still matches
227 bytes. In the heap-allocation branch the target computes the next
discriminator in EAX, applies the zero-to-one conditional move, pushes
the allocation size, copies EAX to ECX, then stores EAX to
`next_snapshot_discriminator`. It uses ECX for the packed output ID.
The candidate stores EAX to the global first and only then copies it
to ECX. The eight differing bytes are this value-copy/store schedule;
the remaining body agrees.

The 2026-12-15 controls are restored:

- A scalar local discriminator used for both the member store and
  output ID selects EDX and produces a 234-byte candidate.
- Constructing the packed ID through the local `AnmId` bitfields
  before publishing the discriminator expands the candidate to 257
  bytes.
- Changing the output parameter from `i32 *` to `AnmId *` leaves the
  allocator at 235/227, while both `store_snapshot_of_vm` and
  `load_vm_tree` lose their previous complete local extents.

Keep the original `i32 *` output parameter and the existing bitfield
handle construction. The next useful step is to explain the actual
EAX-to-ECX copy as a source value lifetime without changing the two
callers or adding an artificial local. Focused reports are under
`.analysis/gpt-web-20261215-r120/snapshot-*`.

A further 2026-12-15 control first packs the incremented discriminator
into a local `AnmId::id`, then reads the discriminator back through
`snapshot_fields` to publish the global. This expands the complete
candidate to 247 bytes. The compiler shifts and masks the packed ID
before the global store, then writes the output ID; it does not recover
the target's direct EAX-to-ECX copy. The control is restored.
Evidence: `.analysis/gpt-web-20261215-r120/snapshot-handle-only.json`.
