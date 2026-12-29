---
title: FAQ — Marrow
description: Frequently asked questions about Marrow, the community toolkit for games, GUI apps and Windows apps in the Blood programming language.
slug: faq
---

# Frequently Asked Questions

### What is Marrow?

Marrow is an open-source toolkit for building games, GUI apps and Windows desktop apps in the Blood programming language. It is planned as a monorepo containing a C bindings generator, a C++ porting assistant, safe runtime/UI packages, Windows packaging tools and a flagship showcase app.

### Is Marrow part of Blood or official?

No. Marrow is an independent community project licensed under MIT, not part of the Blood language or endorsed by the Blood team (`anomalyco/blood`). Think of it like React for JavaScript: a library/framework layer built on top of the language.

### What is Blood?

Blood is a systems programming language by `anomalyco` targeting native binaries and WebAssembly, with memory safety without a garbage collector and typed side effects. See `https://github.com/anomalyco/blood` for the official repository and current status.

### How do I call a C library from Blood?

Blood supports C FFI, though details are still pre-alpha and will be verified in Phase 0 (`docs/FINDINGS.md`). Marrow's `tools/bindgen` (planned, Phase 2) will generate raw bindings and safe effect-typed wrappers for C libraries so you do not have to hand-write them.

### How do I port a C++ engine to Blood?

Marrow's planned path (Phase 4) is incremental migration using the "strangler" pattern: `tools/cpp2blood` emits Blood skeletons, a C ABI shim and a report of constructs needing manual work so you can move one module at a time while keeping the engine building.

### Can I build Windows apps with Blood?

That is a primary goal of Marrow. `packages/windows` and `tools/packager` (planned, Phase 6) aim to cover native Win32 windows, per-monitor DPI v2, dark mode/Mica, system tray icons, toast notifications, file dialogs and packaging.

### Which GPU APIs does Marrow target?

OpenGL and Vulkan. OpenGL comes first (to match the porting target and initial showcase), with Vulkan planned as the second backend.

### How do I package a Blood app as MSIX?

`tools/packager` (`marrow-pack`, planned Phase 6) is designed to generate an app manifest, resources, an MSIX package, an optional MSI installer template and a winget manifest from one config file.

### Can I use Marrow today?

Not yet. The repository is currently in the planning / skeleton stage (pre-alpha). Phase 0 will verify Blood on Windows and fill in `docs/FINDINGS.md` before any bindings or APIs are written.

### How can I help?

Read `PLAN.md` and `CONTRIBUTING.md` in the repository. Opening issues about documentation, Windows setup or design questions is welcome once the project moves into Phase 0.
