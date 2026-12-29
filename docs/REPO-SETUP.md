# GitHub Repository Setup Checklist

One-time steps to publish this repository on GitHub and enable discoverability + GitHub Pages.

## 1. Create the repository

- Name: `marrow` (public)
- Description (exact):
  > Marrow — toolkit for games, GUI and Windows apps in the Blood programming language (bindgen, C++ porting, ui-kit). Community project.
- Website: `https://DarkShadow1107.github.io/marrow/`

## 2. Topics

Add these GitHub topics:

`blood-lang`, `blood-language`, `blood`, `gamedev`, `game-engine`, `gui`, `windows`, `win32`, `bindgen`, `ffi`, `cpp-to-blood`, `wasm`, `opengl`, `vulkan`

## 3. Repository settings

- **Pages:** Settings → Pages → Source: **GitHub Actions** (deploys via `.github/workflows/pages.yml`).
- **Discussions:** enable for questions and design threads.
- **Security:** enable **Private vulnerability reporting**.
- **Social preview:** upload a 1280×640 image (logo + "Marrow — for the Blood language").
- **Pin** the repository on your GitHub profile once pushed.

## 4. GitHub username (done)

Replaced placeholder with `DarkShadow1107` across the repository (`https://github.com/DarkShadow1107/marrow` and `https://DarkShadow1107.github.io/marrow/`).

## 5. Verify after first push

- `ci.yml` passes on `main`.
- `pages.yml` deploys `site/static/` and `https://DarkShadow1107.github.io/marrow/` loads with working navigation, `robots.txt`, `sitemap.xml` and `llms.txt`.
