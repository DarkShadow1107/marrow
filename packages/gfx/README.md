# `packages/gfx`

**Status:** Planned — Phase 3

## Purpose

Safe GPU rendering abstraction supporting both **OpenGL** and **Vulkan** (OpenGL first to unblock porting and the showcase, Vulkan second).

## Planned contents

- Backend-agnostic buffers, textures, shaders, pipelines and render passes
- OpenGL backend over `sys/opengl` (first)
- Vulkan backend over `sys/vulkan` (second)

See [PLAN.md §4](../../PLAN.md#4-track-a-architecture) and [ADR 0002](../../docs/adr/0002-gpu-backends-opengl-vulkan.md).
