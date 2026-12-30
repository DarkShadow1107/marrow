# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [0.4.2] - 2026-12-31

### Added (Phase 22 — Live Postgres (`pgvector`) & Redis Adapter)

- **`packages/data` (`marrow.data`, `caps: [.Net]`, zero `std.Unsafe`)**:
  - `pg.blood`: `PgPool` (`new_pg_pool`, `pg_pool_acquire`, `pg_pool_release`), PostgreSQL v3.0 wire protocol startup packet & Simple Query (`'Q'`) builders, deterministic `format_pgvector_literal`, and transaction SQL helpers (`BEGIN`/`COMMIT`/`ROLLBACK`).
  - `redis.blood`: RESP2/RESP3 command encoder (`encode_resp_command`), reply parser (`parse_resp_reply` for `+`, `-`, `:`, `$`, `$-1`), session/rate-limit helpers (`SET EX`, `GET`, `DEL`, `INCR`, `EXPIRE`), and live TCP `redis_exec_tcp` on `std.sys.Net`.
- **Site & installs**: Updated `MARROW_VERSION`, interactive picker (**13 packages**), `README.md`, starter templates, and synced `site/static/` to **`v0.4.2`**.
- **Workspace & CI**: Expanded to **38 lean Blood workspace members**; wired `marrow.data` into `ci.yml`, `linux-ci.yml`, `security-audit.yml`, and `release.yml`.

## [0.4.1] - 2026-12-31

### Added (Phase 21 — High-Level Audited Auth & Crypto)

- **`sys/sodium`**: Dynamic zero-SDK loading of `crypto_aead_xchacha20poly1305_ietf_encrypt/decrypt`, `crypto_sign_ed25519_keypair/detached/verify_detached`, and `randombytes_buf` (`random_bytes`), plus Ed25519 size constants (`32`/`64`/`64`), failing closed with `-100` if `libsodium` is absent.
- **`packages/auth`** (zero `std.Unsafe`): Added `CryptoOutcome`, `PasswordCheck`, `validate_aead_params`, `validate_ed25519_sizes`, and checked wrappers (`hash_password_checked`, `verify_password_checked`, `aead_seal_checked`, `aead_open_checked`, `ed25519_sign_checked`, `ed25519_verify_checked`).
- **Site & installs**: Updated `MARROW_VERSION`, `README.md`, starter template pins, and synced `site/static/` to **`v0.4.1`**.

## [0.4.0] - 2026-12-31

### Added (Phase 20 — Live HTTP/1.1 Server, Outbound Client & Chunked SSE Passthrough)

- **`packages/web-kit/src/transport.blood`**: HTTP/1.1 request & response parsers, chunked transfer-encoding decoder (`decode_chunked_body`), SSE event formatters (`format_sse_event`, `format_sse_done`), and live TCP client `http1_roundtrip_tcp` on Blood `std.sys.Net` (zero `std.Unsafe`).
- **`packages/ai/src/transport.blood`**: SSE passthrough headers/chunk helpers (`build_sse_response_headers`, `format_sse_passthrough_chunk`) and live TCP `send_chat_tcp` for `llama-server` / OpenAI-compatible containers.
- **Roadmap (`v0.4.0`–`v0.4.5`)**: Added the 6-phase Production Backend & Filspresso Migration Track (Phases 20–25) to `PLAN.md` and `site/content/roadmap.md`.
- **Site & installs**: Updated `MARROW_VERSION`, `README.md`, starter template pins, and `site/static/` to **`v0.4.0`**.

## [0.3.4] - 2026-12-31

### Added (Phase 19 — LangChain-Core Orchestration & `tools/py2blood`)

- **`packages/ai/src/orchestration.blood`** (zero `std.Unsafe`): Prompt template rendering (`render_template`), token estimation & budget compaction (`compact_messages`), SQL-injection-safe `build_pgvector_query` + `format_rag_context`, structured JSON Schema `response_format` builder, and MCP tool allowlist + JSON-RPC 2.0 `tools/call` builder.
- **`tools/py2blood` (`marrow-py2blood`)**: Pure-Blood CLI scanning FastAPI `@app.*`/`@router.*` routes, Pydantic `BaseModel` classes/fields, and Python-only C/scientific sidecar hazards (`rdkit`, `py3Dmol`, `torch`, `transformers`, `pypdf`, `pypdfium2`, `langchain`, `PIL`, `numpy`, `scipy`) into Blood skeletons and Markdown reports.
- **Docs site & README**: Bumped to **`v0.3.4`** (**12 packages** in the interactive `blood pkg add` picker; updated `ai` subtitle to `llama-server SSE, RAG & MCP`).
- **Workspace & CI**: Expanded to **37 lean Blood workspace members**; wired `tools.py2blood` and `marrow-py2blood.exe` into `ci.yml`, `linux-ci.yml`, `security-audit.yml`, and `release.yml`.

