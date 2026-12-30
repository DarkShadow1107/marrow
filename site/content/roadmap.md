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
| **9. Modern OpenGL 3.3+/4.5 Core & Voxel Upgrade** | Modern GPU rendering | Dynamic GL 3.3+ loader, GLSL shaders & VBOs (`marrow.gfx.gl3`), greedy chunk meshing, per-vertex AO & frustum culling shipped; Khronos `gl.xml` & skybox next | `v0.3.0-dev (In progress)` |
| **10. Vulkan Backend & Multi-GPU `marrow.gfx`** | Explicit GPU backend | Zero-SDK dynamic `sys/vulkan` loader, `probe_vulkan()`, `select_backend()`, compute queue probe & `examples/vulkan-probe` shipped; swapchain/pipeline rendering & `vk.xml` next | `v0.2.2 (In progress)` |
| **11. Deep Windows 11 Layer & 3 Showcase Apps** | First-class Win11 apps | DPAPI, Clipboard, System Tray, File Dialog & Hotkey probes in `marrow.windows`; **Marrow Pulse**, **Marrow Files** (FTP/SFTP + DPAPI), and **Marrow Desk** shipped with real screenshots & MSIX/winget manifests | `v0.2.3 (Shipped)` |
| **12. WASM Live Island & Ecosystem Directory** | Adoption & upstream | Compiled real pure-Blood `examples/wasm-island` → `marrow-island.wasm` embedded live in **Beat** on Pages + `docs/ECOSYSTEM.md` curated hub | `v0.2.4 (Shipped)` |
| **13. `tools/ts2blood` & Audited Crypto/Auth Bridge** | Safe NestJS migration | `marrow-ts2blood` scanning NestJS controllers/DTOs → Blood `http` routes + hazard report; `sys/argon2` & `sys/sodium` + Caddy TLS/mTLS template | `v0.2.5 (Planned)` — zero reliance on unaudited `std.crypto`/`jwt` |
| **14. `packages/web-kit` (SSR + Actions + WASM Islands)** | Next.js replacement layer | SSR HTML renderer on Blood `http` + `html` + `md`, layouts, CSRF/cookie sessions, typed actions, and optional `ui.web` WASM islands | `v0.2.6 (Planned)` — zero Node.js / `node_modules` |
| **15. Full-Stack Showcase `showcase/brew-lite`** | End-to-end proof | Simpler Filspresso-inspired coffee catalog, cart, `decimal` pricing & orders app in Blood + Caddy + Docker Compose with benchmarks vs. Node.js | `v0.3.0 (Planned)` |
| **Ongoing** | Upstream + discoverability | PRs to Blood; FAQ, docs, site articles | ≥ 3 merged upstream PRs; listed on a Blood ecosystem page |
