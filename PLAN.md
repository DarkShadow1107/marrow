# Marrow — Engine-Porting, GUI & App Toolkit for the Blood Language

> *Bone marrow is where blood is made.* Marrow is an open-source toolkit that makes it practical to **port existing C/C++ engines to Blood** and to **build GUI apps, Windows desktop apps, tools and games in Blood**, plus a parallel track of **upstream contributions to the Blood compiler/stdlib** ([anomalyco/blood](https://github.com/anomalyco/blood)).

Status: **v0.1.0 shipped** (Phases 0–8 complete; Phases 9–12 planned) · Author: Alexandru Gabriel (Layerline Studio) · Created: 2026-12-30

---

## 1. Why this project

- Blood is a new, pre-alpha systems language (native + WebAssembly, memory safety without GC or lifetime annotations, typed effects via `needs { ... }`, structured concurrency, batteries-included stdlib with a GPU `ui` library, C interop via `extern` / `abi.C` and `@export`).
- What it lacks today (the gap Marrow fills):
  1. **A painless way to call existing C libraries** (GLFW, SDL3, OpenGL, Vulkan, miniaudio, stb, Dear ImGui via cimgui) — hand-writing `extern` declarations does not scale.
  2. **A migration path for existing C/C++ codebases** (game engines, tools) that does not require a big-bang rewrite.
  3. **App/tool-level building blocks** on top of Blood's `ui`: docking, property inspectors, node editors, gizmos, file dialogs, theming.
  4. **A game/app runtime layer**: fixed-step loop, input, math, ECS, assets, hot reload.
  5. **First-class Windows desktop app support**: native Win32 windows, DPI, dark mode/Mica, tray, notifications, file dialogs, MSIX/winget packaging — making Blood a practical choice for shipping Windows apps.
- Why Windows matters: Windows carries a lot of background load; apps that start fast, stay responsive and use little RAM/CPU — instead of heavy runtimes such as Electron/WebView shells — make a visible difference. Native Blood apps (no GC, no bundled browser) fit that goal.
- Real-world proving ground: **Voxel-Sim Architect** (~25.6k lines C++20, GLFW + glad/OpenGL + Dear ImGui + ImGuizmo + miniaudio + FastNoiseLite). If Marrow can port it, Marrow works.

## 2. Facts vs. assumptions (must be confirmed in Phase 0)

| Topic | What public sources say | Confidence | Verify with |
|---|---|---|---|
| C FFI | `extern` + `abi.C`, `@export` for Blood→C | Medium | `blood guide ffi` |
| FFI permissions | Raw FFI/pointers gated behind `needs { std.Unsafe }`; **may be restricted to local packages, not downloaded third-party ones** | Medium — **critical** | `blood guide ffi`, stdlib source, ask maintainers |
| Packages | `package.blood`, `package.lock`, `blood pkg add` | Medium | `blood guide` |
| GPU UI | stdlib `ui` (desktop) and `ui.web` (WASM); Linux needs Vulkan + wgpu-native, macOS Xcode CLT | Medium | `blood guide ui` |
| Windows support | **Unknown** | Low | install + build hello-world and a `ui` window on Windows |
| Concurrency | Structured concurrency (parallel / race / timeouts, scoped tasks) | Medium | `blood guide std` |
| Stability | Pre-alpha; breaking changes between minor versions | High | release notes |

**Rule:** no Marrow API is designed against an assumption still marked Low/Medium. Phase 0 turns every row into "confirmed" or "different — redesign".

## 3. Two tracks

### Track A — The Marrow repo (independent ecosystem project)
Packages that live outside the compiler, iterate fast, and can be adopted by anyone.

### Track B — Upstream contributions to `anomalyco/blood`
Small, reviewable PRs that unblock Track A and improve Blood for everyone. Strategy: **earn trust before proposing big features** — docs → bug fixes → Windows fixes → examples → issue/RFC for larger features → implementation only after maintainer agreement.

## 4. Track A architecture

```
marrow/
├── PLAN.md
├── README.md
├── CONTRIBUTING.md / CODE_OF_CONDUCT.md / SECURITY.md / LICENSE (MIT, same as Blood)
├── AGENTS.md / SKILL.md       # guidance for AI coding agents (contributors / users)
├── docs/
│   ├── FINDINGS.md            # Phase 0 results: what Blood actually supports
│   ├── porting-guide.md       # C++ → Blood idiom map (classes, RAII, templates, inheritance, threads)
│   └── adr/                   # architecture decision records
├── tools/
│   ├── bindgen/               # marrow-bindgen: C headers → Blood extern decls + safe wrappers
│   ├── cpp2blood/             # porting assistant: C++ skeleton → Blood skeleton + TODO report
│   └── packager/              # marrow-pack: app manifest, icon/resources, MSIX, installer, winget manifest, code signing
├── sys/                       # raw, generated, unsafe bindings (one package each)
│   ├── glfw/  sdl3/  opengl/  vulkan/  miniaudio/  stb/  cimgui/  win32/
├── packages/
│   ├── math/                  # vec2/3/4, mat3/4, quat, transforms, SIMD-friendly layout
│   ├── platform/              # window, input (keyboard/mouse/gamepad), timers, clipboard, file dialogs — as effects
│   ├── gfx/                   # GPU abstraction: OpenGL + Vulkan backends (OpenGL first)
│   ├── audio/                 # safe miniaudio wrapper, 3D positional sound, mixer buses
│   ├── imgui/                 # safe immediate-mode wrapper over cimgui (migration bridge)
│   ├── ui-kit/                # components on Blood's native ui: docking, inspector, node editor, gizmo, tree view, themes
│   ├── engine/                # fixed-step loop, ECS, scene, asset pipeline, hot reload, job system on structured concurrency
│   ├── windows/               # Windows app layer: Win32 window + message loop, DPI v2, dark mode/Mica, tray, toasts, dialogs, known folders, single-instance
│   └── interop/               # helpers for incremental C++ migration (C ABI shim patterns, handle tables, callbacks)
├── templates/                 # starter projects: game, desktop-tool, web (ui.web) app, windows-app, winui-shell
├── examples/                  # triangle, imgui-demo, sound-player, tray-app, voxel-chunk, node-editor, falling-sand
├── showcase/
│   └── voxel-architect-lite/  # flagship demo app proving the toolkit works (see §5)
├── site/                      # GitHub Pages docs site (content/ + static/; Blood generator planned — site/SITE-PLAN.md)
└── .github/workflows/         # CI: Windows, Linux, macOS + WASM
```

### 4.1 `marrow-bindgen` (the keystone)
- Input: C headers (via libclang, or Khronos XML registries `gl.xml` / `vk.xml` for OpenGL/Vulkan).
- Output: a `sys/*` package with `extern abi.C` declarations, struct/enum/const mirrors, and a generated **safe layer** that:
  - wraps handles in owned Blood types (destroy on drop),
  - turns error codes into `fails { ... }`,
  - tags functions with effects (e.g. `needs { Gpu }`, `needs { Audio }`) so app code stays effect-typed.
- Config file per library: rename rules, ownership annotations (`creates`/`destroys`), which functions are pure, callback signatures.
- Tests: snapshot tests of generated output; compile-check generated packages in CI.
- **If Phase 0 shows third-party packages cannot use raw FFI**: bindgen generates code *into the user's local project* (vendored `sys/` dirs) instead of published packages, and Track B proposes an upstream "audited FFI package" mechanism.

### 4.2 `cpp2blood` porting assistant
- Uses libclang to read a C++ project (via `compile_commands.json`).
- Emits Blood skeletons for structs, enums, free functions, method signatures, and a **report** of constructs needing manual work (templates, virtual inheritance, raw pointer aliasing, exceptions, globals, threads).
- Generates the **C ABI shim** for a chosen module so C++ and Blood can call each other during migration (the "strangler" pattern).
- Not a transpiler of function bodies at v1 — honest scope: skeleton + shim + report.

### 4.3 GUI story (two layers)
1. **Migration bridge:** `marrow-imgui` (cimgui) so ImGui-based tools port first and redesign later.
2. **Native target:** `marrow-ui-kit` on Blood's `ui` — the components that tool/editor apps always need (dockable panels, property grid with reflection-like derive, node graph editor, 3D gizmo, color/curve editors, file/asset browser, theme tokens).

### 4.4 Engine/runtime
- Game loop with fixed update + interpolated render; frame timing and vsync control.
- ECS (archetype or sparse-set), scenes, serialization.
- Job system built on Blood structured concurrency (chunk generation, meshing).
- Asset pipeline: textures (stb), audio, shaders, hot reload via file-watch effect.

### 4.5 Windows app development (first-class target)
Goal: shipping a polished Windows desktop app in Blood should be as easy as in C#/.NET — without leaving Blood.
- `sys/win32` generated by `marrow-bindgen` from Microsoft's **win32metadata** (the machine-readable Windows API metadata used by windows-rs / CsWin32) instead of hand-parsing `windows.h`.
- `packages/windows` (safe, effect-typed layer, e.g. `needs { Win32 }`):
  - native window + message loop, per-monitor DPI v2, system theme and High Contrast detection,
  - dark title bar, Mica/Acrylic backdrops (DWM), custom title bar hit-testing,
  - system tray icon + menus, toast notifications, taskbar progress / jump lists,
  - common dialogs (IFileDialog open/save/folder), clipboard, drag & drop,
  - Known Folders / AppData paths, scoped registry access, single-instance + file-association activation,
  - minimal COM helpers (ref-counted handles, HRESULT → `fails { ... }`).
- `tools/packager` (`marrow-pack`): app manifest (DPI awareness, long paths, visual styles), icon/version resources, **MSIX** package, optional MSI installer template, **winget** manifest, code-signing hook (signtool) — all driven by one config file in the project.

### 4.6 Full-Stack Web & Backend Migration (Next.js + NestJS → Blood)
Goal: provide a safe, incremental **strangler-pattern** path to migrate simpler TypeScript full-stack apps (Next.js + NestJS, modeled on a simpler Filspresso-like catalog/cart/order app) to Blood without Node.js runtime bloat. See [docs/ts-next-nest-migration.md](docs/ts-next-nest-migration.md).
- **Reuse Blood `v0.0.26` packages:** `http` (HTTP/1.1 & HTTP/2, OpenAPI, SSE, WebSockets), `pg`/`bsqlite`/`sql`, `redis` (early), `pool`, `cache`, `ratelimit`, `config`, `decimal`, `schedule`, `md`/`html`, `pdf`, `ui.web`.
- **Security rule:** Blood's `std.crypto`, `tls`, and `jwt` are pre-alpha and unaudited — terminate TLS/mTLS in **Caddy** and wrap **audited C libraries** (`sys/argon2`, `sys/sodium`) via `marrow-bindgen`.
- **New Marrow components (Phases 13–15):** `tools/ts2blood` (NestJS controller/DTO scanner + hazard report), `packages/web-kit` (SSR + layouts + CSRF/sessions + typed actions + `ui.web` WASM islands), and `showcase/brew-lite`.
- Templates:
  - `templates/windows-app` — Blood-only Win32 app with `ui` or ImGui, Mica window, tray, MSIX in one command.
  - `templates/winui-shell` — WinUI 3 / C# front end hosting a Blood core library via `@export` C ABI (for teams that want native WinUI controls; mirrors Voxel-Sim Architect's existing `winui/` front end).
- Blood's `ui` on Windows: verify its backend in Phase 0; if missing or weak, Windows backend work becomes a Track B contribution.
- Tests: FlaUI UI-automation smoke test of the template app, High Contrast + 125–200 % DPI screenshots, MSIX install/upgrade/uninstall on the `windows-latest` CI runner.

## 5. Showcase project — proof the toolkit works

**`showcase/voxel-architect-lite`** — a small but real Windows desktop app (also built for Linux and the web where possible) written **100 % in Blood on top of Marrow**, derived from Voxel-Sim Architect. It is the README hero, the demo video, and the integration test for every package.

| Feature | Exercises |
|---|---|
| Procedural terrain (noise layers, biomes, ores), multithreaded chunk generation + meshing | `engine` jobs, structured concurrency, `math` |
| OpenGL renderer: chunks, water transparency, day/night sky, fog | `sys/opengl`, `gfx` |
| Fly camera, keyboard/mouse/gamepad | `platform` |
| World editor panel (seed, biome sliders, regenerate), inspector, node graph for mob AI | `imgui` bridge → `ui-kit` |
| Ambient + positional audio (water, lava, rain) | `sys/miniaudio`, `audio` |
| Mica window, dark title bar, tray icon, file dialogs (save/load world) | `windows` |
| One-command MSIX + winget manifest, signed release on GitHub Releases | `packager` |
| Web build of the terrain viewer on GitHub Pages | `ui.web` / WASM target |
| Same seed → same world as the C++ engine (golden test) | `cpp2blood` port path, `interop` |

Milestones: **S1** terrain viewer (window + chunks + camera) → **S2** editor panels + save/load → **S3** audio + weather → **S4** Windows polish + MSIX + web demo → **S5** v0.1 release with video + write-up.

Acceptance: ≥ 60 FPS at 8-chunk render distance on a mid-range laptop; installs via MSIX/winget; app code contains no `std.Unsafe`; README shows Blood app-code line count vs. the toolkit code it relied on.

Smaller focused examples stay in `examples/` (triangle, sound-player, imgui-demo, tray-app, node-editor, falling-sand).

## 6. Track B — upstream contribution plan

Order (each step only after the previous lands or gets maintainer feedback):
1. **Read** CONTRIBUTING, SECURITY, open issues, roadmap; join their discussion channel. Follow their workflow exactly (memory-safety bugs go via private Security Advisories, not public issues).
2. **Docs PRs:** gaps found during Phase 0 (e.g. Windows setup, FFI examples, `ui` cookbook).
3. **Bug reports with minimal repros** found while building Marrow; fix the small ones.
4. **Windows support fixes** in toolchain / `ui` backend if Windows is weak (likely high-value, low-competition area).
5. **Examples upstream:** a GLFW+OpenGL FFI example, a game-loop-in-`ui` example.
6. **Issues/RFCs** (discussion first, code later) for things Marrow needs from the language:
   - trusted/audited FFI packages (if third-party FFI is restricted),
   - C header import or a bindgen hook in the build,
   - gamepad input + raw input in `ui`,
   - frame-loop / custom render pass access in `ui` (embed a 3D viewport),
   - SIMD types or intrinsics.
7. Implement accepted RFCs.

## 7. Phases & exit criteria

| Phase | Goal | Deliverables | Exit criteria |
|---|---|---|---|
| **0. Recon** (1–2 wk) | Learn the real Blood | Install on Windows; run `blood guide`, `guide ffi`, `guide ui`, `guide std`; hello-world, `ui` window, call one C function (e.g. `glfwInit`) from a local package and from a dependency package | `docs/FINDINGS.md` fills every row of §2; go/no-go + redesign notes |
| **1. Hand-written bindings** (2–3 wk) | Prove FFI end-to-end | `sys/glfw`, `sys/opengl` (subset), `sys/miniaudio` by hand; `examples/triangle`, `examples/sound-player` | Triangle + sound run on Windows and Linux in CI |
| **2. bindgen v0.1** (4–6 wk) | Automate | `tools/bindgen` regenerates Phase 1 bindings identically; adds `stb`, `cimgui`, full GL via `gl.xml` | Generated == hand-written (snapshot); `examples/imgui-demo` runs |
| **3. Safe layers** (4 wk) | Ergonomics | `packages/math`, `platform`, `gfx` (GL), `audio`, `imgui` with effects | Examples use zero `std.Unsafe` in app code |
| **4. Porting toolkit** (4–6 wk) | Migration path | `tools/cpp2blood` skeleton + shim + report; `docs/porting-guide.md` | Run on Voxel-Sim Architect: report + one module (e.g. noise/worldgen) ported, same output for same seed |
| **5. ui-kit + engine** (6–8 wk) | App/game dev | docking, inspector, node editor, gizmo; engine loop, ECS, jobs, assets | `examples/voxel-chunk` (multithreaded meshing) and `examples/node-editor` |
| **6. Windows layer** (4–6 wk) | Easy Windows apps | `sys/win32` from win32metadata; `packages/windows`; `tools/packager` (MSIX, winget); `templates/windows-app`, `templates/winui-shell` | Template app: Mica window + tray + dialogs, installs via MSIX, passes FlaUI smoke + DPI/High Contrast checks |
| **7. Showcase** (6–8 wk, overlaps 5–6) | Prove it works | `showcase/voxel-architect-lite` milestones S1–S5 (§5) | §5 acceptance criteria met; video + write-up published |
| **8. Templates & release** (2 wk) | Adoption | `templates/` game / tool / web / windows-app; docs site; v0.1.0 tagged release; launch per §8.4 | New project → running window in < 5 min following README |
| **9. Modern OpenGL 3.3+/4.5 Core & Voxel Upgrade** (v0.3.0-dev, in progress) | Modern GPU rendering | Dynamic GL 3.3+ loader (`wglGetProcAddress`), GLSL shader compilation & VBO helpers (`marrow.gfx.gl3`), greedy chunk meshing, per-vertex ambient occlusion, and chunk frustum culling shipped; Khronos `gl.xml` full bindings & dynamic skybox next | `gl3=true`, greedy quads < naive quads, ≥ 120 FPS at 12-chunk render distance |
| **10. Vulkan Backend & Multi-GPU `marrow.gfx`** (v0.2.2, in progress) | Explicit GPU backend | Zero-SDK dynamic `sys/vulkan` loader (`vulkan-1.dll`), `marrow.gfx.probe_vulkan()` / `select_backend()` multi-GPU selection, compute queue detection, and `examples/vulkan-probe` shipped; swapchain/render-pass/command-buffer rendering & `vk.xml` bindings next | `marrow-vk-probe.exe` reports live GPU + API version; `triangle` & `voxel-architect-lite` clean under validation layers |
| **11. Deep Windows 11 Native Layer & 3 Windows Showcase Apps** (v0.2.3, shipped) | First-class Win11 apps | DPAPI (`CryptProtectData`), Clipboard, System Tray (`Shell_NotifyIconA`), File Dialog probe & Global Hotkey probe in `marrow.windows`; shipped **Marrow Pulse**, **Marrow Files** (FTP/SFTP bookmarks + DPAPI, ready to extract to `Marrow-Files`), and **Marrow Desk** (HTTP/API latency workbench) | All 3 Windows showcase apps build, pass tests, capture real screenshots, and generate `app.manifest` / `AppxManifest.xml` / `winget.yaml` |
| **12. WebAssembly `ui.web` Live Island & Ecosystem Launch** (v0.2.4, shipped) | Adoption & upstream | Compiled real pure-Blood `examples/wasm-island` → `marrow-island.wasm` (`--target wasm32-wasip1`) embedded live in the **Beat** simulator on GitHub Pages; created `docs/ECOSYSTEM.md` curated Blood + Marrow hub; automated releases (`v0.2.1`–`v0.2.4`) | Live `.wasm` island runs on Pages with passing unit tests & `security-audit.yml` verification |
| **13. `tools/ts2blood` & Audited Crypto/Auth Bridge** (v0.2.5, shipped) | Safe backend migration | Pure-Blood `marrow-ts2blood` scanning NestJS controllers/DTOs/validators/services → Blood `http` route skeletons + hazard report; zero-SDK dynamic `sys/argon2` & `sys/sodium` + zero-`std.Unsafe` `packages/auth` policy/probe layer + `templates/caddy-blood` TLS/mTLS strangler template | Generates runnable route skeletons & hazard report from `orders.controller.ts`; zero production reliance on unaudited `std.crypto`/`jwt` |
| **14. `packages/web-kit` (SSR + Actions + WASM Islands)** (v0.2.6, shipped) | Next.js replacement layer | Pure-Blood `marrow.web_kit` (HTML escaping, layouts, `:param` route matching, HTTP/1.1 serialization, `HttpOnly`/`Secure`/`SameSite` cookies, constant-time CSRF verification, security headers, form-action guards, progressive WASM islands) + zero-Node.js `examples/ssr-app` | `ssr-app` renders with zero Node.js / `node_modules` and passes XSS, security-header & CSRF reject/accept tests |
| **15. Full-Stack Showcase `showcase/brew-lite`** (v0.3.0, shipped) | End-to-end proof (Filspresso-lite) | Simpler coffee catalog, cart, exact integer EUR + 9% VAT checkout, CSRF-protected form actions, JSON API, Postgres/SQLite DDL, progressive WASM island, `Dockerfile`, `Caddyfile`, `docker-compose.yml`, and measured local benchmarks (`BENCHMARKS.md`) | Runs end-to-end with zero Node.js & zero `std.Unsafe`, passes SSR/XSS/CSRF/checkout tests, and ships Caddy + Docker Compose deployment |
| **16. `packages/safetensors` & GGUF Model Inspector** (v0.3.1, shipped) | Pure-Blood model inspection | Pure-Blood `.safetensors` parser (8-byte LE header length, JSON metadata, `__metadata__` skip, dtype/shape/offset bounds checks, safe tensor byte slicing, VRAM estimate, zero `std.Unsafe`) + GGUF v2/v3 metadata inspector (`architecture`, `model_name`, `quant_name`, `context_length`, VRAM estimate) | Parses fixture `.safetensors` & `.gguf` headers, rejects malformed/truncated/mismatched inputs, zero `std.Unsafe` |
| **17. `llama.cpp` Integration — Part 1: In-Process Dynamic FFI** (v0.3.2, shipped) | Local desktop inference | Zero-SDK dynamic loader (`LoadLibraryA("llama.dll")` / `dlopen("libllama.so")`, matching `sys/vulkan`'s pattern) isolating all `std.Unsafe` in `sys/llama`, with safe `packages/llama` wrappers (`LlamaConfig`, `SamplingParams`, `probe_runtime`, `preflight_gguf` full/partial GPU offload) + docs site install picker updated to `@v0.3.2` (11 packages) | Unit checks pass with fail-closed `-100` when DLL absent and zero `std.Unsafe` in `packages/llama` |
| **18. `llama.cpp` Integration — Part 2: `llama-server` HTTP/SSE Client & Residency** (v0.3.3, shipped) | Containerized server inference | Pure-Blood `packages/ai` (`caps: []`, zero `std.Unsafe`): OpenAI/`llama-server` `/v1/chat/completions` text + vision payload builder, HTTP/1.1 request builder, SSE token stream parser (`collect_sse_stream`), `SlotGate` (`Acquired`/`DegradeSoft200`/`Reject429`), and `ModelResidency` TTL tracker + site picker updated to `@v0.3.3` (12 packages) | Reconstructs streamed SSE tokens + `[DONE]`, enforces slot limits & `429` degradation, zero `std.Unsafe` |
| **19. FastAPI Gateway, LangChain-Core Orchestration & `tools/py2blood`** (v0.3.4, shipped) | Python AI gateway migration | `packages/ai/src/orchestration.blood` (`render_template`, token-budget `compact_messages`, SQL-safe `build_pgvector_query` + `format_rag_context`, JSON Schema `response_format` builder, MCP `tools/call` allowlist & JSON-RPC 2.0 builder) + pure-Blood `tools/py2blood` (`marrow-py2blood` scanning FastAPI routes, Pydantic models & Python-only sidecar hazards `rdkit`/`py3Dmol`/`torch`/`pypdf`) + site updated to `@v0.3.4` | Generates runnable route skeletons + sidecar hazard report from `ai_gateway.py`; orchestration unit tests pass |
| **20. Live HTTP/1.1 Server, Outbound Client & Chunked SSE Passthrough** (v0.4.0, shipped) | Live network transport | `packages/web-kit/src/transport.blood` (HTTP/1.1 request/response parsers, chunked decoder, SSE event formatter, live TCP `http1_roundtrip_tcp` on `std.sys.Net`) + `packages/ai/src/transport.blood` (SSE passthrough headers/chunks, live TCP `send_chat_tcp`) | Request/response/chunked/SSE unit tests pass; live `std.sys.Net` transport compiles with zero `std.Unsafe` |
| **21. High-Level Audited Auth & Crypto** (v0.4.1, shipped) | Production auth primitives | Dynamic `sys/sodium` XChaCha20-Poly1305 AEAD, `random_bytes` & Ed25519 signing/verify + safe zero-`std.Unsafe` `packages/auth` checked wrappers (`hash_password_checked`, `verify_password_checked`, `aead_seal_checked`, `aead_open_checked`, `ed25519_sign_checked`, `ed25519_verify_checked`) | Fail-closed `-100` when host libs absent; OWASP/size validation tests pass |
| **22. Live Postgres (`pgvector`) & Redis Adapter** (v0.4.2, shipped) | Live DB/cache layer | New `packages/data` (`marrow.data`, zero `std.Unsafe`, `caps: [.Net]`): `PgPool`, PostgreSQL v3.0 startup/`'Q'` query wire framing, `format_pgvector_literal`, transaction SQL helpers, RESP2/RESP3 encoder/parser, session/rate-limit commands & live TCP `redis_exec_tcp` + site picker updated to `@v0.4.2` (13 packages) | Wire protocol & RESP unit tests pass; live TCP helper compiles with zero `std.Unsafe` |
| **23. Multipart Uploads, Vision & Search Helpers** (v0.4.3, planned) | Chat uploads & scraping | `multipart/form-data` parser in `packages/web-kit` (for image/PDF chat uploads), base64 encoder for vision `image_url`, and lightweight HTML text extraction in `packages/ai` | Parses multipart boundaries/files & extracts clean text without Python/Playwright |
| **24. Real Interactive Browser Islands** (v0.4.4, planned) | Live SSE/UI hydration | Event/state hydration over `ui.web` WASM or HTML-over-the-wire partial swaps for live SSE chat streaming, cart drawer, and Playground UI with zero React/Next.js | Interactive island demo updates DOM from SSE stream without React |
| **25. Project-Wide Migration Scanners (`--dir`)** (v0.4.5, planned) | Multi-file porting | Recursive `--dir` workspace scanning for `tools/ts2blood` and `tools/py2blood` emitting a multi-file Blood module tree + consolidated Filspresso hazard report | Scans a multi-file directory tree and emits consolidated report + module stubs |
| **Ongoing** | Track B + discoverability | PRs per §6; FAQ, docs, blog per §8 | ≥ 3 merged upstream PRs by v0.1.0; listed on at least one Blood ecosystem page |

Timelines are estimates for a solo developer working part-time; pre-alpha churn in Blood will stretch them.

## 8. Discoverability — SEO, AEO and getting linked to Blood

Goal: when someone searches — or asks an AI assistant — "how do I make a game / GUI / Windows app in Blood?", Marrow is the answer, honestly and visibly connected to the Blood project.

### 8.1 Naming & repo metadata
- Repo `marrow`, but the description always pairs it with Blood: *"Marrow — toolkit for games, GUI and Windows apps in the Blood programming language (bindgen, C++ porting, ui-kit)."*
- GitHub topics: `blood-lang`, `blood-language`, `blood`, `gamedev`, `game-engine`, `gui`, `windows`, `win32`, `bindgen`, `ffi`, `cpp-to-blood`, `wasm`.
- Custom social-preview image (logo + "for the Blood language"); website field → docs site.
- Clear "Community project — not affiliated with anomalyco/Blood" note; follow their name/logo usage rules.

### 8.2 Answer-engine optimisation (AEO / GEO — being cited by AI assistants)
- README's first sentence is a quotable definition: "Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language."
- FAQ phrased as real questions ("How do I call a C library from Blood?", "How do I port a C++ engine to Blood?", "Can I build a Windows app with Blood?", "How do I package a Blood app as MSIX?") with short direct answers + code.
- Docs site on GitHub Pages (`https://DarkShadow1107.github.io/marrow/`, no paid domain), to be generated with Blood itself (see [site/SITE-PLAN.md](site/SITE-PLAN.md)), with `sitemap.xml`, crawler-friendly `robots.txt`, `llms.txt` / `llms-full.txt`, JSON-LD `SoftwareSourceCode` structured data, one page per question, stable URLs, last-updated dates.
- Ship an **agent skill file** (`SKILL.md` / `AGENTS.md`) teaching coding agents how to use Marrow — Blood itself is built for AI agents and ships such files, so this is the most on-brand AEO lever.
- Keep docs factual, versioned and runnable — answer engines favour precise, current, consistent sources.

### 8.3 Getting linked from the Blood ecosystem (strongest signal)
Marrow is **not part of the Blood language** — it is an ecosystem library/framework built on top of it, the way React is built on JavaScript (React is not in the JavaScript spec, yet everyone finds it when they search "build a UI in JavaScript"). Being "linked to Blood" therefore means being discoverable wherever Blood developers look for libraries:
1. **Package index:** publish Marrow packages to Blood's package registry (if/when one exists) with full metadata and keywords — like React on npm.
2. **Ecosystem lists:** get listed on any official "community / ecosystem / built with Blood" page; if none exists, create **`awesome-blood`** (curated Blood libraries, tools and learning resources, including other people's projects) — a hub that also links to Marrow.
3. **Upstream contributions (§6):** merged PRs to Blood make you a known contributor; maintainers are then more likely to point users to your library. Upstream docs/examples mention Marrow only where maintainers agree.
4. **Dependents & templates:** every app made from Marrow templates links back to Marrow (README badge "Built with Marrow"), and GitHub's dependency graph shows dependents — the same network effect React gets from create-react-app/Next.js projects.
5. **Helpful presence** in Blood's GitHub Discussions/Discord: answer questions, link docs only when relevant.

### 8.4 Content (GitHub + GitHub Pages only, for now)
- All content lives in the repo and on the GitHub Pages site: README FAQ, docs pages, devlog/blog posts as site pages, showcase GIF/video in the README and on the site.
- Planned articles (published on the site): Blood FFI first impressions → writing a bindgen for a new language → porting a 25k-line C++ voxel engine → shipping a lean Blood app on Windows (MSIX/winget).
- Tagged releases + CHANGELOG; GitHub Releases notes double as announcements.
- External posting (Show HN, Reddit, dev.to, social media) is **deferred** until the showcase works; revisit at v0.1.0.

### 8.5 Measure
GitHub traffic/referrers, stars over time, Google Search Console for the docs site, and periodic checks of whether ChatGPT/Gemini/Claude/Perplexity cite Marrow for the FAQ questions.

Don't: buy stars, spam forums, imply official endorsement, or keyword-stuff.

## 9. Quality bar

- CI on Windows, Linux, macOS + WASM build of web examples.
- `blood test` for every package; snapshot tests for bindgen/cpp2blood output.
- Headless rendering tests via Mesa llvmpipe (software GL) in CI.
- Pin the Blood version per release; a scheduled CI job builds against Blood `main` to catch breaking changes early.
- Every `sys/*` package documents which upstream library version/commit it targets.
- Unsafe code confined to `sys/*` and `interop/`; lint/grep check that `packages/*` app-facing APIs don't require `std.Unsafe`.

## 10. Risks & mitigations

| Risk | Impact | Mitigation |
|---|---|---|
| Third-party packages can't use raw FFI | Breaks "publish bindings as packages" | Vendored generation mode; upstream RFC for audited FFI packages |
| Blood breaking changes | Constant rework | Pin versions, nightly canary CI, keep generated code regenerable |
| Weak Windows support | Main dev machine blocked | Contribute fixes upstream (Track B), use WSL/Linux CI meanwhile |
| Blood's `ui` can't host a custom 3D viewport | ui-kit can't do editors | Use cimgui bridge; RFC for render-pass access |
| Scope creep | Never ships | Phase exit criteria; v0.1 = bindgen + platform/gfx/audio + one template |
| Upstream overlap (maintainers build the same thing) | Duplicate work | Talk to maintainers in Phase 0; position Marrow as complementary or upstream pieces |
| Win32/COM surface is huge | Windows layer never "done" | Generate from win32metadata; hand-wrap only what templates + showcase need |
| WinUI 3 can't be driven from Blood directly | No native WinUI controls | `winui-shell` template: C# WinUI front end + Blood core via C ABI |
| Confusion with the official Blood project | Trust / trademark issues | Clear "community project" disclaimer; follow maintainers' guidance |

## 11. Portfolio angle

- Pin **Marrow** with: the `voxel-architect-lite` showcase video (MSIX install → terrain → editor), animated GIF (triangle → ImGui → voxel chunk), "Porting a 25k-line C++ engine to Blood" write-up, links to merged upstream PRs.
- Blog series: (1) First impressions of Blood FFI, (2) Writing a bindgen for a new language, (3) Strangler-pattern porting of a voxel engine.

## 12. Decisions & open questions

Resolved 2026-12-30:
1. **Name & license:** Marrow, **MIT** (same as Blood).
2. **Repo:** monorepo — toolkit + showcase test example together.
3. **GPU backends:** OpenGL and Vulkan (OpenGL first for porting and the showcase, Vulkan next).
4. **Upstream interest:** unknown — target audience is future Blood developers/users who want lean, fast Windows apps; still ask maintainers in Phase 0.
5. **Docs domain:** GitHub Pages only (`https://DarkShadow1107.github.io/marrow/`), no paid domain.
6. **Showcase name:** `voxel-architect-lite`.
7. **GitHub username:** `DarkShadow1107` (`https://github.com/DarkShadow1107/marrow`).

Still open:
- None blocking Phase 0.

## 13. Immediate next steps

1. Repo skeleton created (2026-12-30). Next: push to GitHub and follow docs/REPO-SETUP.md (description, topics, Pages).
2. Install Blood on Windows; record every step and problem in `docs/FINDINGS.md`.
3. Answer the FFI-permission question (§2) before writing any binding code.
4. Open a friendly intro discussion on `anomalyco/blood` describing Marrow and asking about FFI packages and Windows status.
5. Create the GitHub repo early with the description and topics from §8.1, and check whether an `awesome-blood` list already exists.

## 14. AI & Python-Gateway Track (v0.3.1–v0.3.4, Planned)

This track extends Marrow beyond GUI/game development and the TypeScript/Next/Nest track (Phases 13–15) into local model inspection, `llama.cpp` inference, FastAPI gateway replacement, and LangChain-core orchestration — while keeping every `std.Unsafe` boundary isolated inside `sys/` and keeping heavy Python scientific extensions out of Blood.

- **Phase 16 (`v0.3.1`) — `packages/safetensors` & GGUF Model Inspector**
  - Pure-Blood `.safetensors` parser (zero `std.Unsafe`): reads the 8-byte little-endian header length, parses JSON tensor metadata, validates dtypes/shapes/byte offsets against file length, and exposes safe tensor byte slices.
  - Safe model-inspector helper built on top of Blood `v0.0.28`'s built-in `gguf` *(early)* package to report quantization type, context length, tensor counts, and rough VRAM requirements before loading a model.
- **Phase 17 (`v0.3.2`) — `llama.cpp` Integration, Part 1: In-Process Dynamic FFI (`sys/llama` + `packages/llama`)**
  - Uses the same zero-SDK dynamic loader pattern as `sys/vulkan` (`LoadLibraryA("llama.dll")` / `dlopen("libllama.so")`) so Marrow builds cleanly with no `llama.cpp` SDK installed.
  - All raw C ABI / `std.Unsafe` calls stay strictly inside `sys/llama`. App-facing `packages/llama` exposes safe wrappers for model load, context setup, tokenization, streaming token callbacks, and embeddings for **single-binary offline/desktop Windows apps** (zero Python, zero Docker).
- **Phase 18 (`v0.3.3`) — `llama.cpp` Integration, Part 2: `llama-server` HTTP/SSE Client & Residency (`packages/ai`)**
  - Pure-Blood HTTP/1.1+HTTP/2 and SSE streaming client built on Blood's `http` package for dedicated `llama.cpp` (`llama-server`) and OpenAI-compatible containers (text and vision).
  - Keeps GPU VRAM isolated from the API server process, avoids crashing the gateway on GPU OOM, and mirrors production concurrency gating: bounded wait queues, soft degradation / `429` responses under contention, and model residency tracking.
- **Phase 19 (`v0.3.4`) — FastAPI Gateway, LangChain-Core Orchestration & `tools/py2blood`**
  - **FastAPI gateway layer in Blood:** `http` routing, SSE streaming, token-budget prompt compaction, PostgreSQL (`sql.pg`), and Redis (`redis`). *Security caveat:* Blood's `tls` and `redis` packages are early/unaudited — run Postgres/Redis on private internal/Docker networks and terminate TLS in Caddy.
  - **LangChain-core orchestration in `packages/ai`:** prompt templates, composable chains, RAG retrieval over Postgres/pgvector, structured JSON output constrained via Blood's built-in `grammar` package, and tool-calling agents built on Blood's built-in `mcp` package.
  - **`tools/py2blood` CLI:** scans FastAPI `@app.get`/`@app.post` routes and Pydantic models into Blood `http` route skeletons and typed structs, and emits a **hazard report** flagging Python-only C-extension libraries (`rdkit`, `py3Dmol`, `torch`, `pypdfium2`) that should remain in a tiny HTTP/gRPC Python sidecar rather than being rewritten in Blood.

### Future Showcase (Deferred — Post-v0.3.4)

No showcase app is scheduled during `v0.3.1`–`v0.3.4`; the phases above deliver and test the packages and CLI first. Candidate showcases to plan after `v0.3.4`:
1. **Local Desktop GGUF Chat (`showcase/local-chat`):** Single-binary Windows 11 Mica desktop app combining `packages/llama`, `packages/safetensors`, and `packages/windows` with zero Python/Docker dependencies.
2. **Blood AI Gateway Benchmark:** Blood + `packages/ai` fronting `llama-server` + Postgres (`sql.pg`) + Redis (`redis`) behind Caddy, benchmarked for RSS memory, cold-start time, and p95 SSE latency against a FastAPI gateway.

## 15. Production Backend & Filspresso Migration Track (v0.4.0–v0.4.5)

This 6-phase track hardens Marrow from pure-Blood foundations into a production backend toolkit capable of migrating **85–90% of `filspresso_next`** (keeping **PostgreSQL/pgvector**, **Redis**, **`llama.cpp` containers**, **Caddy TLS/mTLS**, and a tiny Python sidecar solely for **RDKit/py3Dmol** chemistry rendering):

- **Phase 20 (`v0.4.0`) — Live HTTP/1.1 Server, Outbound Client & Chunked SSE Passthrough:** `packages/web-kit/src/transport.blood` and `packages/ai/src/transport.blood` on `std.sys.Net` (zero `std.Unsafe`).
- **Phase 21 (`v0.4.1`) — High-Level Audited Auth & Crypto:** Dynamic XChaCha20-Poly1305 AEAD and Ed25519 signing/verify in `sys/sodium` + safe checked wrappers in `packages/auth` (fail-closed `-100`).
- **Phase 22 (`v0.4.2`) — Live Postgres (`pgvector`) & Redis Adapter:** `packages/data` (`marrow.data`) with `PgPool`, PG v3.0 wire framing, `pgvector` literals, transactions, and RESP2/RESP3 client over `std.sys.Net`.
- **Phase 23 (`v0.4.3`) — Multipart Uploads, Vision & Search Helpers:** `multipart/form-data` parsing, base64 vision encoding, and lightweight HTML text extraction.
- **Phase 24 (`v0.4.4`) — Real Interactive Browser Islands:** Progressive hydration and partial HTML/SSE swaps without React or Next.js.
- **Phase 25 (`v0.4.5`) — Project-Wide Migration Scanners (`--dir`):** Recursive multi-file scanning and consolidated hazard reporting in `tools/ts2blood` and `tools/py2blood`.
