# Marrow Architecture & UML Diagrams

This document contains the color-coded **Mermaid** system architecture, UML class, and runtime frame-loop sequence diagrams for **Marrow** (`v0.1.0`). GitHub and the Marrow documentation site render these diagrams directly from source.

**Color legend:**
- Crimson — Applications & Showcase (`examples/*`, `showcase/*`, `templates/*`)
- Emerald — Safe Blood Packages (`packages/*`, `0 std.Unsafe`)
- Amber — FFI & ABI Boundary (`sys/*`, `packages/interop`)
- Indigo — Pure-Blood Developer Tools (`tools/*`)

## 1. System Architecture

Marrow separates unsafe C/OS FFI boundaries (`sys/*` and `packages/interop`) from safe, effect-typed Blood libraries (`packages/*`), standalone developer CLI tools (`tools/*`), and applications (`examples/*`, `showcase/*`).

```mermaid
flowchart LR
  classDef app fill:#2b1116,stroke:#ff4d5a,color:#ffffff,stroke-width:2px
  classDef safe fill:#0e241c,stroke:#3ddc84,color:#e9fff4,stroke-width:1.5px
  classDef ffi fill:#261c0d,stroke:#f5b942,color:#fff6e0,stroke-width:1.5px
  classDef tool fill:#121d33,stroke:#58a6ff,color:#eef6ff,stroke-width:1.5px

  subgraph Apps["1. Apps & Showcase"]
    voxel["voxel-architect-lite<br/>(3D voxel world)"]:::app
    ex["examples/*<br/>(triangle, sound, chunk, node, tray)"]:::app
    tpl["templates/*<br/>(game, desktop-tool, windows-app)"]:::app
  end

  subgraph Safe["2. Safe Blood Packages (0 std.Unsafe)"]
    engine["marrow.engine<br/>(FixedStepper, ECS)"]:::safe
    uikit["marrow.ui_kit<br/>(Inspector, NodeGraph)"]:::safe
    platform["marrow.platform<br/>(Window & Input)"]:::safe
    gfx["marrow.gfx<br/>(3D Quads, Fog, BMP)"]:::safe
    audio["marrow.audio<br/>(Probe & Playback)"]:::safe
    windows["marrow.windows<br/>(DPI, Mica, Guard)"]:::safe
  end

  subgraph FFI["3. Thin OS FFI Boundary (0 third-party C libs)"]
    mip["marrow.interop<br/>(ABI, HandleTable)"]:::ffi
    sgl["sys.opengl<br/>(OpenGL 3.3+ loader + font)"]:::ffi
    svk["sys.vulkan<br/>(Dynamic vulkan-1.dll)"]:::ffi
    swin["sys.win32<br/>(Win32 + WGL + WinMM + DWM)"]:::ffi
  end

  subgraph Tools["Developer Tools (Pure Blood)"]
    bindgen["marrow-bindgen<br/>(C -> extern service)"]:::tool
    cpp2blood["marrow-cpp2blood<br/>(C++ -> skeletons)"]:::tool
    pack["marrow-pack<br/>(MSIX & winget)"]:::tool
    site["marrow-site<br/>(Static docs site)"]:::tool
  end

  voxel --> engine & uikit & platform & gfx & audio & windows
  ex --> platform & gfx & audio & windows
  tpl --> Safe

  platform --> swin
  gfx --> sgl & svk
  audio --> swin
  windows --> swin
  mip --> swin

  bindgen -. generates .-> sgl
  bindgen -. generates .-> swin
  cpp2blood -. scaffolds .-> mip
  pack -. packages .-> voxel
  site -. builds .-> Apps
```

## 2. Core UML Class Diagram

Key types across the safe packages and the `voxel-architect-lite` showcase:

