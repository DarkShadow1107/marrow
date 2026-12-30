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
typedef int (*PFN_aead_encrypt)(
    unsigned char* c, unsigned long long* clen_p,
    const unsigned char* m, unsigned long long mlen,
    const unsigned char* ad, unsigned long long adlen,
    const unsigned char* nsec, const unsigned char* npub,
    const unsigned char* k);
typedef int (*PFN_aead_decrypt)(
    unsigned char* m, unsigned long long* mlen_p,
    unsigned char* nsec,
    const unsigned char* c, unsigned long long clen,
    const unsigned char* ad, unsigned long long adlen,
    const unsigned char* npub, const unsigned char* k);
typedef int (*PFN_ed25519_keypair)(unsigned char* pk, unsigned char* sk);
typedef int (*PFN_ed25519_sign_detached)(
    unsigned char* sig, unsigned long long* siglen_p,
    const unsigned char* m, unsigned long long mlen,
    const unsigned char* sk);
typedef int (*PFN_ed25519_verify_detached)(
    const unsigned char* sig,
    const unsigned char* m, unsigned long long mlen,
    const unsigned char* pk);

static HMODULE g_sodium_lib = NULL;
static PFN_sodium_init g_sodium_init = NULL;
static PFN_randombytes_buf g_randombytes_buf = NULL;
static PFN_sodium_memcmp g_sodium_memcmp = NULL;
static PFN_aead_encrypt g_aead_encrypt = NULL;
static PFN_aead_decrypt g_aead_decrypt = NULL;
static PFN_ed25519_keypair g_ed25519_keypair = NULL;
static PFN_ed25519_sign_detached g_ed25519_sign = NULL;
static PFN_ed25519_verify_detached g_ed25519_verify = NULL;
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
            g_aead_encrypt = (PFN_aead_encrypt)GetProcAddress(g_sodium_lib, "crypto_aead_xchacha20poly1305_ietf_encrypt");
            g_aead_decrypt = (PFN_aead_decrypt)GetProcAddress(g_sodium_lib, "crypto_aead_xchacha20poly1305_ietf_decrypt");
            g_ed25519_keypair = (PFN_ed25519_keypair)GetProcAddress(g_sodium_lib, "crypto_sign_ed25519_keypair");
            g_ed25519_sign = (PFN_ed25519_sign_detached)GetProcAddress(g_sodium_lib, "crypto_sign_ed25519_detached");
            g_ed25519_verify = (PFN_ed25519_verify_detached)GetProcAddress(g_sodium_lib, "crypto_sign_ed25519_verify_detached");
        }
    }
    return (g_sodium_lib != NULL && g_sodium_init != NULL && g_randombytes_buf != NULL && g_sodium_memcmp != NULL) ? 1 : 0;
}

#elif defined(__linux__) || defined(__APPLE__)
#include <dlfcn.h>

typedef int (*PFN_sodium_init)(void);
typedef void (*PFN_randombytes_buf)(void* buf, size_t size);
typedef int (*PFN_sodium_memcmp)(const void* b1, const void* b2, size_t len);
typedef int (*PFN_aead_encrypt)(
    unsigned char* c, unsigned long long* clen_p,
    const unsigned char* m, unsigned long long mlen,
    const unsigned char* ad, unsigned long long adlen,
    const unsigned char* nsec, const unsigned char* npub,
    const unsigned char* k);
typedef int (*PFN_aead_decrypt)(
    unsigned char* m, unsigned long long* mlen_p,
    unsigned char* nsec,
    const unsigned char* c, unsigned long long clen,
    const unsigned char* ad, unsigned long long adlen,
    const unsigned char* npub, const unsigned char* k);
typedef int (*PFN_ed25519_keypair)(unsigned char* pk, unsigned char* sk);
typedef int (*PFN_ed25519_sign_detached)(
    unsigned char* sig, unsigned long long* siglen_p,
    const unsigned char* m, unsigned long long mlen,
    const unsigned char* sk);
typedef int (*PFN_ed25519_verify_detached)(
    const unsigned char* sig,
    const unsigned char* m, unsigned long long mlen,
    const unsigned char* pk);

