# `voxel-architect-lite` — Flagship Showcase

**Status:** Planned — Phase 7 (milestones S1–S5)

`voxel-architect-lite` is a small, real Windows desktop app (also built for Linux and the web where possible) written **100 % in Blood on top of Marrow**, derived from Voxel-Sim Architect. It is the README hero, the demo video, and the end-to-end integration test for every Marrow package.

## Feature matrix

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

## Acceptance criteria

- ≥ 60 FPS at 8-chunk render distance on a mid-range laptop
- Installs via MSIX / winget
- App code contains no `std.Unsafe`
- README compares Blood app-code line count against the toolkit code it relied on

See [PLAN.md §5](../../PLAN.md#5-showcase-project--proof-the-toolkit-works).
