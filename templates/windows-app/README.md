# `templates/windows-app`

Starter Windows packaging config for a lean native Blood desktop app using Marrow.

Generate `app.manifest`, `AppxManifest.xml` (MSIX), and `winget.yaml`:

```powershell
blood build tools.packager.main -o build/marrow-pack.exe
.\build\marrow-pack.exe templates/windows-app/marrow-pack.json --out build/pack-out
```
