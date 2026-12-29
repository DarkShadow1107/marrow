# `tools/bindgen` (`marrow-bindgen`)

**Status:** Planned — Phase 2

## Purpose

Generate Blood FFI bindings (`sys/*`) and safe, effect-typed wrappers from C headers (via libclang), Khronos XML registries (`gl.xml` / `vk.xml`), and Microsoft `win32metadata`.

## Planned contents

- Header / XML / metadata parsers
- Config format for rename rules, ownership annotations (`creates`/`destroys`), pure functions and callback signatures
- Snapshot tests comparing generated output against hand-written Phase 1 bindings
- Vendored local-generation mode in case Phase 0 finds third-party packages cannot use raw FFI

See [PLAN.md §4.1](../../PLAN.md#41-marrow-bindgen-the-keystone).
