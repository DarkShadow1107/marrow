# `site/` — GitHub Pages Docs Site

## How it works now (S0)

- `.github/workflows/pages.yml` deploys `site/static/` directly to GitHub Pages (`https://DarkShadow1107.github.io/marrow/`).
- The HTML pages in `site/static/` are hand-written semantic HTML5 with zero JavaScript, structured data (JSON-LD), `sitemap.xml`, `robots.txt` and `llms.txt`.
- `site/content/` holds the matching markdown source of truth. Keep `site/content/` and `site/static/` in sync when editing copy.

## How it will work later (S1–S5)

A static site generator written in **Blood** (`tools/site` / `marrow-site`) will read `site/content/*.md`, apply templates, and emit `site/dist/` with identical URLs, metadata, JSON-LD, `sitemap.xml`, `robots.txt`, `llms.txt`, `llms-full.txt` and an Atom feed.

See [SITE-PLAN.md](SITE-PLAN.md) for the full plan.
