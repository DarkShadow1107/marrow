# `packages/ui-kit` (`marrow.ui_kit`)

**Status:** Phase 5 — v0.1 data models and layout primitives (zero `std.Unsafe`).

## What v0.1 provides

- **Docking (`dock.blood`):** `SplitAxis`, `Rect`, and `split_rect` with clamped split ratios
- **Inspector (`inspector.blood`):** `PropValue`, `PropField`, and `InspectorModel`
- **Node graph (`node_graph.blood`):** `Node`, `Link`, and `NodeGraph` with validation (rejects self-loops, missing nodes, and duplicate links)
- **Themes (`theme.blood`):** `ThemeTokens.dark()` and `ThemeTokens.light()`

## Planned next

- Bind these models directly onto Blood's first-party `ui` / `ui.kit` widgets and add 3D gizmos
