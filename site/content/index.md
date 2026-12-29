---
title: Marrow — Toolkit for Blood
description: Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language.
slug: index
---

# Marrow

Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language. Marrow is to Blood what React is to JavaScript — a community library/framework layer built on Blood's public toolchain, not part of the language.

**Community project** — not affiliated with or endorsed by the Blood team (`anomalyco/blood`). **Status:** pre-alpha / planning — nothing is usable yet.

## What's inside (planned)

- `tools/bindgen` (`marrow-bindgen`): C headers, Khronos XML and Microsoft `win32metadata` to Blood bindings + safe wrappers (Phase 2).
- `tools/cpp2blood`: C++ skeleton emitter, C ABI shim generator and porting report (Phase 4).
- `tools/packager` (`marrow-pack`): app manifest, icons, MSIX, installer template, winget manifest and signing (Phase 6).
- `sys/*`: raw generated bindings for `glfw`, `sdl3`, `opengl`, `vulkan`, `miniaudio`, `stb`, `cimgui` and `win32` (Phases 1–2, 6).
- `packages/*`: safe, effect-typed libraries (`math`, `platform`, `gfx` with OpenGL + Vulkan, `audio`, `imgui`, `interop`, `ui-kit`, `engine`, `windows`).

## Why Windows

Windows carries a lot of background load. Native Blood apps (no garbage collector, no bundled browser) that start quickly, stay responsive and use little RAM and CPU offer a lighter alternative to heavy runtimes such as Electron or WebView shells.

## Showcase: `voxel-architect-lite`

The planned flagship demo app proving Marrow works is `voxel-architect-lite` — a small Windows desktop app (with Linux and web builds where possible) derived from Voxel-Sim Architect. See [Showcase](showcase.html).
