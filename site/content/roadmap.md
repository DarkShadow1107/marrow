---
title: Roadmap — Marrow
description: Phased development roadmap for Marrow, from Phase 0 Blood verification through Windows packaging, voxel-architect-lite showcase and v0.1.0 release.
slug: roadmap
---

# Roadmap

Timelines are estimates for a solo developer working part-time; pre-alpha churn in Blood will stretch them.

| Phase | Goal | Deliverables | Exit criteria |
|---|---|---|---|
| **0. Recon** (1–2 wk) | Learn the real Blood | Install on Windows; run `blood guide`, `guide ffi`, `guide ui`, `guide std`; hello-world, `ui` window, call one C function from a local package and from a dependency package | `v0.1.0 (Done)` |
| **1. Hand-written bindings** (2–3 wk) | Prove FFI end-to-end | `sys/glfw`, `sys/opengl` (subset), `sys/miniaudio` by hand; `examples/triangle`, `examples/sound-player` | `v0.1.0 (Done)` |
| **2. bindgen v0.1** (4–6 wk) | Automate | `tools/bindgen` regenerates Phase 1 bindings identically; adds `stb`, `cimgui`, full GL via `gl.xml` | `v0.1.0 (Done)` |
| **3. Safe layers** (4 wk) | Ergonomics | `packages/platform`, `gfx` (OpenGL), `audio` with effects | `v0.1.0 (Done)` |
| **4. Porting toolkit** (4–6 wk) | Migration path | `tools/cpp2blood` skeleton + shim + report; `docs/porting-guide.md` | `v0.1.0 (Done)` |
| **5. ui-kit + engine** (6–8 wk) | App/game dev | Docking, inspector, node editor, theme tokens; engine loop, ECS, jobs | `v0.1.0 (Done)` |
| **6. Windows layer** (4–6 wk) | Easy Windows apps | `sys/win32`; `packages/windows`; `tools/packager` (MSIX, winget); `templates/windows-app` | `v0.1.0 (Done)` |
| **7. Showcase** (6–8 wk) | Prove it works | `showcase/voxel-architect-lite` playable infinite 3D voxel world + 60 FPS video | `v0.1.0 (Done)` |
| **8. Templates & release** (2 wk) | Adoption | `templates/` game / tool / windows-app; docs site; `v0.1.0` tagged release | `v0.1.0 (Done)` |
| **9. Modern OpenGL 3.3+/4.5 Core & Voxel Upgrade** | Modern GPU rendering | Full modern OpenGL bindings from Khronos `gl.xml` via `marrow-bindgen`; GLSL shaders, VBO/VAO/EBO batching, greedy chunk meshing, per-vertex AO, frustum culling, day/night skybox | `v0.2 (Planned)` — ≥ 120 FPS at 12-chunk distance; zero fixed-function GL in `gfx.gl3` |
| **10. Vulkan Backend & Multi-GPU `marrow.gfx`** | Explicit GPU backend | `sys/vulkan` from Khronos `vk.xml` via `marrow-bindgen`; Vulkan instance/device/swapchain/render-pass/pipeline/command-buffer backend behind `marrow.gfx` (`GfxBackend.OpenGL` \| `GfxBackend.Vulkan`) + optional compute meshing hook | `v0.3 (Planned)` — `triangle` & `voxel-architect-lite` clean under validation layers |
| **11. Deep Windows 11 Layer & 3 Showcase Apps** | First-class Win11 apps | `win32metadata` generator mode in `marrow-bindgen`; system tray (`Shell_NotifyIconW`), native toasts, COM `IFileDialog`, global hotkeys; 3D positional audio; **Marrow Pulse** (v0.1 built!), **Marrow Vault**, **Marrow Desk** | `v0.4 (Planned)` — MSIX + winget + DPI/High Contrast checks |
| **12. WASM `ui.web` Live Island & Ecosystem Launch** | Adoption & upstream | Real Blood `ui.web` WASM `Beat` & terrain demo on Pages; ≥ 3 upstream PRs to `anomalyco/blood`; `awesome-blood`; signed GitHub Releases | `v0.5 (Planned)` |
| **13. `tools/ts2blood` & Audited Crypto/Auth Bridge** | Safe NestJS migration | `marrow-ts2blood` scanning NestJS controllers/DTOs → Blood `http` routes + hazard report; `sys/argon2` & `sys/sodium` + Caddy TLS/mTLS template | `v0.6 (Planned)` — zero reliance on unaudited `std.crypto`/`jwt` |
| **14. `packages/web-kit` (SSR + Actions + WASM Islands)** | Next.js replacement layer | SSR HTML renderer on Blood `http` + `html` + `md`, layouts, CSRF/cookie sessions, typed actions, and optional `ui.web` WASM islands | `v0.7 (Planned)` — zero Node.js / `node_modules` |
| **15. Full-Stack Showcase `showcase/brew-lite`** | End-to-end proof | Simpler Filspresso-inspired coffee catalog, cart, `decimal` pricing & orders app in Blood + Caddy + Docker Compose with benchmarks vs. Node.js | `v0.8 (Planned)` |
| **Ongoing** | Upstream + discoverability | PRs to Blood; FAQ, docs, site articles | ≥ 3 merged upstream PRs; listed on a Blood ecosystem page |
