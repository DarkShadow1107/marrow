# `packages/imgui`

**Status:** Planned — Phase 3

## Purpose

Safe immediate-mode UI wrapper over `sys/cimgui`. Acts as a migration bridge so ImGui-based C++ tools (like Voxel-Sim Architect) can port to Blood first and redesign onto native `ui-kit` later.

## Planned contents

- Owned context lifecycle and frame helpers
- Safe wrappers for common widgets, windows and docking
- Integration hooks for `packages/platform` and `packages/gfx`

See [PLAN.md §4.3](../../PLAN.md#43-gui-story-two-layers).
