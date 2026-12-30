# `packages/windows` (`marrow.windows`)

**Status:** Phase 6 — v0.1 safe, effect-typed Windows desktop layer over `sys.win32` (zero `std.Unsafe`).

## What v0.1 provides

- `system_dpi()` and `dpi_scale_percent()`
- `detect_theme()` → `AppTheme` (`Light`, `Dark`, `HighContrast`)
- `apply_dark_titlebar(hwnd, enabled)` and `apply_backdrop(hwnd, Backdrop)` (`Auto`, `None`, `Mica`, `Acrylic`, `MicaAlt`)
- `acquire_single_instance(app_id)` / `InstanceGuard.release()`

## Planned next

- System tray icon + context menu, toast notifications, taskbar progress / jump lists
- Pair with Blood's first-party `ui.desktop` for file dialogs and credentials

See [PLAN.md §4.5](../../PLAN.md#45-windows-app-development-first-class-target).
