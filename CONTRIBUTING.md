# Contributing to Marrow

> **Status:** pre-alpha / planning. No Blood code exists in this repository yet.

Thank you for your interest in contributing to Marrow!

## Before you start

1. Read [PLAN.md](PLAN.md) to understand the roadmap, phase exit criteria and scope.
2. Read [docs/FINDINGS.md](docs/FINDINGS.md) to see what has actually been verified about Blood versus what is still unverified.
3. Open an issue before starting large changes so we can avoid duplicate work.

## Repository layout (monorepo)

Marrow keeps tools, bindings, safe packages, templates, examples, docs and the showcase app together in one monorepo:

- `sys/` — raw, generated, unsafe bindings
- `packages/` — safe, effect-typed libraries
- `tools/` — `bindgen`, `cpp2blood`, `packager`
- `showcase/` — `voxel-architect-lite` flagship demo
- `examples/` and `templates/` — small examples and starters
- `site/` — GitHub Pages docs site (`site/content/` and `site/static/`)
- `docs/` — findings, porting guide, setup checklist, ADRs

## Rules

- **Confine unsafe/FFI code** to `sys/` and `packages/interop/`. App-facing APIs in `packages/` should stay safe and effect-typed once implemented.
- **No unverified Blood syntax in docs.** Do not write Blood code examples or invent Blood APIs until they are verified against the installed Blood compiler and recorded in `docs/FINDINGS.md`.
- **Keep `site/content/` and `site/static/` in sync.** Until the Blood site generator exists (see [site/SITE-PLAN.md](site/SITE-PLAN.md)), updates to docs/FAQ pages should match in both places.
- **Tests.** Once code exists, every package must include tests before a change is merged.

## Bugs in Blood itself

Marrow is a community toolkit, not the Blood compiler. If you find a bug in the Blood language, compiler or standard library, report it upstream at [anomalyco/blood](https://github.com/anomalyco/blood).

Memory-safety or security vulnerabilities in Blood should be reported privately via their GitHub Security Advisories, not as public issues.
