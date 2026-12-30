# `templates/` — Starter Projects

**Status:** Phase 8 — `game`, `desktop-tool`, and `windows-app` ready for `v0.1.0`.

## Available templates

- [`game/`](game/README.md) — fixed-step game loop, window, OpenGL clear (`marrow.platform`, `marrow.gfx`, `marrow.engine`)
- [`desktop-tool/`](desktop-tool/README.md) — docked inspector layout + Windows theme/DPI probe (`marrow.ui_kit`, `marrow.windows`)
- [`windows-app/`](windows-app/README.md) — single-instance Windows desktop app + `marrow-pack.json` for `app.manifest`, MSIX `AppxManifest.xml`, and `winget.yaml`

## Quickstart (< 5 min)

```powershell
Copy-Item -Recurse templates/game my-game
cd my-game
blood pkg lock
blood run
```
