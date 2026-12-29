# `packages/interop` (`marrow.interop`)

**Status:** Phase 4 — v0.1 implemented (zero `std.Unsafe`).

## What v0.1 provides

- `AbiVersion` and `check_abi(expected, actual)` for validating C/C++ boundary compatibility
- `InteropError` and `check_status(code, context)` for mapping C integer status codes to typed failures
- `pack_handle`, `handle_index`, `handle_gen`, and generational `HandleTable<T>` (rejects stale handles after removal; handle `0` is always invalid)

See [PLAN.md §4.2](../../PLAN.md#42-cpp2blood-porting-assistant) and [docs/porting-guide.md](../../docs/porting-guide.md).
