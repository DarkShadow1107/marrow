# `packages/windows`

**Status:** Planned — Phase 6

## Purpose

Safe, effect-typed Windows desktop application layer over `sys/win32` (generated from Microsoft `win32metadata`).

## Planned contents

- Native Win32 window and message loop, per-monitor DPI v2, system theme and High Contrast detection
- Dark title bar, Mica/Acrylic backdrops (DWM), custom title bar hit-testing
- System tray icon and menus, toast notifications, taskbar progress / jump lists
- Common file dialogs (`IFileDialog`), clipboard, drag & drop
- Known Folders / AppData paths, scoped registry access, single-instance and file-association activation
- Minimal COM helpers (ref-counted handles, `HRESULT` mapped to typed failure effects)

See [PLAN.md §4.5](../../PLAN.md#45-windows-app-development-first-class-target).
