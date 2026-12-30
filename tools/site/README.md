# `tools/site` (`marrow-site`)

**Status:** Phase 8 — implemented in pure Blood (`site/SITE-PLAN.md` S1–S3).

## What it does

Reads `site/content/*.md` and `site/static/assets/style.css` and emits a complete static GitHub Pages site into `site/dist/`:
- `index.html` (with `SoftwareSourceCode` JSON-LD)
- `faq.html` (with `FAQPage` JSON-LD generated straight from `faq.md`)
- `roadmap.html`, `showcase.html`, `404.html`
- `assets/style.css`, `.nojekyll`, `robots.txt`, `sitemap.xml`, `llms.txt`, `llms-full.txt`

## Usage

```powershell
blood build tools.site.main -o build/marrow-site.exe
.\build\marrow-site.exe
```

Deployed automatically by `.github/workflows/pages.yml` on `ubuntu-latest`.
