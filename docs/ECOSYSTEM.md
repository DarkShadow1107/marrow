# Blood & Marrow Ecosystem Directory

A curated starting point for developers exploring the **Blood programming language** ecosystem alongside **Marrow** (community project, not affiliated with `anomalyco/blood`).

## Official Blood Language

- **[anomalyco/blood](https://github.com/anomalyco/blood)** — Self-hosting compiler, standard library, CLI (`blood`), language server, and first-party packages (`ui`, `http`, `sql`, `math`, `noise`, `audio`, `image`, `md`, `html`).
- **[blood-lang.org](https://blood-lang.org)** — Official website, guides, and installation instructions.
- **[Releases](https://github.com/anomalyco/blood/releases)** — Prebuilt binaries for macOS, Linux, and Windows (`v0.0.28`).

## Marrow Community Toolkit (`v0.2.4`)

- **Repository:** [github.com/DarkShadow1107/marrow](https://github.com/DarkShadow1107/marrow)
- **Docs & Live Showcases:** [DarkShadow1107.github.io/marrow](https://DarkShadow1107.github.io/marrow/)
- **Thin OS FFI Layer (`sys/`):** `sys/win32` (Win32+WGL+WinMM+DPAPI+Tray+Clipboard), `sys/opengl` (GL 3.3+ loader + bitmap font), `sys/vulkan` (zero-SDK dynamic `vulkan-1.dll`).
- **Safe Blood Packages (`packages/`):** `marrow.platform`, `marrow.gfx`, `marrow.audio`, `marrow.windows`, `marrow.engine`, `marrow.ui_kit`, `marrow.interop`.
- **Pure-Blood CLI Tools (`tools/`):** `marrow-bindgen`, `marrow-cpp2blood`, `marrow-pack` (MSIX/winget), `marrow-site` (GitHub Pages generator).
- **Showcases (`showcase/`):**
  - [`voxel-architect-lite`](../showcase/voxel-architect-lite/README.md) — Infinite-streaming 3D Minecraft-style world (greedy meshing + AO + frustum culling).
  - [`pulse-monitor`](../showcase/pulse-monitor/README.md) — **Marrow Pulse** native Windows 11 CPU/RAM/RSS monitor.
  - [`marrow-files`](../showcase/marrow-files/README.md) — **Marrow Files** native Windows 11 file manager with FTP/SFTP bookmarks & DPAPI.
  - [`api-desk`](../showcase/api-desk/README.md) — **Marrow Desk** native Windows 11 HTTP/API & latency sparkline workbench.
- **WebAssembly:** [`examples/wasm-island`](../examples/wasm-island/README.md) — `marrow-island.wasm` running live inside the docs site.

## Submit a Project

Want your Blood library, tool, or app listed here (or in a future `awesome-blood` repository)? Open an issue on [github.com/DarkShadow1107/marrow/issues](https://github.com/DarkShadow1107/marrow/issues) with the repo link, a one-line description, and the Blood version it targets.

Add the badge to your project README:

```markdown
[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)
```
