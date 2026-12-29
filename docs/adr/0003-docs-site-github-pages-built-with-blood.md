# ADR 0003: Docs site on GitHub Pages, built with Blood

- **Status:** Accepted
- **Date:** 2026-12-30

## Context

Marrow needs a free, crawlable documentation site for SEO/AEO without buying a custom domain. Eventually, generating the site with Blood itself dogfoods the language and provides a concrete "Built with Blood" example.

## Decision

- Host on **GitHub Pages** (`https://DarkShadow1107.github.io/marrow/`), no paid domain.
- Ship **hand-written static HTML** in `site/static/` immediately so the site works before Blood is verified.
- Build a **static site generator in Blood** (not a WASM single-page app) later to keep pages crawlable and fast, per [site/SITE-PLAN.md](../../site/SITE-PLAN.md).

## Consequences

- Zero hosting cost and clean SEO/AEO (`sitemap.xml`, `robots.txt`, `llms.txt`, JSON-LD).
- Until the Blood generator exists, `site/content/` and `site/static/` must be kept in sync manually.
