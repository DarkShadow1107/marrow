#include <stdint.h>
#include <stddef.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

typedef void (*PFN_llama_backend_init)(void);
typedef void (*PFN_llama_backend_free)(void);
typedef size_t (*PFN_llama_max_devices)(void);
typedef int (*PFN_llama_supports_gpu_offload)(void);
typedef int (*PFN_llama_supports_mmap)(void);

static HMODULE g_llama_lib = NULL;
static PFN_llama_backend_init g_backend_init = NULL;
static PFN_llama_backend_free g_backend_free = NULL;
static PFN_llama_max_devices g_max_devices = NULL;
static PFN_llama_supports_gpu_offload g_gpu_offload = NULL;
static PFN_llama_supports_mmap g_mmap = NULL;
static int g_llama_probed = 0;

static int marrow_llama_load(void) {
    if (!g_llama_probed) {
        g_llama_probed = 1;
        g_llama_lib = LoadLibraryA("llama.dll");
        if (g_llama_lib == NULL) {
            g_llama_lib = LoadLibraryA("libllama.dll");
        }
        if (g_llama_lib != NULL) {
            g_backend_init = (PFN_llama_backend_init)GetProcAddress(g_llama_lib, "llama_backend_init");
            g_backend_free = (PFN_llama_backend_free)GetProcAddress(g_llama_lib, "llama_backend_free");
            g_max_devices = (PFN_llama_max_devices)GetProcAddress(g_llama_lib, "llama_max_devices");
            g_gpu_offload = (PFN_llama_supports_gpu_offload)GetProcAddress(g_llama_lib, "llama_supports_gpu_offload");
            g_mmap = (PFN_llama_supports_mmap)GetProcAddress(g_llama_lib, "llama_supports_mmap");
        }
    }
    return (g_llama_lib != NULL && g_backend_init != NULL && g_backend_free != NULL) ? 1 : 0;
}

#elif defined(__linux__) || defined(__APPLE__)
#include <dlfcn.h>

typedef void (*PFN_llama_backend_init)(void);
typedef void (*PFN_llama_backend_free)(void);
typedef size_t (*PFN_llama_max_devices)(void);
typedef int (*PFN_llama_supports_gpu_offload)(void);
typedef int (*PFN_llama_supports_mmap)(void);

static void* g_llama_lib = NULL;
static PFN_llama_backend_init g_backend_init = NULL;
static PFN_llama_backend_free g_backend_free = NULL;
static PFN_llama_max_devices g_max_devices = NULL;
static PFN_llama_supports_gpu_offload g_gpu_offload = NULL;
static PFN_llama_supports_mmap g_mmap = NULL;
static int g_llama_probed = 0;

static int marrow_llama_load(void) {
    if (!g_llama_probed) {
        g_llama_probed = 1;
#if defined(__APPLE__)
        g_llama_lib = dlopen("libllama.dylib", RTLD_LAZY);
#else
        g_llama_lib = dlopen("libllama.so", RTLD_LAZY);
#endif
        if (g_llama_lib != NULL) {
            g_backend_init = (PFN_llama_backend_init)dlsym(g_llama_lib, "llama_backend_init");
            g_backend_free = (PFN_llama_backend_free)dlsym(g_llama_lib, "llama_backend_free");
            g_max_devices = (PFN_llama_max_devices)dlsym(g_llama_lib, "llama_max_devices");
            g_gpu_offload = (PFN_llama_supports_gpu_offload)dlsym(g_llama_lib, "llama_supports_gpu_offload");
            g_mmap = (PFN_llama_supports_mmap)dlsym(g_llama_lib, "llama_supports_mmap");
        }
    }
    return (g_llama_lib != NULL && g_backend_init != NULL && g_backend_free != NULL) ? 1 : 0;
}

#else
static int marrow_llama_load(void) { return 0; }
#endif

int32_t marrow_llama_is_available(void) {
    return marrow_llama_load();
}

int32_t marrow_llama_backend_init(void) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_llama_load()) {
        return -100;
    }
    g_backend_init();
    return 0;
#else
    return -100;
#endif
}

void marrow_llama_backend_free(void) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (marrow_llama_load() && g_backend_free != NULL) {
        g_backend_free();
    }
#endif
}

uint32_t marrow_llama_max_devices(void) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_llama_load() || g_max_devices == NULL) {
        return 0u;
    }
    return (uint32_t)g_max_devices();
#else
    return 0u;
#endif
}

int32_t marrow_llama_supports_gpu_offload(void) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_llama_load() || g_gpu_offload == NULL) {
        return 0;
    }
    return g_gpu_offload() ? 1 : 0;
#else
    return 0;
#endif
}

int32_t marrow_llama_supports_mmap(void) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_llama_load() || g_mmap == NULL) {
        return 0;
    }
    return g_mmap() ? 1 : 0;
#else
    return 0;
#endif
}

uint32_t marrow_llama_abi_version(void) {
    return 1u;
}

uint32_t marrow_llama_default_n_ctx(void) {
    return 4096u;
}

uint32_t marrow_llama_default_n_batch(void) {
    return 512u;
}
