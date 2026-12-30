# Marrow Files — Native Windows 11 File Manager (+ FTP/SFTP)

[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)

**Status:** **v0.2.3 showcase prototype** — written **100% in Blood** on top of Marrow (**zero `std.Unsafe`** in app code). Designed to be extracted later into its own standalone repository at `C:\Users\Alexandru Gabriel\Desktop\GitHub\Marrow-Files`.

## What it does today

- Scans real local directories with directories-first sorting, fuzzy case-insensitive filtering, and human-readable file sizes.
- Parses **`ftp://`** and **`sftp://`** remote bookmarks (`user@host:port/path`, default ports `21`/`22`) and verifies credential encryption using real **Windows DPAPI** (`CryptProtectData` / `CryptUnprotectData` via `marrow.windows`).
- Crisp dark **Windows 11 Mica** dual-pane UI (`marrow.ui_kit.split_rect` + `marrow.gfx.draw_text`) with Quick Access sidebar, Remote Connections panel, active row highlight, and status footer.

## Build & run

```powershell
blood build showcase.marrow_files.main -o build/MarrowFiles.exe
.\build\MarrowFiles.exe
.\build\MarrowFiles.exe --headless
.\build\MarrowFiles.exe --capture build/shot-files.bmp
```

## Planned for standalone `Marrow-Files`

- Live SFTP/FTP transport sessions (`libssh2` / audited TLS FTPS), parallel directory indexer, instant previews, drag-and-drop, tabs, and MSIX/winget installer.
