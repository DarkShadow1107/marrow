# `tools/cpp2blood` (`marrow-cpp2blood`)

**Status:** Phase 4 — v0.1 implemented in pure Blood.

## What v0.1 does

- Parses C++ header files to extract `struct` fields and `class` method declarations.
- Flags porting hazards with line numbers (`template`, `virtual-dispatch`, `exception`, `threading`, `stl-map`, `raw-pointer`).
- Maps common C++ types (`uint8_t`, `uint32_t`, `int`, `float`, `double`, `std::string`, `std::vector<T>`) to Blood types.
- Emits either a Blood skeleton (`emit_skeleton`) or a Markdown porting report (`--report`).

## Usage

```powershell
blood build tools.cpp2blood.main -o build/marrow-cpp2blood.exe
.\build\marrow-cpp2blood.exe path\to\Compression.hpp --ns voxel.compression
.\build\marrow-cpp2blood.exe path\to\Compression.hpp --report
```

See [PLAN.md §4.2](../../PLAN.md#42-cpp2blood-porting-assistant) and [docs/porting-guide.md](../../docs/porting-guide.md).