```mermaid
classDiagram
  class ChunkWorld {
    <<World>>
    +u64 seed
    +i32 radius
    +i32 center_cx
    +i32 center_cz
    +Vec~ChunkMesh~ chunks
    +new(seed, radius) ChunkWorld
    +update_center(wx, wz) bool
    +raycast(ox, oy, oz, dx, dy, dz, max_dist) Option~RayHit~
    +set_block_world(wx, wy, wz, block) bool
    +chunk_count() u64
  }

  class ChunkMesh {
    <<Mesh>>
    +i32 cx
    +i32 cz
    +Vec~VoxelQuad~ quads
    +ChunkSummary summary
  }

  class FlyCamera {
    <<Camera>>
    +f32 x
    +f32 y
    +f32 z
    +f32 yaw
    +f32 pitch
    +look(dx, dy)
    +move_local(fwd, right, up, dt)
    +forward_dir() (f32, f32, f32)
  }

  class World {
    <<ECS>>
    +Vec~u32~ generations
    +Vec~bool~ alive
    +spawn() Entity
    +despawn(e) bool
    +is_alive(e) bool
    +alive_count() u64
  }

  class FixedStepper {
    <<Loop>>
    +f64 dt_sec
    +f64 accumulator
    +u64 tick
    +step(frame_dt) u32
  }

  class NodeGraph {
    <<UIKit>>
    +Vec~Node~ nodes
    +Vec~Edge~ edges
    +add_node(title) u64
    +connect(from_id, to_id) Result
    +node_count() u64
  }

  class HandleTable~T~ {
    <<ABI>>
    +Vec~Option~T~~ slots
    +Vec~u32~ gens
    +insert(value) Handle
    +get(h) Option~T~
    +remove(h) Option~T~
  }

  class SingleInstanceGuard {
    <<Win32>>
    +release()
  }

  ChunkWorld "1" *-- "49" ChunkMesh : streams 7x7 grid
  ChunkWorld ..> FlyCamera : centered on camera XZ
  ChunkWorld ..> FixedStepper : ticks simulation
  World ..> HandleTable : generational IDs
  SingleInstanceGuard ..> ChunkWorld : guards app launch
```

## 3. Runtime Frame Loop Sequence

A single frame inside `showcase/voxel-architect-lite`, showing Blood's explicit effect boundary (`provide { sys.* }`):

```mermaid
sequenceDiagram
  autonumber
  actor User
  participant App as VoxelArchitectLite
  participant Win as marrow.windows
  participant Plat as marrow.platform
  participant World as ChunkWorld
  participant ECS as marrow.engine
  participant Gfx as marrow.gfx

  rect rgb(18, 29, 51)
    Note over App,Gfx: Startup & Effect Provide (sys.win32, sys.glfw, sys.opengl, sys.miniaudio)
    App->>Win: acquire_single_instance() + detect_theme() + system_dpi()
    App->>Plat: init() + open_window(WindowConfig)
    App->>Gfx: enable_3d()
  end

  rect rgb(14, 36, 28)
    Note over User,Gfx: Per-Frame Loop (while !should_close)
    User->>Plat: WASD / Mouse / LMB / RMB / 1-6 / R / F2
    App->>Plat: is_key_down / is_mouse_down / cursor_x,y
    App->>World: update_center(cam.x, cam.z) (streams 7x7 chunks)
    opt LMB break or RMB place
      App->>World: raycast() + set_block_world()
    end
    App->>ECS: stepper.step(dt)
    App->>Gfx: clear_3d(sky) + set_fog() + set_perspective() + set_camera()
    App->>Gfx: begin_quads() / emit_quad_3d() / end_quads()
    App->>Gfx: draw_crosshair(w, h)
    App->>Plat: swap_buffers(win) + poll_events()
  end

  rect rgb(43, 17, 22)
    Note over App,Win: Shutdown & Cleanup (defer)
    App->>Plat: close_window(win) + shutdown()
    App->>Win: guard.release()
  end
```

## 4. Installing Marrow Packages

Blood uses Git-based package dependencies (`blood pkg add` and `package.lock`). See the [README](../README.md#install-with-blood-pkg) or the interactive picker on the [Marrow docs site](https://DarkShadow1107.github.io/marrow/#install).
