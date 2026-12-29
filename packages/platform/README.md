# `packages/platform` (`marrow.platform`)

**Status:** Phase 3 — v0.1 safe, effect-typed wrapper over `sys.glfw` (zero `std.Unsafe`).

## What v0.1 provides

- `Size`, `WindowConfig`, opaque `WindowHandle` (with `is_valid`), and `PlatformError`
- `version()`, `init()`, `shutdown()`, `open_window(cfg)`, `close_window(w)`
- `should_close(w)`, `request_close(w)`, `swap_buffers(w)`, `poll_events()`, `framebuffer_size(w)`, `time_sec()`

## Planned next

- Keyboard, mouse and gamepad input events
- Clipboard and native file dialog integration (pairing with Blood's `ui.desktop`)
