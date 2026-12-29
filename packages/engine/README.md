# `packages/engine` (`marrow.engine`)

**Status:** Phase 5 — v0.1 implemented (zero `std.Unsafe`).

## What v0.1 provides

- `FixedStepper` + `LoopConfig` — fixed-timestep simulation loop with frame-dt clamping, substep cap, and interpolation `alpha()`
- Generational ECS: `Entity`, `World` (`spawn`/`despawn`/`is_alive` with slot reuse and stale-handle safety), and `ComponentStore<T: std.Storable>`
- Parallel job execution verified with Blood's structured concurrency (`std.tasks.par_map` over `PoolTasks`)

## Planned next

- Scene graph, serialization and asset hot-reload (reusing Blood's first-party `watch` package)