## [0.3.3] - 2026-12-31

### Added (Phase 18 — `llama-server` HTTP/SSE Client & Residency)

- **`packages/ai` (`marrow.ai`, `caps: []`, zero `std.Unsafe`)**:
  - `client.blood`: OpenAI/`llama-server` `/v1/chat/completions` JSON payload builder (text + vision `image_url`), JSON string escaping, HTTP/1.1 `POST` request builder (SSE + optional Bearer auth), `parse_sse_line`, and `collect_sse_stream`.
  - `gate.blood`: Bounded concurrency `SlotGate` (`Acquired`, `DegradeSoft200`, `Reject429`) and `ModelResidency` lifecycle/idle-TTL tracker (`Unloaded`, `Loading`, `Ready`, `Busy`, `Evicting`).
- **Docs site & README install picker**: Bumped to **`v0.3.3`** with all **12 Marrow packages** (added `ai`).
- **Workspace & CI**: Expanded to **36 lean Blood workspace members**; wired `marrow.ai` into `ci.yml`, `linux-ci.yml`, `security-audit.yml`, and `release.yml`.

## [0.3.2] - 2026-12-31

### Added (Phase 17 — `llama.cpp` Part 1: Dynamic FFI & Updated Site Install Picker)

- **`sys/llama`**: Zero-SDK dynamic loader (`LoadLibraryA("llama.dll")` / `dlopen("libllama.so")`) resolving `llama_backend_init`, `llama_backend_free`, `llama_max_devices`, `llama_supports_gpu_offload`, and `llama_supports_mmap`. Fails closed with `-100` when the shared library is absent.
- **`packages/llama` (`marrow.llama`, zero `std.Unsafe`)**: Safe `LlamaConfig`, `LlamaRuntimeInfo`, `SamplingParams`, `default_config()`, `is_sampling_valid()`, `probe_runtime()`, and `preflight_gguf()` (full/partial GPU offload planner using `marrow.safetensors.GgufInfo`).
- **Docs site install picker (`tools/site/src/generator.blood`)**: Updated to `MARROW_VERSION = "v0.3.2"` with all **11 Marrow packages** (`platform`, `gfx`, `audio`, `windows`, `engine`, `ui-kit`, `interop`, `auth`, `web-kit`, `safetensors`, `llama`), accurate `--allow-ffi` flags, removed outdated GLFW/miniaudio labels, and marked `brew-lite` as `v0.3.0 implemented`.
- **Workspace & CI**: Expanded to **35 lean Blood workspace members**; wired `sys.llama` and `marrow.llama` into `ci.yml`, `linux-ci.yml`, `security-audit.yml`, and `release.yml`.

## [0.3.1] - 2026-12-31

### Added (Phase 16 — `packages/safetensors` & GGUF Model Inspector)

- **`packages/safetensors` (`marrow.safetensors`, `caps: []`, zero `std.Unsafe`)**:
  - Pure-Blood `.safetensors` parser (`safetensors.blood`): validates 8-byte LE header length (100 MiB cap), parses JSON metadata skipping `__metadata__`, verifies dtype sizes and `shape * dtype == offset_span`, supports `find_tensor`, safe `slice_tensor_bytes`, and `estimate_vram_mib`.
  - Pure-Blood GGUF v2/v3 metadata inspector (`gguf.blood`): validates `"GGUF"` magic and version, walks typed KV pairs safely, decodes standard `file_type` quantization names (`Q4_K_M`, `Q5_K_M`, `Q6_K`, `Q8_0`, `F16`, `F32`, etc.), and estimates VRAM from file size and context overhead.
- **Workspace & CI**: Expanded to **33 lean Blood workspace members**; wired `marrow.safetensors` into `ci.yml`, `linux-ci.yml`, `security-audit.yml` (zero-`std.Unsafe` check), and `release.yml`.

## [0.3.0] - 2026-12-31

### Added (Phase 15 — Full-Stack Showcase `showcase/brew-lite`)

