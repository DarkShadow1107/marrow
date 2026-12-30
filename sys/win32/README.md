# `sys/win32`

**Status:** Phase 6 — v0.1 minimal C shim (links `user32`, `dwmapi`, `advapi32`, `kernel32` on Windows; clean stubs on non-Windows).

## What v0.1 provides

- System DPI query (`GetDpiForSystem`)
- Dark mode detection (`AppsUseLightTheme` registry value)
- High Contrast detection (`SPI_GETHIGHCONTRAST`)
- DWM dark title bar (`DWMWA_USE_IMMERSIVE_DARK_MODE`) & backdrop (`DWMWA_SYSTEMBACKDROP_TYPE`: Auto/None/Mica/Acrylic/MicaAlt)
- Named single-instance mutex (`CreateMutexA` under `Local\`)

Consumers must opt in with `Dep { name: "sys.win32", allow_ffi: true }`.
