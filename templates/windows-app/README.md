# `templates/windows-app`

[![Built with Marrow](https://img.shields.io/badge/Built%20with-Marrow-e53945.svg)](https://github.com/DarkShadow1107/marrow)

Starter Windows packaging config for a lean native Blood desktop app using Marrow.

Generate `app.manifest`, `AppxManifest.xml` (MSIX), and `winget.yaml`:

```powershell
blood build tools.packager.main -o build/marrow-pack.exe
.\build\marrow-pack.exe templates/windows-app/marrow-pack.json --out build/pack-out
```
