---
title: Marrow — Toolkit for Blood
description: Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language.
slug: index
---

# Marrow

Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language. Marrow is to Blood what React is to JavaScript — a community library/framework layer built on Blood's public toolchain, not part of the language.

**Community project** — not affiliated with or endorsed by the Blood team (`anomalyco/blood`). **Status:** **v0.1.0** (pre-alpha) — Phases 0–8 implemented (21 Blood workspace members).

Tags: `blood-lang` · `blood-language` · `gamedev` · `gui` · `windows` · `win32` · `opengl` · `vulkan` · `bindgen` · `ffi` · `cpp-to-blood` · `wasm`

## What's inside

- `sys/glfw`, `sys/opengl`, `sys/miniaudio`: hand-written bindings (v0.1, Phase 1).
- `tools/bindgen` (`marrow-bindgen`): JSON-driven C header/shim to Blood bindings generator (v0.1, Phase 2).
- `packages/platform`, `packages/gfx` (OpenGL v0.1; Vulkan planned), `packages/audio`: safe, effect-typed wrappers (v0.1, Phase 3).
- `packages/interop` & `tools/cpp2blood`: generational handle table, ABI checks, C++ skeleton/report analyzer (v0.1, Phase 4).
- `packages/engine`, `packages/ui-kit`: fixed-step loop, generational ECS, docking, inspector, node graph, themes (v0.1, Phase 5).
- `sys/win32`, `packages/windows`, `tools/packager`, `examples/tray-app`: DPI, dark mode/Mica, single-instance guard, `app.manifest`, MSIX `AppxManifest.xml`, `winget.yaml` (v0.1, Phase 6).
- `showcase/voxel-architect-lite`: playable 3D Minecraft-style Blood voxel world wiring every Marrow layer (v0.1.0, Phase 7).
- `tools/site`, `templates/`: pure-Blood static site generator (`marrow-site`) and starter templates (`game`, `desktop-tool`, `windows-app`) (v0.1.0, Phase 8).

## Why Windows

Windows carries a lot of background load. Native Blood apps (no garbage collector, no bundled browser) that start quickly, stay responsive and use little RAM and CPU offer a lighter alternative to heavy runtimes such as Electron or WebView shells.

## Showcase: `voxel-architect-lite`

The planned flagship demo app proving Marrow works is `voxel-architect-lite` — a small Windows desktop app (with Linux and web builds where possible) derived from Voxel-Sim Architect. See [Showcase](showcase.html).
