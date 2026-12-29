# `sys/miniaudio`

**Status:** Phase 1 — hand-written minimal C shim over vendored `miniaudio.h` (will be expanded/generated with `marrow-bindgen` in Phase 2).

## Upstream library

- **Library:** [miniaudio](https://github.com/mackron/miniaudio)
- **Version:** `0.11.23` (vendored at `csrc/miniaudio.h`)
- **License:** Public Domain or MIT-0

## What it provides

- `extern service Miniaudio`: `version_major`, `version_minor`, `version_revision`, `probe_context`, `play_tone_ms`
- Helper functions: `version_string()`, `probe_ok()`, `play_tone(freq_hz, duration_ms, volume)`

Consumers must opt in with `Dep { name: "sys.miniaudio", allow_ffi: true }`.
