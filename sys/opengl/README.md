# `sys/opengl`

**Status:** Phase 1 — hand-written minimal subset (will be replaced by `marrow-bindgen` + Khronos `gl.xml` in Phase 2).

## What it provides

- Core GL constants (`GL_COLOR_BUFFER_BIT`, `GL_DEPTH_BUFFER_BIT`, `GL_TRIANGLES`, `GL_NO_ERROR`, `GL_VENDOR`, `GL_RENDERER`, `GL_VERSION`)
- `extern service Gl` (`glClearColor`, `glClear`, `glViewport`, `glGetError`, `glDrawArrays`)
- Platform link libraries: `opengl32` (Windows), `GL` (Linux), `OpenGL.framework` (macOS)

Consumers must opt in with `Dep { name: "sys.opengl", allow_ffi: true }`.
