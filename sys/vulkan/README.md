# `sys.vulkan`

Zero-SDK dynamic Vulkan loader shim (`vulkan-1.dll` via `LoadLibraryA` + `vkGetInstanceProcAddr` on Windows, clean stubs on Linux/macOS CI).

Provides safe instance creation, physical GPU enumeration, Vulkan API version decoding, device type inspection, and compute queue family probing without requiring the Vulkan SDK headers at compile time.
