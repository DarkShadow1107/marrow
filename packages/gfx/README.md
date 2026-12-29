# `packages/gfx` (`marrow.gfx`)

**Status:** Phase 3 — v0.1 safe, effect-typed OpenGL backend over `sys.opengl` (zero `std.Unsafe`). Vulkan backend planned next.

## What v0.1 provides

- `Backend` (`OpenGL`, `Vulkan`), `Color`, `Vertex2D`, `GfxError`
- `active_backend()`, `set_viewport(x, y, width, height)`, `clear(color)`, `draw_triangle_2d(a, b, c)`, `finish()`, `check_error()`

## Planned next

- Modern buffer/shader/pipeline abstraction (OpenGL 3.3+ core)
- Vulkan backend over `sys/vulkan`

See [ADR 0002](../../docs/adr/0002-gpu-backends-opengl-vulkan.md).
