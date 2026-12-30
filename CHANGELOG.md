# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [0.2.0] - 2026-12-30

### Changed & Removed (99%+ Less C/C++)

- **Removed vendored `sys/glfw` (GLFW 3.3.8 — 44 files, 1.21 MB) and `sys/miniaudio` (miniaudio 0.11.23 — 6 files, 4.10 MB).**
- **Direct native Win32 + WGL windowing, input, QPC timer, and WinMM PCM audio** moved directly into `sys/win32/csrc/win32_shim.c` (linking OS built-ins `gdi32`, `opengl32`, `winmm` — zero third-party C/C++ libraries!).
- Rewired `marrow.platform`, `marrow.audio`, `examples/triangle`, `examples/sound-player`, `showcase/voxel-architect-lite`, `showcase/pulse-monitor`, and `templates/game` onto `sys.win32` with the same safe zero-`std.Unsafe` APIs.
- Workspace streamlined from 22 to **20** Blood packages.
- Upgraded `showcase/pulse-monitor` (`Marrow Pulse`) with explicit bitmap UI labels (`marrow.gfx.draw_text`), `marrow.ui_kit`, `marrow.audio`, and 60 FPS video (`pulse-demo.mp4`).
- Added official Marrow SVG/PNG icon, `og-marrow.png` social preview card, dedicated `showcase.html`, and Google Search Console verification.

## [0.1.0] - 2026-12-30

### Added

- **Phase 0 (Recon):** Verified Blood `v0.0.26` on Windows 11, live Win32 FFI, `Dep { allow_ffi: true }`, headless `ui.Window`, `wasm32-wasip1` (with LLVM 23.1.7), and audited overlapping first-party Blood packages (`docs/FINDINGS.md`).
- **Phase 1 (Bindings & examples):** Vendored `GLFW 3.3.8` (`sys/glfw`), `miniaudio 0.11.23` (`sys/miniaudio`), and `sys/opengl` subset, plus `examples/sound-player` and `examples/triangle`.
- **Phase 2 (Bindgen & CI):** Pure-Blood `tools/bindgen` (`marrow-bindgen` v0.1) with JSON config, constant/function parsing, `[u8]` slice pair collapsing, `--check` drift mode, and snapshot tests, plus Windows Blood CI (`.github/workflows/ci.yml`).
- **Phase 3 (Safe layers):** Zero-`std.Unsafe` effect-typed wrappers `marrow.platform`, `marrow.gfx` (OpenGL 3D + perspective + quads), and `marrow.audio`.
- **Phase 4 (Porting toolkit):** `marrow.interop` (ABI version checks, status helpers, generational `HandleTable<T>`), pure-Blood `tools/cpp2blood` (`marrow-cpp2blood` v0.1), and updated `docs/porting-guide.md`.
- **Phase 5 (Engine & UI kit):** `marrow.engine` (`FixedStepper`, generational ECS, `PoolTasks` parallel jobs), `marrow.ui_kit` (docking `split_rect`, `InspectorModel`, validated `NodeGraph`, `ThemeTokens`), `examples/voxel-chunk`, and `examples/node-editor`.
- **Phase 6 (Windows layer & packager):** `sys/win32`, `marrow.windows` (DPI, dark mode/High Contrast, DWM Mica/dark titlebar, single-instance guard), pure-Blood `tools/packager` (`marrow-pack`: `app.manifest`, MSIX `AppxManifest.xml`, `winget.yaml`), `examples/tray-app`, and `templates/windows-app`.
- **Phase 7 (Showcase):** Playable 3D Minecraft-style Blood voxel world in `showcase/voxel-architect-lite` (4×4 parallel 16×24×16 chunks, 6 biomes, water/lava, trees, cacti, FPS camera, face culling, RLE compression, ECS, AI node graph, audio/Windows probes).
- **Phase 8 (Templates, Blood site generator & release):** Pure-Blood static site generator `tools/site` (`marrow-site`) generating `site/dist/` on GitHub Pages via `.github/workflows/pages.yml`, plus `templates/game`, `templates/desktop-tool`, and `templates/windows-app`.
