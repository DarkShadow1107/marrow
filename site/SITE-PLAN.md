# Site Plan — Building Marrow's GitHub Pages Site with Blood

> Goal: host Marrow's documentation site on **GitHub Pages** (`https://DarkShadow1107.github.io/marrow/`, no paid domain) and generate it with a **Blood program** — dogfooding the language while keeping SEO and AEO strong.

Status: **S1–S3 implemented (`tools/site` builds `site/dist/` in CI with Blood `v0.0.26`)** · Updated: 2026-12-30

---

## 1. Feasibility verdict

**Yes, as a static site generator written in Blood** — conditional on Phase 0 confirming Blood's filesystem/string APIs and a working build on Windows/Linux (tracked in [docs/FINDINGS.md](../docs/FINDINGS.md)).

**Not as a WebAssembly single-page app (SPA):** search engines and AI answer engines index static HTML reliably. Rendering documentation text inside a WASM canvas or SPA hurts SEO/AEO, accessibility and first paint. Instead, generate plain static HTML from Blood at build time and embed WASM only as optional interactive demo "islands".

## 2. Architecture (`tools/site` / `marrow-site`)

```text
site/content/*.md (front matter + markdown)
        │
        ▼
  marrow-site (Blood)
        │
        ▼
site/dist/
  ├── index.html, faq.html, roadmap.html, showcase.html, 404.html
  ├── assets/style.css
  ├── sitemap.xml
  ├── robots.txt
  ├── llms.txt & llms-full.txt   (concatenated plain-text docs for AI agents)
  ├── feed.xml                   (Atom feed generated from CHANGELOG.md)
  └── demos/                     (optional WASM islands, lazy-loaded)
```

- **Markdown parsing (two options, choose after Phase 0):**
  - **Option A:** bind **`md4c`** (tiny C library, MIT license) using `marrow-bindgen` — dogfoods Marrow's own bindgen.
  - **Option B:** write a small pure-Blood CommonMark subset parser (headings, paragraphs, lists, code fences, links, tables) — zero C dependency and a clean portfolio piece.
- **Structured data:** emit `SoftwareSourceCode` JSON-LD on `index.html` and generate `FAQPage` JSON-LD directly from `faq.md` question headings so visible text and structured data never drift apart.

## 3. WASM "islands"

Interactive demos (such as the `voxel-architect-lite` terrain viewer built with `ui.web` / WASM) are embedded **only** on `showcase.html`:

- Lazy-loaded after user click (no impact on initial page load).
- Static screenshot and description fallback for browsers/crawlers without WASM.

## 4. Phases

| Phase | Goal | Deliverable |
|---|---|---|
| **S0. Static baseline** (done) | Shippable site now | Hand-written HTML in `site/static/`, matching `site/content/*.md`, `sitemap.xml`, `robots.txt`, `llms.txt`, `pages.yml` |
| **S1. Generator MVP** (after Phase 0) | Prove Blood can build it | `tools/site` reads `site/content/*.md` and emits `site/dist/` HTML |
| **S2. SEO parity** | Zero regressions | Exact same URLs as S0; matching meta tags, Open Graph, canonical links, JSON-LD, `sitemap.xml`, `robots.txt`, `llms.txt`, `llms-full.txt`, Atom feed |
| **S3. CI deploy** | Automated builds | `pages.yml` installs a pinned Blood version on `ubuntu-latest`, runs `marrow-site`, uploads `site/dist/` (fallback: build locally and commit `site/dist/` if Blood cannot yet install on Actions) |
| **S4. WASM islands** | Interactive proof | Terrain viewer island embedded on `showcase.html` with screenshot fallback |
| **S5. Client-side search** | Better DX | Generated JSON search index + small Blood/WASM (or minimal JS) search |

## 5. Acceptance criteria

- Every URL from S0 remains unchanged.
- Lighthouse **SEO ≥ 95** and **Accessibility ≥ 95**.
- HTML page weight **< 50 KB** per page (excluding optional WASM demos).
- JSON-LD validates cleanly in Google's Rich Results test.
- Footer reads: *"Built with Blood + Marrow"*.

## 6. Risks & mitigations

| Risk | Mitigation |
|---|---|
| Blood cannot be installed cleanly on GitHub Actions yet | Fallback: run `marrow-site` locally and deploy committed `site/dist/` |
| Blood pre-alpha breaking changes break the generator | Pin the Blood version in CI; keep `site/content/*.md` tool-agnostic |
| Missing filesystem/string APIs in Blood stdlib | Stay on S0 hand-written HTML until stdlib supports them |

## 7. Repository URLs

- Repo: `https://github.com/DarkShadow1107/marrow`
- GitHub Pages: `https://DarkShadow1107.github.io/marrow/`
