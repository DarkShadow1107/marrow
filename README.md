# Marrow

Toolkit for games, GUI apps and Windows desktop apps in the Blood programming language.

Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language. Marrow is to Blood what React is to JavaScript — a community library/framework layer built on Blood's public toolchain, not part of the language.

> **Community project** — not affiliated with or endorsed by the Blood team (`anomalyco/blood`).
>
> **Status:** pre-alpha / planning — nothing is usable yet. See [PLAN.md](PLAN.md).

## What's inside (planned)

| Package / tool | Purpose | Phase |
|---|---|---|
| `tools/bindgen` | `marrow-bindgen`: C headers (and Khronos XML / win32metadata) to Blood bindings + safe wrappers | Phase 2 |
| `tools/cpp2blood` | C++ to Blood skeleton, C ABI shim and porting report | Phase 4 |
| `tools/packager` | `marrow-pack`: manifest, icons, MSIX, installer template, winget manifest, code signing | Phase 6 |
| `sys/*` | Raw, generated bindings (`glfw`, `sdl3`, `opengl`, `vulkan`, `miniaudio`, `stb`, `cimgui`, `win32`) | Phases 1–2, 6 |
| `packages/math` | Vectors, matrices, quaternions, transforms | Phase 3 |
| `packages/platform` | Window, input (keyboard/mouse/gamepad), timers, clipboard, file dialogs as effects | Phase 3 |
| `packages/gfx` | GPU abstraction: OpenGL first, then Vulkan | Phase 3 |
| `packages/audio` | Safe miniaudio wrapper, 3D positional audio, mixer buses | Phase 3 |
| `packages/imgui` | Safe immediate-mode wrapper over cimgui (migration bridge) | Phase 3 |
| `packages/interop` | Helpers for incremental C++ migration (C ABI shims, handle tables, callbacks) | Phase 4 |
| `packages/ui-kit` | Components on Blood's native `ui`: docking, inspector, node editor, gizmo, themes | Phase 5 |
| `packages/engine` | Fixed-step loop, ECS, scenes, asset pipeline, hot reload, structured-concurrency jobs | Phase 5 |
| `packages/windows` | Win32 window/message loop, DPI v2, dark mode/Mica, tray, toasts, dialogs, known folders | Phase 6 |

## Showcase: `voxel-architect-lite`

The planned flagship demo app proving Marrow works is [`showcase/voxel-architect-lite`](showcase/voxel-architect-lite/README.md) — a small Windows desktop app (with Linux and web builds where possible) built on top of Marrow and derived from Voxel-Sim Architect. It will exercise multithreaded chunk meshing, OpenGL rendering, audio, editor panels, Windows polish and MSIX/winget packaging.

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

Not yet. The repository is currently in the planning / skeleton stage (pre-alpha). Phase 0 will verify Blood on Windows and fill in `docs/FINDINGS.md` before any bindings or APIs are written.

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
