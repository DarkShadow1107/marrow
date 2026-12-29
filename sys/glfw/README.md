# `sys/glfw`

**Status:** Phase 1 — hand-written C shim over vendored GLFW 3.3.8 sources (will be replaced/regenerated with `marrow-bindgen` in Phase 2).

## Upstream library

- **Library:** [GLFW](https://www.glfw.org/)
- **Version:** `3.3.8` (vendored under `csrc/glfw/`)
- **License:** zlib/libpng (`csrc/glfw/LICENSE.md`)

## What it provides

- Window/context constants (`GLFW_FALSE`, `GLFW_TRUE`, `GLFW_RESIZABLE`, `GLFW_VISIBLE`, `GLFW_CONTEXT_VERSION_MAJOR`, `GLFW_CONTEXT_VERSION_MINOR`)
- `extern service Glfw`: init/terminate, window hints, create/destroy window, should-close, context current, swap buffers/interval, poll events, framebuffer size, time
- Safe helpers: `version_string()`, `init()`, `create_window(w, h, title)`, `window_should_close(win)`

Consumers must opt in with `Dep { name: "sys.glfw", allow_ffi: true }`.
