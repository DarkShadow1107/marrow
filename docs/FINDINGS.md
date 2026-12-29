# Phase 0 Findings — Verifying Blood

> **Rule:** no Marrow API is designed against an assumption still marked `unverified`. Fill every row below during Phase 0 before writing binding or package code.

## Verification matrix

| Topic | Public claim | Status | Evidence / command | Notes |
|---|---|---|---|---|
| C FFI | `extern` + `abi.C`, `@export` for Blood → C | **verified (live)** | `scratch/phase0-ffi` (`blood check`, `test`, `run`) | Declared `extern service Kernel32 { fn get_pid() -> u32 = "GetCurrentProcessId" }` with `windows: Link { libs: ["kernel32"] }`. Compiled, linked, and printed real Win32 PID (`pid=13604`). |
| FFI permissions | Raw FFI/pointers gated behind `needs { std.Unsafe }`; may be restricted to local packages, not downloaded third-party ones | **verified (live)** | `scratch/phase0-ffi` (with & without `allow_ffi: true`) | **Big win:** external FFI dep (`clib`) worked cleanly with `Dep { name: "clib", allow_ffi: true }` (check/test/run exit 0). Removing `allow_ffi: true` was cleanly refused with `service_wiring` (exit 1) and hint. `sys/*` can be real packages! |
| Packages | `package.blood`, `package.lock`, `blood pkg add` | **verified (live)** | `blood pkg lock` in `scratch/phase0-ui` | **No central registry** — packages are Git repos + tags (`github:owner/repo@v1.0.0`, `--path` for monorepo subfolders). `blood pkg lock` fetched & verified 11 dependencies (`ui`, `ui.app`, etc.) from GitHub. |
| GPU UI | Stdlib `ui` (desktop) and `ui.web` (WASM) | **verified (live, headless)** | `scratch/phase0-ui` (`blood check`, `blood test`) | `ui` pulled 13 `c_sources` and 20 `libs`; `ui.Window.headless(.Dark)` passed `blood test` on Windows in 23s. Also has `ui.desktop` (`Host`, `CredentialHost`), `ui.kit` (159 items), `ui.web` (48 items). Interactive window visual test still TODO. |
| Windows support | Unknown | **verified (live)** | `blood build`, `phase0-ffi`, `phase0-ui` | `blood 0.0.26` prebuilt `windows-x86_64.zip` auto-detected VS 2022 Community Clang (`VC\Tools\Llvm\x64\bin\clang.exe`). Native `blood build hello.main -o hello.exe` produced a **109,568-byte** standalone exe and ran cleanly. Win32 `kernel32` linking and `ui`'s 13 C sources + 20 libs both worked. Caveat: `blood toolchain install`/`default` don't work on Windows yet. Built-in PE `VERSIONINFO` + `.ico` embedding (`windows: Windows { ... }`). |
| Concurrency | Structured concurrency (parallel / race / timeouts, scoped tasks) | verified (docs) | `blood guide concurrency` | `scope`, `scope(max_concurrency = N)`, `fork`, `all`, `race`, `race_ok`, `with_timeout`, `CancelToken`, `par_map`, `par_map_dynamic`, `par_for_chunks_mut`, `Atomic<T>`, `Mutex<T>`, `Shared<T>`, `Channel<T>`. Deterministic VM mode via `blood test --engine vm`. |
| Stability | Pre-alpha; breaking changes between minor versions | verified | GitHub releases API | Rapid release cadence: `v0.0.22` (2026-12-24) through `v0.0.26` (2026-12-28) — daily releases with `UPGRADE.md` and `api-diff.txt` in each release. Pin `toolchain: "0.0.26"` carefully. |
| Filesystem / string APIs | Needed for the Blood static site generator (`site/SITE-PLAN.md`) | verified (docs) | `blood guide std`, `blood guide packages` | `std.sys.Fs` (`read_text`, `read`, `write`, `list`, `exists`, `make_dir_all`), `std.path`, `std.text`, `std.bytes.Bytes`, `std.json` all exist. **Bonus:** Blood ships `md` (Markdown & GFM to HTML, 57 items) and `html` (198 items) — pure Blood, no `md4c` needed! |
| WASM output on GitHub Pages | Usable `ui.web` / WASM output hosted statically | **verified (live)** | `blood build hello.main --target wasm32-wasip1 -o hello.wasm` | VS 2022's bundled Clang lacked the `wasm32` backend. Installed `LLVM.LLVM` 23.1.7 via `winget`, set User env vars `BLOOD_CC=C:\Program Files\LLVM\bin\clang.exe` and `BLOOD_WASM_LD=C:\Program Files\LLVM\bin\wasm-ld.exe`. Built `hello.wasm` (**3,092 bytes**, exit 0). |

