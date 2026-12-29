# `packages/audio` (`marrow.audio`)

**Status:** Phase 3 — v0.1 safe, effect-typed wrapper over `sys.miniaudio` (zero `std.Unsafe`).

## What v0.1 provides

- `AudioError`, `ToneSpec`
- `backend_version()`, `probe_device()`, `play_tone(spec)` (volume clamped to `[0.0, 1.0]`)

## Planned next

- Streaming sound playback, mixer buses and 3D positional audio
- Interop with Blood's first-party `audio` synthesis package
