# `tools/packager` (`marrow-pack`)

**Status:** Phase 6 — v0.1 implemented in pure Blood.

## What v0.1 provides

Reads one JSON config (`marrow-pack.json`) and generates:
- `app.manifest` — per-monitor DPI v2, `longPathAware`, Win10/11 compatibility, Common Controls v6
- `AppxManifest.xml` — MSIX desktop manifest (`runFullTrust`)
- `winget.yaml` — singleton winget manifest

*(Note: basic Windows PE `VERSIONINFO` and `.ico` embedding are already built into Blood's `package.blood` via `windows: Windows { icon, product, description, company, copyright }`.)*

## Usage

```powershell
blood build tools.packager.main -o build/marrow-pack.exe
.\build\marrow-pack.exe templates/windows-app/marrow-pack.json --out build/pack-out
```

See [PLAN.md §4.5](../../PLAN.md#45-windows-app-development-first-class-target).
