---
title: Roadmap — Marrow
description: Phased development roadmap for Marrow, from Phase 0 Blood verification through Windows packaging, voxel-architect-lite showcase and v0.1.0 release.
slug: roadmap
---

# Roadmap

Timelines are estimates for a solo developer working part-time; pre-alpha churn in Blood will stretch them.

| Phase | Goal | Deliverables | Exit criteria |
|---|---|---|---|
| **0. Recon** (1–2 wk) | Learn the real Blood | Install on Windows; run `blood guide`, `guide ffi`, `guide ui`, `guide std`; hello-world, `ui` window, call one C function from a local package and from a dependency package | `docs/FINDINGS.md` verified; go/no-go + redesign notes |
| **1. Hand-written bindings** (2–3 wk) | Prove FFI end-to-end | `sys/glfw`, `sys/opengl` (subset), `sys/miniaudio` by hand; `examples/triangle`, `examples/sound-player` | Triangle + sound run on Windows and Linux in CI |
| **2. bindgen v0.1** (4–6 wk) | Automate | `tools/bindgen` regenerates Phase 1 bindings identically; adds `stb`, `cimgui`, full GL via `gl.xml` | Generated == hand-written (snapshot); `examples/imgui-demo` runs |
| **3. Safe layers** (4 wk) | Ergonomics | `packages/math`, `platform`, `gfx` (OpenGL + Vulkan), `audio`, `imgui` with effects | Examples use zero `std.Unsafe` in app code |
| **4. Porting toolkit** (4–6 wk) | Migration path | `tools/cpp2blood` skeleton + shim + report; `docs/porting-guide.md` | Run on Voxel-Sim Architect: report + one module ported, same output for same seed |
| **5. ui-kit + engine** (6–8 wk) | App/game dev | Docking, inspector, node editor, gizmo; engine loop, ECS, jobs, assets | `examples/voxel-chunk` and `examples/node-editor` |
| **6. Windows layer** (4–6 wk) | Easy Windows apps | `sys/win32` from win32metadata; `packages/windows`; `tools/packager` (MSIX, winget); `templates/windows-app`, `templates/winui-shell` | Template app: Mica window + tray + dialogs, installs via MSIX, passes FlaUI smoke + DPI/High Contrast checks |
| **7. Showcase** (6–8 wk, overlaps 5–6) | Prove it works | `showcase/voxel-architect-lite` milestones S1–S5 | Acceptance criteria met; video + write-up published |
| **8. Templates & release** (2 wk) | Adoption | `templates/` game / tool / web / windows-app; docs site; v0.1.0 tagged release | New project to running window in < 5 min following README |
| **Ongoing** | Upstream + discoverability | PRs to Blood; FAQ, docs, site articles | ≥ 3 merged upstream PRs by v0.1.0; listed on at least one Blood ecosystem page |
