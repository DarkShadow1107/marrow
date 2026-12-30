---
title: Showcase — voxel-architect-lite
description: Planned flagship Blood desktop app proving Marrow works end-to-end: procedural terrain, OpenGL rendering, audio, editor UI and MSIX packaging.
slug: showcase
---

# Showcase: `voxel-architect-lite`

**Status:** v0.1 implemented (Phase 7 — 100 % Blood app code on top of Marrow, zero `std.Unsafe`).

`voxel-architect-lite` is a small but real Windows desktop app (also built for Linux and the web where possible) written **100 % in Blood on top of Marrow**, derived from Voxel-Sim Architect. It is the integration test for every Marrow package.

## Features exercised

| Feature | Exercises |
|---|---|
| Procedural terrain (noise layers, biomes, ores), multithreaded chunk generation + meshing | `engine` jobs, structured concurrency, `math` |
| OpenGL renderer: chunks, water transparency, day/night sky, fog | `sys/opengl`, `gfx` |
| Fly camera, keyboard/mouse/gamepad | `platform` |
| World editor panel (seed, biome sliders, regenerate), inspector, node graph for mob AI | `imgui` bridge → `ui-kit` |
| Ambient + positional audio (water, lava, rain) | `sys/miniaudio`, `audio` |
| Mica window, dark title bar, tray icon, file dialogs (save/load world) | `windows` |
| One-command MSIX + winget manifest, signed release on GitHub Releases | `packager` |
| Web build of the terrain viewer on GitHub Pages | `ui.web` / WASM target |
| Same seed → same world as the C++ engine (golden test) | `cpp2blood` port path, `interop` |

## Milestones

- **S1** — Terrain viewer (window + chunks + camera)
- **S2** — Editor panels + save/load
- **S3** — Audio + weather
- **S4** — Windows polish + MSIX + web demo
- **S5** — v0.1 release with video + write-up

## Windows Desktop Showcase Apps

Professional, production-oriented native Windows 11 apps demonstrating Marrow beyond games:

| App | Package | Description | Status |
|---|---|---|---|
| **Marrow Pulse** | `showcase/pulse-monitor` | Ultra-lean Windows 11 Mica CPU/RAM/Process monitor with live Win32 telemetry & dual 60-sample sparklines (< 15 MB RAM vs. Electron) | **v0.1 implemented** |
| **Marrow Vault** | `showcase/env-vault` | Native Windows 11 Mica `.env` & local developer secrets manager (workspace switcher, masked values, diff/export, Windows DPAPI / Credential Manager, MSIX + winget) | Planned (Phase 11) |
| **Marrow Desk** | `showcase/api-desk` | Native Windows 11 Mica HTTP/API & WebSocket client (lean native alternative to Postman/Insomnia: collections, latency timings, JSON inspector, < 25 MB RAM vs. 600 MB+ Electron) | Planned (Phase 11) |
