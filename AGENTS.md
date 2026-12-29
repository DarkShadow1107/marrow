# AGENTS.md — Contributor Guide for AI Coding Agents

This file guides AI coding agents working inside the **Marrow** repository.

## Project state

Marrow is a **community** open-source toolkit for games, GUI apps and Windows desktop apps in the Blood programming language. It is currently **pre-alpha / planning**: there is no Blood code in this repo yet, and Blood is not yet installed/verified here.

## Read first

1. [PLAN.md](PLAN.md) — architecture, phases, decisions and open questions.
2. [docs/FINDINGS.md](docs/FINDINGS.md) — verified facts vs. unverified assumptions about Blood.
3. [site/SITE-PLAN.md](site/SITE-PLAN.md) — plan for generating the GitHub Pages site with Blood.

## Rules

- **Never invent Blood syntax or APIs.** Before writing Blood code or docs examples, verify against the actual toolchain (`blood guide`, `blood guide ffi`, `blood guide ui`, `blood guide std`) and record what you confirmed in `docs/FINDINGS.md`.
- **Keep unsafe/FFI code isolated.** Raw FFI belongs only in `sys/` and `packages/interop/`. App-facing APIs in `packages/` should not require unsafe access.
- **Keep `site/content/` and `site/static/` in sync** whenever editing documentation pages that appear on GitHub Pages.
- **Make small, focused changes.** Do not alter unrelated files or silently flip planned features to "implemented".
- **Use honest status labels.** Every package not yet built is described as planned with its phase from `PLAN.md`.
- **Repository URLs.** Use `https://github.com/DarkShadow1107/marrow` and `https://DarkShadow1107.github.io/marrow/`.
