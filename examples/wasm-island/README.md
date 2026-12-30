# `examples/wasm-island`

Pure-Blood WebAssembly module (`marrow-island.wasm`) powering the live **Beat** sequencer preset/toggle/BPM logic and deterministic voxel height sampling on the [Marrow docs site](https://DarkShadow1107.github.io/marrow/).

Zero FFI, zero `std.Unsafe`, zero capabilities (`caps: []`).

## Build WASM

```powershell
$env:BLOOD_CC = "C:\Program Files\LLVM\bin\clang.exe"
$env:BLOOD_WASM_LD = "C:\Program Files\LLVM\bin\wasm-ld.exe"
blood build examples.wasm_island.main --target wasm32-wasip1 -o site/static/assets/media/marrow-island.wasm
```

## Exported functions

- `marrow_beat_preset(id: u32) -> u32` — packed 32-bit 4×8 beat bitmask (`0=pulse`, `1=heartbeat`, `2=drip`, `3=rush`)
- `marrow_beat_toggle(mask: u32, row: u32, col: u32) -> u32` — toggles step bit `(row * 8 + col)`
- `marrow_beat_clamp_bpm(bpm: u32) -> u32` — clamps BPM to `[60, 180]`
- `marrow_voxel_height(seed: u32, x: i32, z: i32) -> i32` — deterministic terrain height (`4..24`)