## Install log (Windows)

- **Date:** 2026-12-30
- **OS:** Windows 11 (`Microsoft Windows NT 10.0.26300.0`, x86_64)
- **Existing tools before install:** `git` (`C:\Program Files\Git\cmd\git.exe`), `cmake` (`C:\Program Files\CMake\bin\cmake.exe`), `wsl`, `curl`, `winget`. Missing: `clang`, `llvm-config`, `rustc`, `cargo`, `zig`, `ninja`, `gh`.
- **Blood release:** `v0.0.26` (published `2026-12-28T19:13:20Z`), asset `blood-0.0.26-windows-x86_64.zip` (127,526,587 bytes).
- **SHA256 verified:** `99ce754484151e748bb0a02d67c5e2889c25ba56f1b1a805a28bc4d96d3f3cbb` (exact match to `SHA256SUMS.txt`).
- **Install path:** `C:\Users\Alexandru Gabriel\AppData\Local\blood\toolchain\bin\blood.exe` (also contains `bdev.exe` and `share\blood\{guide,migrations,skill,std-store}`).
- **PATH:** added `C:\Users\Alexandru Gabriel\AppData\Local\blood\toolchain\bin` to User `PATH`.
- **Version check:** `blood 0.0.26 (#2be6ca2d, store vintage #33f2e756)`.
- **Hello-world smoke test (`blood new hello` → `blood test` → `blood run`):**
  - `blood new hello`: succeeded.
  - `blood test`: `ok listed=0 picked=1 executed=1 passed=1 failed=0 skipped=0 refused=0` (exit 0).
  - `blood run`: printed `hello from hello` (exit 0) — worked with no external Clang/MSVC installed.
- **Note:** `blood guide packages` states `blood build app.main -o ./demo` requires Clang 16+ (not yet tested here).

## Overlap with Blood first-party packages

Audited against `share/blood/skill/pkg.sig` (19,817 lines) in `blood 0.0.26`.

