# `sys/` — Raw Generated Bindings

**Status:** Planned — Phases 1–2 (`glfw`, `opengl`, `miniaudio`, `stb`, `cimgui`, `sdl3`, `vulkan`), Phase 6 (`win32`)

## Purpose

Raw, unsafe C/Windows bindings generated (after Phase 1's hand-written proof of concept) by `tools/bindgen`. App code should use the safe wrappers under `packages/` rather than importing `sys/` directly.

## Planned bindings

- `glfw` — windowing and input
- `sdl3` — alternative platform/windowing/gamepad layer
- `opengl` — generated from Khronos `gl.xml`
- `vulkan` — generated from Khronos `vk.xml`
- `miniaudio` — audio playback and spatial sound
- `stb` — image loading and related single-header utilities
- `cimgui` — C wrapper for Dear ImGui (migration bridge)
- `win32` — generated from Microsoft `win32metadata`

> **Phase 0 gate:** Whether `sys/*` can be published as reusable Blood packages or must be generated locally into consumer projects depends on the FFI-permission finding in [docs/FINDINGS.md](../docs/FINDINGS.md).
