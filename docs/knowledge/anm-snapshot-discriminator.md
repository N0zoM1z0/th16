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
