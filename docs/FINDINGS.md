# Phase 0 Findings — Verifying Blood

> **Rule:** no Marrow API is designed against an assumption still marked `unverified`. Fill every row below during Phase 0 before writing binding or package code.

## Verification matrix

| Topic | Public claim | Status | Evidence / command | Notes |
|---|---|---|---|---|
| C FFI | `extern` + `abi.C`, `@export` for Blood → C | unverified | `blood guide ffi` | — |
| FFI permissions | Raw FFI/pointers gated behind `needs { std.Unsafe }`; may be restricted to local packages, not downloaded third-party ones | unverified | `blood guide ffi`, stdlib source, ask maintainers | **Critical:** decides whether `sys/*` are published packages or vendored/generated locally |
| Packages | `package.blood`, `package.lock`, `blood pkg add` | unverified | `blood guide` | — |
| GPU UI | Stdlib `ui` (desktop) and `ui.web` (WASM) | unverified | `blood guide ui` | Check Windows backend and custom render-pass access |
| Windows support | Unknown | unverified | Install + build hello-world and a `ui` window on Windows | Check MSVC vs. MinGW/Clang requirements |
| Concurrency | Structured concurrency (parallel / race / timeouts, scoped tasks) | unverified | `blood guide std` | Check overhead for chunk meshing jobs |
| Stability | Pre-alpha; breaking changes between minor versions | unverified | Release notes / changelog | Record pinned version |
| Filesystem / string APIs | Needed for the Blood static site generator (`site/SITE-PLAN.md`) | unverified | `blood guide std` | Check read/write dir, path join, UTF-8 string manipulation |
| WASM output on GitHub Pages | Usable `ui.web` / WASM output hosted statically | unverified | Build a minimal WASM demo and load in browser | Needed for `site/SITE-PLAN.md` islands and showcase web demo |

## Install log (Windows)

- **TODO:** record OS version, Blood commit/version, install steps, required external tools (Clang/LLVM/SDK), and every error encountered.

## Go / No-go

- **Decision:** TODO (after completing the table above)
- **Redesign notes:** TODO
