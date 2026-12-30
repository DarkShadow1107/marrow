# Marrow Desk — Native Windows 11 HTTP/API Client

[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)

**Status:** **v0.2.3 showcase prototype** — lean native Windows 11 HTTP/API client & latency inspector written **100% in Blood** on top of Marrow (**zero `std.Unsafe`** in app code).

## What it does

- Starter request collection (`GET /marrow/`, `GET /sitemap.xml`, `POST /api/orders`, `DEL /cache/purge`).
- 40-sample latency ring buffer (`LatencyHistory`) with live `avg_ms()` and `p95_ms()` calculations.
- Crisp dark **Windows 11 Mica** split-pane UI (`marrow.ui_kit.split_rect` + `marrow.gfx.draw_text`) with method badges, KPI strip, live latency sparkline, and formatted JSON preview.

## Build & run

```powershell
blood build showcase.api_desk.main -o build/MarrowDesk.exe
.\build\MarrowDesk.exe
.\build\MarrowDesk.exe --headless
.\build\MarrowDesk.exe --capture build/shot-desk.bmp
```
