# <img src="site/static/assets/marrow-icon.svg" alt="Marrow icon" width="32" height="32" align="absmiddle"> Marrow

[![Release v0.4.2](https://img.shields.io/badge/release-v0.4.2-blue.svg)](https://github.com/DarkShadow1107/marrow/releases/tag/v0.4.2)
[![Blood v0.0.28](https://img.shields.io/badge/Blood-v0.0.28-a61e2a.svg)](https://github.com/anomalyco/blood)
[![CI](https://github.com/DarkShadow1107/marrow/actions/workflows/ci.yml/badge.svg)](https://github.com/DarkShadow1107/marrow/actions/workflows/ci.yml)
[![Docs](https://img.shields.io/badge/docs-GitHub%20Pages-blue.svg)](https://DarkShadow1107.github.io/marrow/)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Platforms](https://img.shields.io/badge/platforms-Windows%20%7C%20Linux%20%7C%20macOS%20%7C%20WASM-informational.svg)](PLAN.md)
[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)

Toolkit for games, GUI apps and Windows desktop apps in the Blood programming language.

Tags: `blood-lang` · `blood-language` · `gamedev` · `gui` · `windows` · `win32` · `opengl` · `vulkan` · `bindgen` · `ffi` · `cpp-to-blood` · `wasm`

Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language. Marrow is to Blood what React is to JavaScript — a community library/framework layer built on Blood's public toolchain, not part of the language.

![Voxel-Sim Architect Lite 3D Flythrough in Blood](site/static/assets/media/voxel-flythrough.gif)

🎬 **Watch the 60 FPS, 30-second exploration video:** [`site/static/assets/media/voxel-gameplay.mp4`](site/static/assets/media/voxel-gameplay.mp4) (also embedded on the [Marrow docs site](https://DarkShadow1107.github.io/marrow/)).

| Forest, Snow & Cherry Trees | Mountains & Ore Layers |
| :---: | :---: |
| ![Forest](site/static/assets/media/shot-forest.png) | ![Mountains](site/static/assets/media/shot-mountains.png) |
| **Desert Dunes & Cacti** | **Multi-Biome Streaming Vista** |
| ![Desert](site/static/assets/media/shot-desert.png) | ![Vista](site/static/assets/media/shot-volcano.png) |

> **Community project** — not affiliated with or endorsed by the Blood team (`anomalyco/blood`).
>
> **Status:** **v0.4.2** (pre-alpha) — **0 third-party C/C++ libraries**, direct Win32+WGL+WinMM+DPAPI shims, **GL 3.3+ loader + greedy meshing/AO**, **zero-SDK dynamic Vulkan loader (`sys/vulkan`)**, **audited crypto/auth bridge (`sys/argon2`, `sys/sodium` AEAD+Ed25519, `packages/auth` checked wrappers) + `tools/ts2blood` + `tools/py2blood` + `templates/caddy-blood`**, **`packages/web-kit` SSR/CSRF/WASM-island + live TCP HTTP/1.1 & chunked SSE**, **`packages/data` (Postgres v3 / `pgvector` / Redis RESP + TCP)**, **`showcase/brew-lite`**, **`packages/safetensors` + GGUF v2/v3**, **`sys/llama` + `packages/llama`**, **`packages/ai`**, **38 lean Blood workspace members**. See [PLAN.md](PLAN.md), [docs/ECOSYSTEM.md](docs/ECOSYSTEM.md), and [CHANGELOG.md](CHANGELOG.md).

## Install with `blood pkg`

Blood uses Git-based package dependencies (`package.blood` + `package.lock`) rather than a central registry like npm or crates.io. Install individual Marrow packages or the whole stack:

```bash
# Individual packages
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/platform --allow-ffi
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/gfx --allow-ffi
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/audio --allow-ffi
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/windows --allow-ffi
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/engine
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/ui-kit
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/interop
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/auth --allow-ffi
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/web-kit
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/safetensors
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/llama --allow-ffi
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/ai
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path packages/data

# CLI tools (optional)
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path tools/bindgen
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path tools/cpp2blood
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path tools/ts2blood
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path tools/py2blood
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path tools/packager
blood pkg add github:DarkShadow1107/marrow@v0.4.2 --path tools/site

# Lock dependencies
blood pkg lock
```

Or use the interactive command builder on the [Marrow docs site](https://DarkShadow1107.github.io/marrow/#install).

## Architecture (Mermaid)

Full system, UML class, and runtime sequence diagrams live in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

```mermaid
flowchart LR
  classDef app fill:#2b1116,stroke:#ff4d5a,color:#ffffff,stroke-width:2px
  classDef safe fill:#0e241c,stroke:#3ddc84,color:#e9fff4,stroke-width:1.5px
  classDef ffi fill:#261c0d,stroke:#f5b942,color:#fff6e0,stroke-width:1.5px

  subgraph Apps["1. Apps & Showcase"]
    voxel["voxel-architect-lite"]:::app
    ex["examples/*"]:::app
  end
  subgraph Safe["2. Safe Blood Packages (0 std.Unsafe)"]
    engine["marrow.engine"]:::safe
    uikit["marrow.ui_kit"]:::safe
    platform["marrow.platform"]:::safe
    gfx["marrow.gfx"]:::safe
    audio["marrow.audio"]:::safe
    windows["marrow.windows"]:::safe
  end
  subgraph FFI["3. Thin OS FFI Boundary (0 third-party C libs)"]
    mip["marrow.interop"]:::ffi
    sgl["sys.opengl"]:::ffi
    svk["sys.vulkan"]:::ffi
    swin["sys.win32 (Win32+WGL+WinMM)"]:::ffi
  end
  voxel --> engine & uikit & platform & gfx & audio & windows
  ex --> platform & gfx & audio & windows
  platform --> swin
  gfx --> sgl & svk
  audio --> swin
  windows --> swin
  mip --> swin
```

## Built with Marrow badge

Add this badge to any app built with Marrow templates or packages:

```markdown
[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)
```

## What's inside

| Package / tool | Purpose | Status |
|---|---|---|
| `sys/glfw`, `sys/opengl`, `sys/miniaudio` | Hand-written bindings (`GLFW 3.3.8`, GL subset, `miniaudio 0.11.23`) | **v0.1** (Phase 1) |
| `examples/triangle`, `examples/sound-player` | Verified OpenGL triangle + miniaudio probe/tone examples | **v0.1** (Phase 1) |
| `tools/bindgen` | `marrow-bindgen`: JSON-driven C header/shim to Blood `extern service` + `pub const` | **v0.1** (Phase 2) |
| `packages/platform` | Safe, effect-typed windowing wrapper over `sys.glfw` (zero `std.Unsafe`) | **v0.1** (Phase 3) |
| `packages/gfx` | Safe GPU abstraction: OpenGL v0.1 (Vulkan planned) | **v0.1** (Phase 3) |
| `packages/audio` | Safe, effect-typed audio wrapper over `sys.miniaudio` | **v0.1** (Phase 3) |
| `packages/interop` | ABI version checks, status helpers and generational `HandleTable<T>` | **v0.1** (Phase 4) |
| `tools/cpp2blood` | C++ header analyzer emitting Blood skeletons + porting hazard reports | **v0.1** (Phase 4) |
| `sys/sdl3`, `sys/vulkan`, `sys/stb`, `sys/cimgui`, `sys/win32` | Additional generated bindings | Planned (Phases 2, 6) |
| `packages/imgui` | Safe immediate-mode wrapper over cimgui (migration bridge) | Planned (Phase 3) |
| `packages/ui-kit` | Docking layout, inspector model, validated node graph and theme tokens | **v0.1** (Phase 5) |
| `packages/engine` | Fixed-step loop, generational ECS (`World`, `ComponentStore`), parallel jobs | **v0.1** (Phase 5) |
| `examples/voxel-chunk`, `examples/node-editor` | Multithreaded chunk meshing + Mob AI node-editor demos | **v0.1** (Phase 5) |
| `sys/win32`, `packages/windows` | Win32 DPI, dark mode/High Contrast, DWM Mica/dark titlebar, single-instance guard | **v0.1** (Phase 6) |
| `tools/packager`, `examples/tray-app` | `marrow-pack` (`app.manifest`, MSIX `AppxManifest.xml`, `winget.yaml`) + Windows probe demo | **v0.1** (Phase 6) |
| `showcase/voxel-architect-lite` | Playable 3D Minecraft-style Blood voxel world wiring every Marrow layer | **v0.1.0** (Phase 7) |
| `tools/site`, `templates/*` | Pure-Blood static site generator (`marrow-site`) + `game`, `desktop-tool`, `windows-app`, `caddy-blood` templates | **v0.1.0 / v0.2.5** (Phases 8, 13) |
| `sys/argon2`, `sys/sodium`, `packages/auth` | Zero-SDK dynamic Argon2id/libsodium shims + zero-`std.Unsafe` OWASP policy & readiness probes | **v0.2.5** (Phase 13) |
| `tools/ts2blood` | `marrow-ts2blood`: NestJS controller/DTO/validator scanner emitting Blood route skeletons + hazard report | **v0.2.5** (Phase 13) |
| `packages/web-kit`, `examples/ssr-app` | Pure-Blood SSR layouts, `:param` routing, HTTP/1.1 serializer, cookies, constant-time CSRF, form actions & progressive WASM islands | **v0.2.6** (Phase 14) |
| `showcase/brew-lite` | Filspresso-lite coffee storefront: exact integer EUR + 9% VAT, CSRF checkout, JSON API, Caddy TLS + Docker Compose & benchmarks | **v0.3.0** (Phase 15) |
| `packages/safetensors` | Pure-Blood `.safetensors` parser (bounds checks, tensor slicing) + GGUF v2/v3 metadata & VRAM inspector | **v0.3.1** (Phase 16) |
| `sys/llama`, `packages/llama` | Zero-SDK dynamic `llama.cpp` FFI loader (fail-closed `-100`) + safe config/sampling/VRAM offload preflight | **v0.3.2** (Phase 17) |
| `packages/ai` | Pure-Blood `llama-server`/OpenAI HTTP+SSE client (text + vision), `SlotGate`, `ModelResidency`, prompt templates, pgvector RAG, JSON Schema & MCP builders | **v0.3.3–v0.3.4** (Phases 18–19) |
| `tools/py2blood` | `marrow-py2blood`: FastAPI route & Pydantic model scanner emitting Blood skeletons + Python sidecar hazard report | **v0.3.4** (Phase 19) |
| `packages/data` | Zero-`std.Unsafe` Postgres v3.0 wire framing, `PgPool`, `pgvector` literals, transactions & Redis RESP2/RESP3 TCP client | **v0.4.2** (Phase 22) |

## Showcase: `voxel-architect-lite`

The flagship demo app proving Marrow works is [`showcase/voxel-architect-lite`](showcase/voxel-architect-lite/README.md) — a playable 3D Minecraft-style voxel world written 100% in Blood on top of Marrow (zero `std.Unsafe`).

### Windows Desktop Showcase Apps

![Marrow Pulse — Native Windows 11 Resource Monitor](site/static/assets/media/shot-pulse.png)

🎬 **Watch the 60 FPS Marrow Pulse demo video:** [`site/static/assets/media/pulse-demo.mp4`](site/static/assets/media/pulse-demo.mp4) (also embedded on the [Showcase page](https://DarkShadow1107.github.io/marrow/showcase.html)).

| App | Package | Description | Status |
|---|---|---|---|
| **Marrow Pulse** | [`showcase/pulse-monitor`](showcase/pulse-monitor/README.md) | Ultra-lean Windows 11 Mica CPU/RAM/Process monitor with live Win32 telemetry & dual 60-sample sparklines | **v0.2.3 implemented** |
| **Marrow Files** | [`showcase/marrow-files`](showcase/marrow-files/README.md) | Ultra-fast native Windows 11 Mica file manager with fuzzy search, `ftp://`/`sftp://` bookmarks & DPAPI credential protection (standalone `Marrow-Files` extraction target) | **v0.2.3 implemented** |
| **Marrow Desk** | [`showcase/api-desk`](showcase/api-desk/README.md) | Native Windows 11 Mica HTTP/API client & latency inspector (collections, 40-sample sparkline, avg/p95 ms, JSON preview) | **v0.2.3 implemented** |

| Marrow Files (FTP/SFTP + DPAPI) | Marrow Desk (API & Latency) |
| :---: | :---: |
| ![Marrow Files](site/static/assets/media/shot-files.png) | ![Marrow Desk](site/static/assets/media/shot-desk.png) |

### Full-Stack Web Migration (Next.js + NestJS → Blood)

See [docs/ts-next-nest-migration.md](docs/ts-next-nest-migration.md) for the strangler-pattern migration plan (Phases 13–15: `tools/ts2blood`, audited C crypto/auth bridge, `packages/web-kit`, and the Filspresso-inspired `showcase/brew-lite`).

## Why Windows

Windows carries a lot of background load. Native Blood apps (no garbage collector, no bundled browser) that start quickly, stay responsive and use little RAM and CPU offer a lighter alternative to heavy runtimes such as Electron or WebView shells.

## FAQ

### What is Marrow?

Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language. It is planned as a monorepo containing a C bindings generator, a C++ porting assistant, safe runtime/UI packages, Windows packaging tools and a flagship showcase app.

### Is Marrow part of Blood or official?

No. Marrow is an independent community project licensed under MIT, not part of the Blood language or endorsed by the Blood team (`anomalyco/blood`). Think of it like React for JavaScript: a library/framework layer built on top of the language.

### What is Blood?

Blood is a systems programming language by `anomalyco` targeting native binaries and WebAssembly, with memory safety without a garbage collector and typed side effects. See [anomalyco/blood](https://github.com/anomalyco/blood) for the official repository and current status.

### How do I call a C library from Blood?

Blood supports C FFI, though details are still pre-alpha and will be verified in Phase 0 (`docs/FINDINGS.md`). Marrow's `tools/bindgen` (planned, Phase 2) will generate raw bindings and safe effect-typed wrappers for C libraries so you do not have to hand-write them.

### How do I port a C++ engine to Blood?

Marrow's planned path (Phase 4) is incremental migration using the "strangler" pattern: `tools/cpp2blood` emits Blood skeletons, a C ABI shim and a report of constructs needing manual work so you can move one module at a time while keeping the engine building. See [docs/porting-guide.md](docs/porting-guide.md).

### Can I build Windows apps with Blood?

That is a primary goal of Marrow. `packages/windows` and `tools/packager` (planned, Phase 6) aim to cover native Win32 windows, per-monitor DPI v2, dark mode/Mica, system tray icons, toast notifications, file dialogs and packaging.

### Which GPU APIs does Marrow target?

OpenGL and Vulkan. OpenGL comes first (to match the porting target and initial showcase), with Vulkan planned as the second backend.

### How do I package a Blood app as MSIX?

`tools/packager` (`marrow-pack`, planned Phase 6) is designed to generate an app manifest, resources, an MSIX package, an optional MSI installer template and a winget manifest from one config file.

### Can I use Marrow today?

Parts of it, yes — Marrow is pre-alpha, with v0.1 foundations working on Windows (`sys/glfw`, `sys/opengl`, `sys/miniaudio`, `examples/triangle`, `examples/sound-player`, `tools/bindgen`, `tools/cpp2blood`, `packages/platform`, `packages/gfx`, `packages/audio`, `packages/interop`). Phases 5–7 (`ui-kit`, `engine`, `windows`, `packager`, `voxel-architect-lite`) are still planned.

### How can I help?

Read [PLAN.md](PLAN.md) and [CONTRIBUTING.md](CONTRIBUTING.md). Opening issues about documentation, Windows setup or design questions is welcome once the project moves into Phase 0.

## Repository layout

```text
marrow/
├── .github/        # Issue/PR templates and CI / Pages workflows
├── docs/           # Findings, porting guide, repo setup, ADRs
├── examples/       # Small focused examples (planned)
├── packages/       # Safe, effect-typed libraries (planned)
├── showcase/       # Flagship demo: voxel-architect-lite (planned)
├── site/           # GitHub Pages docs site + SITE-PLAN.md
├── sys/            # Raw, generated C/Windows bindings (planned)
├── templates/      # Starter project templates (planned)
└── tools/          # bindgen, cpp2blood, packager (planned)
```

## Links

- Docs site: `https://DarkShadow1107.github.io/marrow/` (GitHub Pages)
- Roadmap & architecture: [PLAN.md](PLAN.md)
- Docs site plan (built with Blood): [site/SITE-PLAN.md](site/SITE-PLAN.md)
- GitHub setup checklist: [docs/REPO-SETUP.md](docs/REPO-SETUP.md)
- Contributing: [CONTRIBUTING.md](CONTRIBUTING.md)

## License

[MIT](LICENSE) — same license as Blood.
