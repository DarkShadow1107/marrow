# `tools/cpp2blood`

**Status:** Planned — Phase 4

## Purpose

Incremental C++ to Blood porting assistant reading a C++ project via `compile_commands.json` (libclang).

## Planned contents

- Blood skeleton emitter for structs, enums, free functions and method signatures
- Porting report flagging constructs needing manual work (templates, virtual inheritance, raw pointers, exceptions, globals, threads)
- C ABI shim generator for strangler-pattern module-by-module migration

See [PLAN.md §4.2](../../PLAN.md#42-cpp2blood-porting-assistant) and [docs/porting-guide.md](../../docs/porting-guide.md).
