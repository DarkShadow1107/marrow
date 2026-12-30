# `site/` — GitHub Pages Docs Site

## How it works now (S1–S3 implemented)

- `tools/site` (`marrow-site`, written in pure Blood) reads `site/content/*.md` and `site/static/assets/style.css` and generates `site/dist/` (`index.html`, `faq.html` with auto-generated `FAQPage` JSON-LD, `roadmap.html`, `showcase.html`, `404.html`, `assets/style.css`, `.nojekyll`, `robots.txt`, `sitemap.xml`, `llms.txt`, and `llms-full.txt`).
- `.github/workflows/pages.yml` installs pinned Blood `v0.0.26` on `ubuntu-latest`, runs `marrow-site`, and deploys `site/dist/` to GitHub Pages (`https://DarkShadow1107.github.io/marrow/`).
- `site/static/` remains as the baseline stylesheet source (`assets/style.css`) and fallback reference.

See [SITE-PLAN.md](SITE-PLAN.md) for details.
