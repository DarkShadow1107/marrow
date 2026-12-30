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
| **13. `tools/ts2blood` & Audited Crypto/Auth Bridge** | Safe NestJS migration | Pure-Blood `marrow-ts2blood` (routes, DTOs, `class-validator` rules, hazard report), zero-SDK dynamic `sys/argon2` & `sys/sodium`, safe `packages/auth`, and `templates/caddy-blood` TLS/mTLS strangler template | `v0.2.5 (Shipped)` — zero reliance on unaudited `std.crypto`/`jwt` |
| **14. `packages/web-kit` (SSR + Actions + WASM Islands)** | Next.js replacement layer | Pure-Blood `marrow.web_kit` (escaped HTML layouts, `:param` routing, HTTP/1.1 serializer, `HttpOnly`/`Secure` cookies, constant-time CSRF & security headers, form actions, progressive WASM islands) + zero-Node.js `examples/ssr-app` | `v0.2.6 (Shipped)` — zero Node.js / `node_modules` |
| **15. Full-Stack Showcase `showcase/brew-lite`** | End-to-end proof | Coffee catalog, cart, exact integer EUR + 9% VAT checkout, CSRF actions, JSON API, SQL DDL, Caddy TLS + Docker Compose & measured `BENCHMARKS.md` (zero Node.js) | `v0.3.0 (Shipped)` |
| **16. `packages/safetensors` & GGUF Model Inspector** | Pure-Blood model inspection | Pure-Blood `.safetensors` parser (8-byte LE length, JSON header, bounds checks, safe tensor slicing, VRAM estimate, zero `std.Unsafe`) + GGUF v2/v3 metadata inspector | `v0.3.1 (Shipped)` |
| **17. `llama.cpp` Part 1: In-Process Dynamic FFI** | Local desktop inference | Zero-SDK dynamic `sys/llama` loader (`llama.dll` / `libllama.so`, fail-closed `-100`) + safe `packages/llama` (`LlamaConfig`, `SamplingParams`, `probe_runtime`, `preflight_gguf` GPU offload planner) + site install picker updated to `@v0.3.2` (11 packages) | `v0.3.2 (Shipped)` |
| **18. `llama.cpp` Part 2: `llama-server` HTTP/SSE Client** | Containerized server inference | Pure-Blood `packages/ai`: text + vision chat payload & HTTP/1.1 builder, SSE stream parser, `SlotGate` (`429` / soft-200 degrade) & `ModelResidency` TTL tracker + site picker updated to `@v0.3.3` (12 packages) | `v0.3.3 (Shipped)` |
| **19. FastAPI Gateway, LangChain-Core & `tools/py2blood`** | Python AI gateway migration | `packages/ai` orchestration (templates, token-budget compaction, SQL-safe pgvector RAG, JSON Schema `response_format`, MCP `tools/call`) + `tools/py2blood` CLI with sidecar hazard report (`rdkit`, `py3Dmol`, `torch`, `pypdf`) + site updated to `@v0.3.4` | `v0.3.4 (Shipped)` |
| **20. Live HTTP/1.1 Server, Client & Chunked SSE** | Live network transport | `packages/web-kit/src/transport.blood` (HTTP/1.1 parser, chunked decoder, SSE event formatter, live TCP client) + `packages/ai/src/transport.blood` (SSE passthrough + live TCP `send_chat_tcp`) | `v0.4.0 (Shipped)` |
| **21. High-Level Audited Auth & Crypto** | Production auth primitives | Dynamic `sys/sodium` XChaCha20-Poly1305 AEAD, `random_bytes` & Ed25519 + safe checked wrappers in `packages/auth` (fail-closed `-100`) | `v0.4.1 (Shipped)` |
| **22. Live Postgres (`pgvector`) & Redis Adapter** | Live DB/cache layer | `packages/data` (`marrow.data`): `PgPool`, PG v3.0 wire framing, `pgvector` literals, transactions, RESP2/RESP3 client & live TCP `redis_exec_tcp` + site picker updated to `@v0.4.2` (13 packages) | `v0.4.2 (Shipped)` |
| **23. Multipart Uploads, Vision & Search Helpers** | Chat uploads & scraping | `multipart/form-data` parser, base64 vision encoder & lightweight HTML text extraction | `v0.4.3 (Planned)` |
| **24. Real Interactive Browser Islands** | Live SSE/UI hydration | Progressive hydration / partial HTML swaps for live SSE chat & cart drawer with zero React | `v0.4.4 (Planned)` |
| **25. Project-Wide Migration Scanners (`--dir`)** | Multi-file porting | Recursive `--dir` scanning & consolidated hazard reports in `tools/ts2blood` and `tools/py2blood` | `v0.4.5 (Planned)` |
| **Ongoing** | Upstream + discoverability | PRs to Blood; FAQ, docs, site articles | ≥ 3 merged upstream PRs; listed on a Blood ecosystem page |

> **Future Showcase (Deferred — Post-v0.3.4):** No AI showcase app is scheduled during `v0.3.1`–`v0.3.4`. Planned candidates after `v0.3.4` are a single-binary Windows 11 Mica local GGUF chat app (`packages/llama` + `packages/windows`) and a Blood AI gateway benchmark fronting `llama-server` + Postgres vs. FastAPI.
