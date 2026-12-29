# `packages/engine`

**Status:** Planned — Phase 5

## Purpose

Lightweight game and simulation runtime layer for Blood.

## Planned contents

- Fixed-timestep update loop with interpolated rendering, frame timing and vsync control
- ECS (archetype or sparse-set), scenes and serialization
- Job system built on Blood structured concurrency
- Asset pipeline (textures, audio, shaders) and hot reload

See [PLAN.md §4.4](../../PLAN.md#44-engineruntime).