| Blood package | Public API (from `pkg.sig`) | Overlap with Marrow | Recommendation |
|---|---|---|---|
| `math` (544 items) | `Vec2/3/4`, `DVec2/3/4`, `Mat3/4`, `DMat3/4`, `Quat`, `DQuat`, `Transform`, `Aabb`, `Ray`, `ClosestPoints` | Directly overlaps `packages/math` | **Use Blood's `math`** — drop duplicate `packages/math` or re-export thin helpers only if missing |
| `noise` (51 items) | `Noise`, `worley2/3/4`, `fractal2/3/4` (`Value`, `Perlin`, `Simplex`; `Fbm`, `Turbulence`, `Ridged`), `warp2/3/4` | Overlaps porting FastNoiseLite in Voxel-Sim / showcase | **Use Blood's `noise`** for new apps; keep FastNoiseLite port only for exact C++ seed-parity golden test |
| `image` (410 items) | `decode`, `decode_into`, `decode_jpeg_into`, `png_encode`, `bmp_encode`, C ABI (`image.abi`, `image.cabi`) | Overlaps `sys/stb` for image loading | **Use Blood's `image`** first; keep `sys/stb` optional/lower priority |
| `md` (57) + `html` (198) | Markdown/GFM spans, tables, task lists, inlines; HTML attrs/escaping/builders | Replaces `md4c` in `site/SITE-PLAN.md` | **Use Blood's `md` + `html`** for `tools/site` (pure Blood, zero C dep!) |
| `watch` (115 items) | Directory tree watcher (`open`, `attach`, `poll_once`, `cabi`) | Overlaps hot-reload file watching in `packages/engine` | **Use Blood's `watch`** |
| `audio` (800 items) | Synthesis, scores, `Buffer`, `WavClip`, dB/frame math (plus `audio.sfx`) | Partial overlap with `packages/audio` | **Build on top / pair with `sys/miniaudio`** — check whether `audio` does live 3D playback on Windows |
| `gpu` (216) + `shader` (167) | GPU host building blocks (`CacheKey`, `LruIndex`, `Fence`), WGSL CPU shader runner | Partial overlap with `packages/gfx` | **Keep Marrow's `packages/gfx` (OpenGL + Vulkan)** for real engine rendering; interoperate with `gpu.Fence` / `ui.Window.begin_gpu` |
| `ui.desktop` (93) | `Host` (dialogs, links), `CredentialHost` (Windows dialogs + links only) | Partial overlap with `packages/windows` | **Build on top of `ui.desktop`**; Marrow's `packages/windows` still adds Mica/Acrylic, dark title bar, tray, toasts, taskbar progress, COM helpers, MSIX/winget |
| `ui.kit` (159) | Accordion, avatar, switch, segments, field, rolling number | Partial overlap with `packages/ui-kit` | **Build on top of `ui.kit`** — focus Marrow's `ui-kit` on editor/tool widgets (docking, inspector, node graph, 3D gizmo) |
| `ui.web` (48) | Browser/WASM surface ABI v2 | Matches web demo target | **Use Blood's `ui.web`** for WASM showcase islands |
| `abi` (25) | `@derive(abi.C)` / `Metal` / `Wgsl` / `Hlsl` / `Swift` header emission | Complementary to `tools/bindgen` & `tools/cpp2blood` | **Reuse `abi` inside `cpp2blood`** for emitting C ABI shim headers (it goes Blood→C; `bindgen` goes C→Blood) |

**What Marrow uniquely adds (zero overlap):**
- `tools/bindgen` (C headers / `gl.xml` / `vk.xml` / `win32metadata` → Blood)
- `tools/cpp2blood` (C++ `compile_commands.json` → Blood skeleton + shim + report)
- `sys/glfw`, `sys/sdl3`, `sys/opengl`, `sys/vulkan`, `sys/miniaudio`, `sys/cimgui`, `sys/win32`
- `packages/gfx` (OpenGL + Vulkan backends), `packages/imgui` (migration bridge), `packages/interop`, `packages/engine` (ECS, fixed-step loop, scenes), `packages/ui-kit` (docking, node editor, gizmo, inspector)
- `packages/windows` (Mica, dark title bar, tray, toasts, jump lists, single-instance, COM) + `tools/packager` (MSIX, MSI, winget, signing)
- `showcase/voxel-architect-lite`

## Go / No-go

- **Decision:** **GO!** Phase 0 validates Marrow's core architecture on Windows:
  - `blood 0.0.26` installs cleanly on Windows 11 and auto-uses VS 2022 Community Clang.
  - Native `blood build` produces a 109 KB standalone `.exe`.
  - External FFI packages work via `Dep { allow_ffi: true }` (and fail closed without it).
  - Real Win32 (`kernel32`) FFI calls and `ui`'s 13 C sources + 20 libs compile, link, and pass `blood test` on Windows.
- **Follow-ups / adjustments to discuss for `PLAN.md`:**
  1. Reuse Blood's first-party `math`, `image`, `noise`, `watch`, `md`/`html`, `ui.desktop`, `ui.kit`, `ui.web`, and `abi` instead of duplicating them.
  2. Install full LLVM (`winget install LLVM.LLVM`) to enable `wasm32` builds on Windows.
  3. Update `tools/packager` scope: basic PE `VERSIONINFO` + `.ico` embedding is already built into `package.blood`, so `marrow-pack` focuses on manifest, MSIX, MSI, winget, and code signing.
