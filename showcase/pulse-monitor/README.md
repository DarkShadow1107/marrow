# Marrow Pulse — Native Windows 11 Resource Monitor

[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)

**Status:** **v0.1 implemented** — ultra-lean native Windows 11 resource monitor written **100 % in Blood** on top of Marrow (zero `std.Unsafe` in app code).

## What it does

- Samples **real Windows telemetry** via `marrow.windows.sample_metrics()` (`GlobalMemoryStatusEx`, `GetSystemTimes`, `GetTickCount64`, `K32GetProcessMemoryInfo`, `GetSystemInfo`).
- Displays a dark **Windows 11 Mica** dashboard with:
  - 3 KPI metric cards (CPU %, RAM %, Marrow Pulse's own working-set RSS MB).
  - Dual 60-sample live sparkline bar charts (CPU in crimson `#ff4d5a`, RAM in emerald `#3ddc84`) with subtle horizontal gridlines and peak markers.
- Uses **a fraction of the RAM** of Electron system monitors (no Chromium, no Node.js, no garbage collector).
- Supports `--headless` (prints live telemetry + verifies GL) and `--capture <bmp_path>` for automated screenshots.

## Build & run

```powershell
blood build showcase.pulse_monitor.main -o build/MarrowPulse.exe
.\build\MarrowPulse.exe
.\build\MarrowPulse.exe --headless
.\build\MarrowPulse.exe --capture build/shot-pulse.bmp
```

## Package Windows manifests

```powershell
.\build\marrow-pack.exe showcase/pulse-monitor/marrow-pack.json --out build/pulse-pack
```
