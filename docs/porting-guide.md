# C++ to Blood Porting Guide

> **Status:** updated with verified Blood `v0.0.26` equivalents from `blood guide` and [FINDINGS.md](FINDINGS.md).

## Purpose

This guide documents how to migrate an existing C++ codebase (starting with **Voxel-Sim Architect**) to Blood incrementally using Marrow, without a risky big-bang rewrite.

## The "strangler" migration pattern

1. Pick one leaf module with clear inputs/outputs (for example compression, math, or noise/world generation).
2. Run `tools/cpp2blood` to inspect hazards and generate a Blood skeleton.
3. Put a plain C ABI shim in front of the module boundary and validate compatibility with `packages/interop` (`AbiVersion`, `check_abi`, `HandleTable<T>`).
4. Reimplement the module in Blood and verify it matches the C++ output using golden tests (same input/seed → same output).
5. Switch callers to the Blood module, remove the C++ implementation, and repeat for the next module.

## C++ to Blood idiom map (verified on Blood `v0.0.26`)

| C++ construct | Blood equivalent | Notes |
|---|---|---|
| Classes / structs with methods | `pub struct Name { .. }` + `pub fn Name.method(..)` | Data and functions are separate; no inheritance |
| RAII / destructors | `defer` / `errdefer` + `linear` types | `errdefer` runs only on failure |
| Templates | Generics `<T>` / `<T: Trait>` | No C++ SFINAE or variadic template specialization |
| Inheritance / virtual dispatch | `enum` + `match`, or `service` with swappable layers | No `dyn` trait objects yet |
| Raw pointers | `std.ffi.{Ptr, MutPtr}` or `u64` opaque handles | Confine to `sys/` and `packages/interop/` |
| Exceptions (`try`/`throw`/`catch`) | Typed failures: `fails { E }`, `?`, `try { .. } catch { .. }` | Explicit in function signatures |
| Globals / singletons | Explicit `needs { Service }` + `provide { .. }` | Swappable in tests with fake layers |
| `std::thread` / `std::mutex` | `scope`, `fork`, `par_map`, `std.sync.{Mutex, Atomic, Channel}` | Structured concurrency with `PoolTasks` |
| STL containers | `Vec<T>`, `Map<K, V>`, `Set<T>`, `str`, `std.bytes.Bytes` | Use `std.SecureMap` for untrusted keys |
