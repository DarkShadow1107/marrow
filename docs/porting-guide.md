# C++ to Blood Porting Guide

> **Status:** stub — Blood equivalents are marked `TBD` until Phase 0 completes and real Blood syntax/semantics are verified in [FINDINGS.md](FINDINGS.md).

## Purpose

This guide documents how to migrate an existing C++ codebase (starting with **Voxel-Sim Architect**) to Blood incrementally using Marrow, without a risky big-bang rewrite.

## The "strangler" migration pattern

1. Pick one leaf module with clear inputs/outputs (for example noise or world generation).
2. Put a plain C ABI shim in front of the module boundary (`tools/cpp2blood` will help generate this in Phase 4).
3. Reimplement the module in Blood and verify it matches the C++ output using golden tests (same seed → same world data).
4. Switch callers to the Blood module, remove the C++ implementation, and repeat for the next module.

## C++ to Blood idiom map

| C++ construct | Blood equivalent | Notes |
|---|---|---|
| Classes / structs with methods | TBD after Phase 0 | Record data layout rules for FFI |
| RAII / destructors | TBD after Phase 0 | Check drop/cleanup semantics for wrapped C handles |
| Templates | TBD after Phase 0 | Check generics vs. specialization |
| Inheritance / virtual dispatch | TBD after Phase 0 | Likely composition / interfaces / multiple dispatch |
| Raw pointers | TBD after Phase 0 | Confine to `sys/` and `packages/interop/` |
| Exceptions | TBD after Phase 0 | Map to typed failure effects |
| Globals / singletons | TBD after Phase 0 | Pass explicitly via typed effects / services |
| `std::thread` / `std::mutex` | TBD after Phase 0 | Evaluate Blood structured concurrency |
| STL containers (`vector`, `unordered_map`, `string`) | TBD after Phase 0 | Map to stdlib collections |
