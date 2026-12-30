# Marrow Architecture & UML Diagrams

This document contains the **Mermaid** system architecture, UML class, and runtime frame-loop sequence diagrams for **Marrow** (`v0.1.0`). GitHub and the Marrow documentation site render these diagrams directly from source.

## 1. System Architecture

Marrow separates unsafe C/OS FFI boundaries (`sys/*` and `packages/interop`) from safe, effect-typed Blood libraries (`packages/*`), standalone developer CLI tools (`tools/*`), and applications (`examples/*`, `showcase/*`).

```mermaid
flowchart TB
  subgraph Apps["Applications & Showcase"]
    voxel["showcase/voxel-architect-lite<br/>(Infinite 3D Minecraft-style world)"]
    ex["examples/*<br/>(triangle, sound-player, voxel-chunk, node-editor, tray-app)"]
    tpl["templates/*<br/>(game, desktop-tool, windows-app)"]
  end

  subgraph Safe["Safe Blood Packages (0 std.Unsafe)"]
    engine["marrow.engine<br/>(FixedStepper, ECS World, ComponentStore)"]
    uikit["marrow.ui_kit<br/>(split_rect, InspectorModel, NodeGraph, ThemeTokens)"]
    platform["marrow.platform<br/>(Windowing, keyboard/mouse input)"]
    gfx["marrow.gfx<br/>(3D quads, camera, fog, crosshair, BMP)"]
    audio["marrow.audio<br/>(Device probe & playback)"]
    windows["marrow.windows<br/>(DPI, Dark/High Contrast, Mica, SingleInstance)"]
  end

  subgraph Interop["FFI & ABI Boundary"]
    mip["marrow.interop<br/>(AbiVersion, check_abi, HandleTable)"]
    sglfw["sys.glfw<br/>(GLFW 3.3.8 + glfw_shim.c)"]
    sgl["sys.opengl<br/>(OpenGL subset + gl_shim.c)"]
    sma["sys.miniaudio<br/>(miniaudio 0.11.23 + ma_shim.c)"]
    swin["sys.win32<br/>(Win32 + DWM win32_shim.c)"]
  end

  subgraph Tools["Pure-Blood Developer Tools"]
    bindgen["tools/bindgen (marrow-bindgen)<br/>C headers/shims -> extern service"]
    cpp2blood["tools/cpp2blood (marrow-cpp2blood)<br/>C++ headers -> Blood skeletons + hazard report"]
    pack["tools/packager (marrow-pack)<br/>app.manifest, MSIX, winget.yaml"]
    site["tools/site (marrow-site)<br/>Static docs, sitemap, llms.txt"]
  end

  voxel --> engine
  voxel --> uikit
  voxel --> platform
  voxel --> gfx
  voxel --> audio
  voxel --> windows
  ex --> platform
  ex --> gfx
  ex --> audio
  ex --> engine
  ex --> uikit
  ex --> windows
  tpl --> Safe

  platform --> sglfw
  gfx --> sgl
  audio --> sma
  windows --> swin
  mip --> sglfw

  bindgen -. generates .-> sglfw
  bindgen -. generates .-> sma
  cpp2blood -. scaffolds .-> mip
  pack -. packages .-> voxel
  site -. builds .-> Apps
```

## 2. Core UML Class Diagram

Key types across the safe packages and the `voxel-architect-lite` showcase:

```mermaid
classDiagram
  class ChunkWorld {
    +u64 seed
    +i32 radius
    +i32 center_cx
    +i32 center_cz
    +Vec~ChunkMesh~ chunks
    +new(seed: u64, radius: i32) ChunkWorld
    +update_center(wx: f32, wz: f32) bool
    +raycast(ox, oy, oz, dx, dy, dz, max_dist) Option~RayHit~
    +set_block_world(wx, wy, wz, block: u8) bool
    +chunk_count() u64
  }

  class ChunkMesh {
    +i32 cx
    +i32 cz
    +Vec~VoxelQuad~ quads
    +ChunkSummary summary
  }

  class FlyCamera {
    +f32 x
    +f32 y
    +f32 z
    +f32 yaw
    +f32 pitch
    +look(dx: f32, dy: f32)
    +move_local(fwd, right, up, dt)
    +forward_dir() (f32, f32, f32)
  }

  class World {
    +Vec~u32~ generations
    +Vec~bool~ alive
    +spawn() Entity
    +despawn(e: Entity) bool
    +is_alive(e: Entity) bool
    +alive_count() u64
  }

  class FixedStepper {
    +f64 dt_sec
    +f64 accumulator
    +u64 tick
    +step(frame_dt: f64) u32
  }

  class NodeGraph {
    +Vec~Node~ nodes
    +Vec~Edge~ edges
    +add_node(title: str) u64
    +connect(from_id, to_id) Result
    +node_count() u64
  }

  class HandleTable~T~ {
    +Vec~Option~T~~ slots
    +Vec~u32~ gens
    +insert(value: T) Handle
    +get(h: Handle) Option~T~
    +remove(h: Handle) Option~T~
  }

  class SingleInstanceGuard {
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
  participant App as VoxelArchitectLite (Blood)
  participant Win as marrow.windows (sys.win32)
  participant Plat as marrow.platform (sys.glfw)
  participant World as ChunkWorld (streaming.blood)
  participant ECS as marrow.engine (FixedStepper)
  participant Gfx as marrow.gfx (sys.opengl)

  App->>Win: acquire_single_instance() + detect_theme() + system_dpi()
  App->>Plat: init() + open_window(WindowConfig)
  App->>Gfx: enable_3d()
  loop Every frame while !should_close(win)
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
  App->>Plat: close_window(win) + shutdown()
  App->>Win: guard.release()
```

## 4. Installing Marrow Packages

Blood uses Git-based package dependencies (`blood pkg add` and `package.lock`). See the [README](../README.md#install-with-blood-pkg) or the interactive picker on the [Marrow docs site](https://DarkShadow1107.github.io/marrow/#install).