- **`showcase/brew-lite` (`BrewLite`)**: Filspresso-lite coffee storefront built in 100% Blood + Marrow (`marrow.web_kit`, `marrow.auth`, zero `std.Unsafe`, zero Node.js): exact integer EUR + 9% VAT half-up rounding, 5-product catalog, cart, order confirmation, XSS escaping, CSRF-protected `/actions/cart-add` & `/actions/checkout`, JSON `/api/catalog` & `/health`, progressive `marrow-island.wasm` island, and PostgreSQL/SQLite DDL.
- **Container & TLS deployment**: Multi-stage non-root `Dockerfile`, TLS 1.3/HTTP/3 `Caddyfile`, and `docker-compose.yml` keeping Postgres & Redis on an `internal: true` network.
- **Benchmarks (`showcase/brew-lite/BENCHMARKS.md`)**: Built-in 2,000-request SSR + JSON micro-benchmark using `std.perf.now_ns()` comparing real binary size and latency against a typical Next.js + NestJS baseline.
- **Workspace & CI**: Expanded to **32 lean Blood workspace members**; wired `showcase.brew_lite` and `BrewLite.exe` into `ci.yml`, `linux-ci.yml`, `security-audit.yml`, and `release.yml`.

## [0.2.6] - 2026-12-31

### Added (Phase 14 — `packages/web-kit` SSR Layer & `examples/ssr-app`)

- **`packages/web-kit` (`marrow.web_kit`)**: Pure-Blood (`caps: []`, zero `std.Unsafe`, zero Node.js) SSR toolkit featuring HTML/attribute escaping, document layouts, progressive WASM islands (`render_island`), static & `:param` route matching, HTTP/1.1 response serialization, `HttpOnly`/`Secure`/`SameSite` cookie helpers, constant-time `ct_eq` CSRF verification (header or `_csrf` form field + same-origin check), CSP/security headers, and `guard_action` form-action helpers.
- **`examples/ssr-app`**: Zero-Node.js SSR demo wiring `/`, `/catalog/:slug` (XSS-escaped), `/actions/cart-add` (CSRF `403` reject / `303` redirect accept), and a progressive `marrow-island.wasm` placeholder.
- **Workspace & CI**: Expanded to **31 lean Blood workspace members**; added `marrow.web_kit` and `examples.ssr_app` to `ci.yml`, `linux-ci.yml`, `security-audit.yml` (including zero-`std.Unsafe` and E2E CSRF checks), and `release.yml`.

## [0.2.5] - 2026-12-31

### Added (Phase 13 — `tools/ts2blood`, Audited Crypto/Auth Bridge & Caddy Template)

- **`sys/argon2` & `sys/sodium`**: Zero-SDK dynamic FFI loaders (`LoadLibraryA` / `dlopen`) resolving Argon2id (`argon2id_hash_encoded`, `argon2id_verify`) and libsodium (`sodium_init`, `randombytes_buf`, `sodium_memcmp`). Fail closed with `-100` whenever the host library is unavailable — never falls back to weak hashing or ciphers.
- **`packages/auth` (`marrow.auth`)**: Safe, zero-`std.Unsafe` package exposing `Argon2Policy`, OWASP minimum policy compliance checks (`m >= 64 MiB`, `t >= 2`, `salt >= 16`), `AuthRuntimeStatus`, `probe_runtime()`, and fail-closed `is_production_ready()`.
- **`tools/ts2blood` (`marrow-ts2blood`)**: Pure-Blood CLI scanning NestJS `@Controller`, `@Get`/`@Post`/`@Put`/`@Patch`/`@Delete`, DTOs/interfaces, `class-validator` decorators, `@Injectable` services, and migration hazards (`bcrypt`/`jsonwebtoken`/`node:crypto`, `rxjs`, `Reflect.`, `: any`, `@langchain`/`openai`/`sharp`) into Blood route skeletons and Markdown reports.
- **`templates/caddy-blood`**: TLS 1.3 / HTTP/3 / mTLS strangler-pattern `Caddyfile` + `docker-compose.yml` keeping `postgres` and `redis` on an `internal: true` Docker network.
- **Workspace & CI**: Expanded to **29 lean Blood workspace members**; wired `sys.argon2`, `sys.sodium`, `marrow.auth`, and `tools.ts2blood` into `ci.yml`, `linux-ci.yml`, `security-audit.yml`, and `release.yml`.

## [0.2.4] - 2026-12-30

### Added (Phase 12 — Live Blood WebAssembly Island & Ecosystem Directory)

