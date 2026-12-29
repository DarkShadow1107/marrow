---
name: marrow
description: Use when building games, GUI apps or Windows desktop apps in the Blood programming language with the Marrow toolkit (bindgen, C++ porting, ui-kit, Windows packaging). Marrow is pre-alpha; check package READMEs for status.
---

# Marrow Toolkit Skill

> **Pre-alpha warning:** Marrow is currently in the **planning / skeleton** stage. None of its packages, tools or bindings are implemented yet. Do **not** fabricate Marrow APIs, imports or Blood code samples.

## What Marrow is

Marrow is a community, MIT-licensed monorepo toolkit on top of the Blood programming language (not part of Blood itself) for:

- calling C/Windows libraries from Blood (`sys/*`, `tools/bindgen`),
- incrementally porting C++ engines to Blood (`tools/cpp2blood`, `packages/interop`),
- building games and GUI/editor apps (`packages/math`, `platform`, `gfx`, `audio`, `imgui`, `ui-kit`, `engine`),
- building and packaging Windows desktop apps (`packages/windows`, `tools/packager`).

## Package map (planned)

| Area | Path | Phase |
|---|---|---|
| Raw bindings | `sys/` (`glfw`, `sdl3`, `opengl`, `vulkan`, `miniaudio`, `stb`, `cimgui`, `win32`) | Phases 1–2, 6 |
| Bindings generator | `tools/bindgen` | Phase 2 |
| Safe core & media | `packages/math`, `platform`, `gfx` (OpenGL + Vulkan), `audio`, `imgui` | Phase 3 |
| C++ porting | `tools/cpp2blood`, `packages/interop`, `docs/porting-guide.md` | Phase 4 |
| UI kit & engine | `packages/ui-kit`, `packages/engine` | Phase 5 |
| Windows layer & packaging | `packages/windows`, `tools/packager` | Phase 6 |
| Showcase demo | `showcase/voxel-architect-lite` | Phase 7 |
| Starters & examples | `templates/`, `examples/` | Phase 8 / ongoing |

## Where to look

- `README.md` — overview and FAQ
- `PLAN.md` — full architecture, phases, risks and decisions
- `docs/FINDINGS.md` — what is actually verified about Blood
- `site/SITE-PLAN.md` — GitHub Pages static site plan

## Rules for agents using Marrow

1. Check the target package's `README.md` before assuming it exists or works.
2. Verify Blood syntax and FFI rules with the installed `blood` CLI (`blood guide`, `blood guide ffi`, `blood guide ui`, `blood guide std`) — never guess.
3. Keep `unsafe`/FFI isolated to `sys/` and `packages/interop/`.
4. Remember Marrow is a community project, separate from `anomalyco/blood`.
