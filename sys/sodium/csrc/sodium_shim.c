#include <stdint.h>
#include <stddef.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

typedef int (*PFN_sodium_init)(void);
typedef void (*PFN_randombytes_buf)(void* buf, size_t size);
typedef int (*PFN_sodium_memcmp)(const void* b1, const void* b2, size_t len);

static HMODULE g_sodium_lib = NULL;
static PFN_sodium_init g_sodium_init = NULL;
static PFN_randombytes_buf g_randombytes_buf = NULL;
static PFN_sodium_memcmp g_sodium_memcmp = NULL;
static int g_sodium_probed = 0;

static int marrow_sodium_load(void) {
    if (!g_sodium_probed) {
        g_sodium_probed = 1;
        g_sodium_lib = LoadLibraryA("libsodium.dll");
        if (g_sodium_lib == NULL) {
            g_sodium_lib = LoadLibraryA("sodium.dll");
        }
        if (g_sodium_lib != NULL) {
            g_sodium_init = (PFN_sodium_init)GetProcAddress(g_sodium_lib, "sodium_init");
            g_randombytes_buf = (PFN_randombytes_buf)GetProcAddress(g_sodium_lib, "randombytes_buf");
            g_sodium_memcmp = (PFN_sodium_memcmp)GetProcAddress(g_sodium_lib, "sodium_memcmp");
        }
    }
    return (g_sodium_lib != NULL && g_sodium_init != NULL && g_randombytes_buf != NULL && g_sodium_memcmp != NULL) ? 1 : 0;
}

#elif defined(__linux__) || defined(__APPLE__)
#include <dlfcn.h>

typedef int (*PFN_sodium_init)(void);
typedef void (*PFN_randombytes_buf)(void* buf, size_t size);
typedef int (*PFN_sodium_memcmp)(const void* b1, const void* b2, size_t len);

static void* g_sodium_lib = NULL;
static PFN_sodium_init g_sodium_init = NULL;
static PFN_randombytes_buf g_randombytes_buf = NULL;
static PFN_sodium_memcmp g_sodium_memcmp = NULL;
static int g_sodium_probed = 0;

static int marrow_sodium_load(void) {
    if (!g_sodium_probed) {
        g_sodium_probed = 1;
#if defined(__APPLE__)
        g_sodium_lib = dlopen("libsodium.dylib", RTLD_LAZY);
#else
        g_sodium_lib = dlopen("libsodium.so.26", RTLD_LAZY);
        if (g_sodium_lib == NULL) {
            g_sodium_lib = dlopen("libsodium.so.23", RTLD_LAZY);
        }
        if (g_sodium_lib == NULL) {
            g_sodium_lib = dlopen("libsodium.so", RTLD_LAZY);
        }
#endif
        if (g_sodium_lib != NULL) {
            g_sodium_init = (PFN_sodium_init)dlsym(g_sodium_lib, "sodium_init");
            g_randombytes_buf = (PFN_randombytes_buf)dlsym(g_sodium_lib, "randombytes_buf");
            g_sodium_memcmp = (PFN_sodium_memcmp)dlsym(g_sodium_lib, "sodium_memcmp");
        }
    }
    return (g_sodium_lib != NULL && g_sodium_init != NULL && g_randombytes_buf != NULL && g_sodium_memcmp != NULL) ? 1 : 0;
}

#else
static int marrow_sodium_load(void) { return 0; }
#endif

int32_t marrow_sodium_is_available(void) {
    return marrow_sodium_load();
}

int32_t marrow_sodium_init(void) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load()) {
        return -100;
    }
    return (int32_t)g_sodium_init();
#else
    return -100;
#endif
}

uint64_t marrow_sodium_random_u64(void) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load()) {
        return 0u;
    }
    uint64_t out = 0u;
    g_randombytes_buf(&out, sizeof(out));
    return out;
#else
    return 0u;
#endif
}

int32_t marrow_sodium_memcmp(const uint8_t* a, const uint8_t* b, uint64_t len) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load()) {
        return -100;
    }
    return (int32_t)g_sodium_memcmp((const void*)a, (const void*)b, (size_t)len);
#else
    (void)a; (void)b; (void)len;
    return -100;
#endif
}

uint32_t marrow_sodium_aead_key_bytes(void) {
    return 32u;
}

uint32_t marrow_sodium_aead_nonce_bytes(void) {
    return 24u;
}

uint32_t marrow_sodium_aead_tag_bytes(void) {
    return 16u;
}
