# `voxel-architect-lite` — Flagship Showcase

**Status:** Phase 7 — v0.1 implemented (100 % Blood app code on top of Marrow, zero `std.Unsafe`).

`voxel-architect-lite` is the end-to-end integration app proving Marrow works together on Windows. It exercises every layer of the toolkit in one binary:

| Layer | How it is used |
|---|---|
| `marrow.platform` (`sys.glfw`) | Window creation, swap interval, framebuffer size, event loop |
| `marrow.gfx` (`sys.opengl`) | Viewport, clear, 2D peak draw, `check_error()` |
| `marrow.audio` (`sys.miniaudio`) | Audio backend version probe (`0.11.23`) |
| `marrow.engine` | `World` ECS (3 mob entities), `FixedStepper`, parallel chunk generation (`std.tasks.PoolTasks`) |
| `marrow.ui_kit` | Docked 75/25 viewport/inspector split, `InspectorModel`, 4-node Mob AI `NodeGraph` |
| `marrow.windows` (`sys.win32`) | System DPI query, dark/light/High Contrast detection, single-instance guard |
| `tools/packager` (`marrow-pack`) | Generates `app.manifest`, MSIX `AppxManifest.xml`, and `winget.yaml` from `marrow-pack.json` |
| Voxel-Sim parity | Seeded 16×16×16 chunks, 6 biomes, face culling, and `RlePair` compression matching `Compression.hpp` |

## Build & run

```powershell
blood build showcase.voxel_architect_lite.main -o build/VoxelArchitectLite.exe
.\build\VoxelArchitectLite.exe --headless
.\build\VoxelArchitectLite.exe
```

## Package Windows manifests

```powershell
.\build\marrow-pack.exe showcase/voxel-architect-lite/marrow-pack.json --out build/showcase-pack
```

See [PLAN.md §5](../../PLAN.md#5-showcase-project--proof-the-toolkit-works).
