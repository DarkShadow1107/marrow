# `voxel-architect-lite` — Playable 3D Minecraft-Style Voxel World

[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)

**Status:** Phase 7 — v0.2 playable 3D world written **100 % in Blood** on top of Marrow (zero `std.Unsafe` in app code).

## What it does

- Generates an **infinite-streaming 7×7 grid (`49` chunks) of 16×28×16 voxel chunks** (`112×112` blocks around the player) in parallel across CPU threads via `std.tasks.PoolTasks`.
- Smooth multi-octave value-noise terrain across **6 biomes** (`Polar`, `Desert`, `Forest`, `Mountains`, `Volcano`, `Plains`) with bedrock, 3D caves, **Coal / Iron / Gold / Diamond ores**, water/lava basins, snow peaks, **Oak / Birch / Cherry trees**, cacti, and flowers.
- Raycast block break (**Left Click**), place (**Right Click**, slots **`1`–`6`**), distance fog, crisp center crosshair, and **`F2`** BMP screenshot capture.
- `--capture <dir>` mode renders 4 biome screenshots + 24 orbital flythrough frames.
- Exercises every Marrow layer: `marrow.platform` (`sys.glfw`), `marrow.gfx` (`sys.opengl`), `marrow.audio` (`sys.miniaudio`), `marrow.engine`, `marrow.ui_kit`, `marrow.windows` (`sys.win32`), and `tools/packager`.

## Controls

| Key / Input | Action |
|---|---|
| `W` / `A` / `S` / `D` | Fly forward / left / back / right |
| `Space` / `Left Shift` | Fly up / down |
| Mouse | Look around |
| `Tab` | Toggle cursor lock |
| `R` | Regenerate world with a new seed |
| `Esc` | Quit |

## Build & run

```powershell
blood build showcase.voxel_architect_lite.main -o build/VoxelArchitectLite.exe
.\build\VoxelArchitectLite.exe
.\build\VoxelArchitectLite.exe --headless
```

## Package Windows manifests

```powershell
.\build\marrow-pack.exe showcase/voxel-architect-lite/marrow-pack.json --out build/showcase-pack
```
