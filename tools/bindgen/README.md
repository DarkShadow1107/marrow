# `tools/bindgen` (`marrow-bindgen`)

**Status:** Phase 2 — v0.1 implemented in pure Blood.

## What v0.1 does

- Reads a JSON config (`bindgen.json`) specifying `module_ns`, `service_name`, `header`, `symbol_prefix`, `const_prefix`, `const_type`, `strip_prefix`, and optional `out_file`.
- Parses C `#define` integer/hex constants (skipping function-like macros) and top-level C function declarations/definitions.
- Collapses `(const uint8_t* name, size_t name_len)` slice pairs into Blood `[u8]` parameters.
- Maps core C and OpenGL scalar types to Blood types and converts `CamelCase` method names to `snake_case`.
- Emits deterministic Blood `pub const` + `pub extern service` bindings with `--out PATH` and `--check` drift detection.

## Usage

```powershell
blood build tools.bindgen.main -o build/marrow-bindgen.exe
.\build\marrow-bindgen.exe sys/miniaudio/bindgen.json
.\build\marrow-bindgen.exe sys/glfw/bindgen.json
```

## Planned next (v0.2+)

- Khronos `gl.xml` / `vk.xml` registry importer for full OpenGL and Vulkan bindings
- Microsoft `win32metadata` importer for `sys/win32`
- Automatic safe-wrapper generation (owned handles, typed effects, error mapping)
