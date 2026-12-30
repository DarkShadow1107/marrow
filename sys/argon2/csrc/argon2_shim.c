#include <stdint.h>
#include <stddef.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

typedef int (*PFN_argon2id_hash_encoded)(
    uint32_t t_cost, uint32_t m_cost, uint32_t parallelism,
    const void* pwd, size_t pwdlen,
    const void* salt, size_t saltlen,
    size_t hashlen, char* encoded, size_t encodedlen);

typedef int (*PFN_argon2id_verify)(
    const char* encoded, const void* pwd, size_t pwdlen);

static HMODULE g_argon2_lib = NULL;
static PFN_argon2id_hash_encoded g_hash_encoded = NULL;
static PFN_argon2id_verify g_verify = NULL;
static int g_argon2_probed = 0;

static int marrow_argon2_load(void) {
    if (!g_argon2_probed) {
        g_argon2_probed = 1;
        g_argon2_lib = LoadLibraryA("argon2.dll");
        if (g_argon2_lib == NULL) {
            g_argon2_lib = LoadLibraryA("libargon2.dll");
        }
        if (g_argon2_lib != NULL) {
            g_hash_encoded = (PFN_argon2id_hash_encoded)GetProcAddress(g_argon2_lib, "argon2id_hash_encoded");
            g_verify = (PFN_argon2id_verify)GetProcAddress(g_argon2_lib, "argon2id_verify");
        }
    }
    return (g_argon2_lib != NULL && g_hash_encoded != NULL && g_verify != NULL) ? 1 : 0;
}

#elif defined(__linux__) || defined(__APPLE__)
#include <dlfcn.h>

typedef int (*PFN_argon2id_hash_encoded)(
    uint32_t t_cost, uint32_t m_cost, uint32_t parallelism,
    const void* pwd, size_t pwdlen,
    const void* salt, size_t saltlen,
    size_t hashlen, char* encoded, size_t encodedlen);

typedef int (*PFN_argon2id_verify)(
    const char* encoded, const void* pwd, size_t pwdlen);

static void* g_argon2_lib = NULL;
static PFN_argon2id_hash_encoded g_hash_encoded = NULL;
static PFN_argon2id_verify g_verify = NULL;
static int g_argon2_probed = 0;

static int marrow_argon2_load(void) {
    if (!g_argon2_probed) {
        g_argon2_probed = 1;
#if defined(__APPLE__)
        g_argon2_lib = dlopen("libargon2.dylib", RTLD_LAZY);
#else
        g_argon2_lib = dlopen("libargon2.so.1", RTLD_LAZY);
        if (g_argon2_lib == NULL) {
            g_argon2_lib = dlopen("libargon2.so", RTLD_LAZY);
        }
#endif
        if (g_argon2_lib != NULL) {
            g_hash_encoded = (PFN_argon2id_hash_encoded)dlsym(g_argon2_lib, "argon2id_hash_encoded");
            g_verify = (PFN_argon2id_verify)dlsym(g_argon2_lib, "argon2id_verify");
        }
    }
    return (g_argon2_lib != NULL && g_hash_encoded != NULL && g_verify != NULL) ? 1 : 0;
}

#else
static int marrow_argon2_load(void) { return 0; }
#endif

int32_t marrow_argon2_is_available(void) {
    return marrow_argon2_load();
}

uint32_t marrow_argon2_recommended_t_cost(void) {
    return 3u;
}

uint32_t marrow_argon2_recommended_m_cost(void) {
    return 65536u;
}

uint32_t marrow_argon2_recommended_parallelism(void) {
    return 1u;
}

int32_t marrow_argon2_hash_encoded(
    uint32_t t_cost, uint32_t m_cost, uint32_t parallelism,
    const uint8_t* pwd, uint64_t pwdlen,
    const uint8_t* salt, uint64_t saltlen,
    uint64_t hashlen, uint8_t* encoded, uint64_t encodedlen) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_argon2_load()) {
        return -100;
    }
    return (int32_t)g_hash_encoded(
        t_cost, m_cost, parallelism,
        (const void*)pwd, (size_t)pwdlen,
        (const void*)salt, (size_t)saltlen,
        (size_t)hashlen, (char*)encoded, (size_t)encodedlen);
#else
    (void)t_cost; (void)m_cost; (void)parallelism;
    (void)pwd; (void)pwdlen; (void)salt; (void)saltlen;
    (void)hashlen; (void)encoded; (void)encodedlen;
    return -100;
#endif
}

int32_t marrow_argon2_verify(
    const uint8_t* encoded, const uint8_t* pwd, uint64_t pwdlen) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_argon2_load()) {
        return -100;
    }
    return (int32_t)g_verify((const char*)encoded, (const void*)pwd, (size_t)pwdlen);
#else
    (void)encoded; (void)pwd; (void)pwdlen;
    return -100;
#endif
}