- **`examples/wasm-island`**: Pure-Blood (`caps: []`, zero FFI, zero `std.Unsafe`) WebAssembly module compiled to `site/static/assets/media/marrow-island.wasm` (`--target wasm32-wasip1`) exporting `marrow_beat_preset`, `marrow_beat_toggle`, `marrow_beat_clamp_bpm`, and `marrow_voxel_height`.
- **Docs site live WASM integration**: Updated the interactive **Beat** sequencer on `index.html` to load and call the real compiled Blood `marrow-island.wasm` module in the browser with a live status pill and clean JS fallback.
- **Ecosystem directory (`docs/ECOSYSTEM.md`)**: Curated Blood + Marrow ecosystem hub documenting official Blood packages, Marrow modules/tools/showcases, and `awesome-blood` submission guidelines.
- **Workspace & CI**: Expanded to **25 lean Blood workspace packages**; verified `marrow-island.wasm` in `security-audit.yml` and added `examples.wasm_island` tests across CI/release workflows.

## [0.2.3] - 2026-12-30

### Added (Phase 11 — Deep Windows 11 Layer, Marrow Files & Marrow Desk)

- **`sys/win32` & `marrow.windows`**: Added Windows DPAPI encryption/decryption roundtrip (`CryptProtectData` / `CryptUnprotectData`), native Clipboard (`CF_TEXT`), System Tray balloon notifications (`Shell_NotifyIconA`), File Open dialog probe (`comdlg32`), and Global Hotkey probe (`RegisterHotKey`), with portable `#else` stubs for Linux CI.
- **`showcase/marrow-files` (`Marrow Files`)**: Zero-`std.Unsafe` native Windows 11 Mica file manager showcase with real directory scanning, fuzzy filtering, human-readable sizes, `ftp://` & `sftp://` bookmark URL parser, and DPAPI-verified credential protection. Designed for standalone extraction into `Marrow-Files`.
- **`showcase/api-desk` (`Marrow Desk`)**: Zero-`std.Unsafe` native Windows 11 Mica HTTP/API client & latency inspector with request collections, 40-sample latency sparkline (`avg_ms` / `p95_ms`), KPI strip, and JSON preview.
- **CI, Security & Releases**: Added Linux CI (`linux-ci.yml`), zero-`std.Unsafe`/C-footprint/E2E audit (`security-audit.yml`), weekly upstream Blood canary (`nightly-canary.yml`), expanded tests, and packaged **9 Windows binaries** (`MarrowFiles.exe`, `MarrowDesk.exe`, etc.) in `.github/workflows/release.yml`.

## [0.2.2] - 2026-12-30

### Added (Phase 10 — Vulkan Foundation & Multi-GPU `marrow.gfx`)

- **`sys/vulkan`**: Zero-SDK dynamic Vulkan loader shim (`vulkan-1.dll` via `LoadLibraryA` + `vkGetInstanceProcAddr` on Windows, clean stubs on Linux/macOS CI). Supports instance lifecycle, physical GPU enumeration, API version decoding, device type inspection, and compute queue family probing.
- **`marrow.gfx` (`packages/gfx/src/vulkan.blood`)**: Safe, zero-`std.Unsafe` `VulkanInfo`, `GpuKind`, `probe_vulkan()`, `select_backend(prefer_vulkan)`, `backend_name()`, and `gpu_kind_name()`.
- **`examples/vulkan-probe`**: Safe CLI probe verifying live Vulkan hardware and backend fallback (`marrow-vk-probe.exe`, included in CI and release archives).
- **CI & Releases**: Added `sys.vulkan`, `examples.vulkan_probe`, and `marrow-vk-probe.exe` to `.github/workflows/ci.yml` and `.github/workflows/release.yml`.

## [0.2.1] - 2026-12-30

### Added (Phase 9 Core, Releases & Favicons)

- Dynamic OpenGL 3.3+ loader (`wglGetProcAddress`), GLSL shader compiler, uniforms, and VBO helpers (`packages/gfx/src/gl3.blood`).
- Greedy chunk meshing, per-vertex Ambient Occlusion, and horizontal frustum culling in `showcase/voxel-architect-lite` (`75,290 → 52,457` quads, −30.3%).
- Automated Blood-style GitHub Releases (`.github/workflows/release.yml`) attaching Windows x86_64 `.zip` + `SHA256SUMS.txt`.
- Multi-size PNG/ICO/Apple touch favicons and `WebSite` JSON-LD for Google Search.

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