static void* g_sodium_lib = NULL;
static PFN_sodium_init g_sodium_init = NULL;
static PFN_randombytes_buf g_randombytes_buf = NULL;
static PFN_sodium_memcmp g_sodium_memcmp = NULL;
static PFN_aead_encrypt g_aead_encrypt = NULL;
static PFN_aead_decrypt g_aead_decrypt = NULL;
static PFN_ed25519_keypair g_ed25519_keypair = NULL;
static PFN_ed25519_sign_detached g_ed25519_sign = NULL;
static PFN_ed25519_verify_detached g_ed25519_verify = NULL;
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
            g_aead_encrypt = (PFN_aead_encrypt)dlsym(g_sodium_lib, "crypto_aead_xchacha20poly1305_ietf_encrypt");
            g_aead_decrypt = (PFN_aead_decrypt)dlsym(g_sodium_lib, "crypto_aead_xchacha20poly1305_ietf_decrypt");
            g_ed25519_keypair = (PFN_ed25519_keypair)dlsym(g_sodium_lib, "crypto_sign_ed25519_keypair");
            g_ed25519_sign = (PFN_ed25519_sign_detached)dlsym(g_sodium_lib, "crypto_sign_ed25519_detached");
            g_ed25519_verify = (PFN_ed25519_verify_detached)dlsym(g_sodium_lib, "crypto_sign_ed25519_verify_detached");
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

int32_t marrow_sodium_random_bytes(uint8_t* out, uint64_t len) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load()) {
        return -100;
    }
    g_randombytes_buf((void*)out, (size_t)len);
    return 0;
#else
    (void)out; (void)len;
    return -100;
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

int32_t marrow_sodium_aead_encrypt(
    const uint8_t* key, const uint8_t* nonce,
    const uint8_t* pt, uint64_t pt_len,
    const uint8_t* aad, uint64_t aad_len,
    uint8_t* ct, uint64_t* ct_len) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load() || g_aead_encrypt == NULL) {
        return -100;
    }
    unsigned long long out_len = 0ULL;
    int rc = g_aead_encrypt(ct, &out_len, pt, (unsigned long long)pt_len,
                            aad, (unsigned long long)aad_len, NULL, nonce, key);
    if (ct_len != NULL) *ct_len = (uint64_t)out_len;
    return (int32_t)rc;
#else
    (void)key; (void)nonce; (void)pt; (void)pt_len; (void)aad; (void)aad_len; (void)ct; (void)ct_len;
    return -100;
#endif
}

int32_t marrow_sodium_aead_decrypt(
    const uint8_t* key, const uint8_t* nonce,
    const uint8_t* ct, uint64_t ct_len,
    const uint8_t* aad, uint64_t aad_len,
    uint8_t* pt, uint64_t* pt_len) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load() || g_aead_decrypt == NULL) {
        return -100;
    }
    unsigned long long out_len = 0ULL;
    int rc = g_aead_decrypt(pt, &out_len, NULL, ct, (unsigned long long)ct_len,
                            aad, (unsigned long long)aad_len, nonce, key);
    if (pt_len != NULL) *pt_len = (uint64_t)out_len;
    return (int32_t)rc;
#else
    (void)key; (void)nonce; (void)ct; (void)ct_len; (void)aad; (void)aad_len; (void)pt; (void)pt_len;
    return -100;
#endif
}

int32_t marrow_sodium_ed25519_keypair(uint8_t* pk, uint8_t* sk) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load() || g_ed25519_keypair == NULL) {
        return -100;
    }
    return (int32_t)g_ed25519_keypair(pk, sk);
#else
    (void)pk; (void)sk;
    return -100;
#endif
}

int32_t marrow_sodium_ed25519_sign(const uint8_t* sk, const uint8_t* msg, uint64_t msg_len, uint8_t* sig) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load() || g_ed25519_sign == NULL) {
        return -100;
    }
    unsigned long long sig_len = 0ULL;
    return (int32_t)g_ed25519_sign(sig, &sig_len, msg, (unsigned long long)msg_len, sk);
#else
    (void)sk; (void)msg; (void)msg_len; (void)sig;
    return -100;
#endif
}

int32_t marrow_sodium_ed25519_verify(const uint8_t* pk, const uint8_t* sig, const uint8_t* msg, uint64_t msg_len) {
#if defined(_WIN32) || defined(__linux__) || defined(__APPLE__)
    if (!marrow_sodium_load() || g_ed25519_verify == NULL) {
        return -100;
    }
    return (int32_t)g_ed25519_verify(sig, msg, (unsigned long long)msg_len, pk);
#else
    (void)pk; (void)sig; (void)msg; (void)msg_len;
    return -100;
#endif
}

uint32_t marrow_sodium_aead_key_bytes(void) { return 32u; }
uint32_t marrow_sodium_aead_nonce_bytes(void) { return 24u; }
uint32_t marrow_sodium_aead_tag_bytes(void) { return 16u; }
uint32_t marrow_sodium_ed25519_pk_bytes(void) { return 32u; }
uint32_t marrow_sodium_ed25519_sk_bytes(void) { return 64u; }
uint32_t marrow_sodium_ed25519_sig_bytes(void) { return 64u; }
