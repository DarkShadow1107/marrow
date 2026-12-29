# ADR 0001: Monorepo layout

- **Status:** Accepted
- **Date:** 2026-12-30

## Context

Marrow contains tools (`bindgen`, `cpp2blood`, `packager`), raw bindings (`sys/*`), safe libraries (`packages/*`), templates, examples, a docs site and the flagship showcase app (`voxel-architect-lite`). Splitting these into separate repositories early would create coordination overhead while Blood is pre-alpha and APIs are unsettled.

## Decision

Keep the entire toolkit and its showcase test app in a single **monorepo** until at least v0.1.0.

## Consequences

- Easier end-to-end changes across bindings, safe layers, tools and the showcase.
- One CI pipeline and one issue tracker.
- Individual packages can still be split into separate repos later if Blood's package ecosystem requires it.
