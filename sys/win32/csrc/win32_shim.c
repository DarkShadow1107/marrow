#include <stdint.h>
#include <stddef.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dwmapi.h>
#include <psapi.h>
#include <string.h>

static uint64_t marrow_ft_to_u64(FILETIME ft) {
    return ((uint64_t)ft.dwHighDateTime << 32) | (uint64_t)ft.dwLowDateTime;
}

static uint64_t g_prev_idle = 0;
static uint64_t g_prev_kernel = 0;
static uint64_t g_prev_user = 0;
static int g_cpu_init = 0;

uint32_t marrow_win32_memory_load_pct(void) {
    MEMORYSTATUSEX st;
    st.dwLength = sizeof(st);
    if (!GlobalMemoryStatusEx(&st)) {
        return 0u;
    }
    return (uint32_t)st.dwMemoryLoad;
}

uint64_t marrow_win32_memory_used_mb(void) {
    MEMORYSTATUSEX st;
    st.dwLength = sizeof(st);
    if (!GlobalMemoryStatusEx(&st)) {
        return 0u;
    }
    uint64_t used = st.ullTotalPhys >= st.ullAvailPhys ? (st.ullTotalPhys - st.ullAvailPhys) : 0u;
    return used / (1024u * 1024u);
}

uint64_t marrow_win32_memory_total_mb(void) {
    MEMORYSTATUSEX st;
    st.dwLength = sizeof(st);
    if (!GlobalMemoryStatusEx(&st)) {
        return 0u;
    }
    return st.ullTotalPhys / (1024u * 1024u);
}

uint32_t marrow_win32_cpu_sample_pct(void) {
    FILETIME idle_ft, kernel_ft, user_ft;
    if (!GetSystemTimes(&idle_ft, &kernel_ft, &user_ft)) {
        return 0u;
    }
    uint64_t idle = marrow_ft_to_u64(idle_ft);
    uint64_t kernel = marrow_ft_to_u64(kernel_ft);
    uint64_t user = marrow_ft_to_u64(user_ft);
    if (!g_cpu_init) {
        g_prev_idle = idle;
        g_prev_kernel = kernel;
        g_prev_user = user;
        g_cpu_init = 1;
        return 0u;
    }
    uint64_t d_idle = idle - g_prev_idle;
    uint64_t d_kernel = kernel - g_prev_kernel;
    uint64_t d_user = user - g_prev_user;
    g_prev_idle = idle;
    g_prev_kernel = kernel;
    g_prev_user = user;
    uint64_t total = d_kernel + d_user;
    if (total == 0u) {
        return 0u;
    }
    uint64_t busy = total >= d_idle ? (total - d_idle) : 0u;
    uint64_t pct = (busy * 100u) / total;
    return pct > 100u ? 100u : (uint32_t)pct;
}

uint64_t marrow_win32_uptime_sec(void) {
    return (uint64_t)(GetTickCount64() / 1000u);
}

uint64_t marrow_win32_process_rss_kb(void) {
    PROCESS_MEMORY_COUNTERS pmc;
    if (!K32GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return 0u;
    }
    return (uint64_t)(pmc.WorkingSetSize / 1024u);
}

uint32_t marrow_win32_logical_cores(void) {
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    return si.dwNumberOfProcessors > 0 ? (uint32_t)si.dwNumberOfProcessors : 1u;
}

int32_t marrow_win32_apply_mica_active(int32_t dark, int32_t backdrop) {
    HWND hwnd = GetActiveWindow();
    if (hwnd == NULL) {
        hwnd = GetForegroundWindow();
    }
    if (hwnd == NULL) {
        return 0;
    }
    BOOL val = dark ? TRUE : FALSE;
    HRESULT hr1 = DwmSetWindowAttribute(hwnd, 20, &val, sizeof(val));
    int bd = (int)backdrop;
    HRESULT hr2 = DwmSetWindowAttribute(hwnd, 38, &bd, sizeof(bd));
    return (hr1 >= 0 && hr2 >= 0) ? 1 : 0;
}

uint32_t marrow_win32_system_dpi(void) {
    UINT dpi = GetDpiForSystem();
    return dpi > 0 ? (uint32_t)dpi : 96u;
}

int32_t marrow_win32_is_dark_mode(void) {
    DWORD value = 1;
    DWORD size = sizeof(value);
    LSTATUS st = RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme",
        RRF_RT_REG_DWORD,
        NULL,
        &value,
        &size
    );
    if (st != ERROR_SUCCESS) {
        return 0;
    }
    return value == 0 ? 1 : 0;
}

int32_t marrow_win32_is_high_contrast(void) {
    HIGHCONTRASTW hc;
    hc.cbSize = sizeof(hc);
    hc.dwFlags = 0;
    hc.lpszDefaultScheme = NULL;
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0)) {
        return 0;
    }
    return (hc.dwFlags & HCF_HIGHCONTRASTON) != 0 ? 1 : 0;
}

int32_t marrow_win32_set_dark_titlebar(uint64_t hwnd, int32_t enabled) {
    if (hwnd == 0) {
        return (int32_t)E_INVALIDARG;
    }
    BOOL val = enabled ? TRUE : FALSE;
    // DWMWA_USE_IMMERSIVE_DARK_MODE = 20
    HRESULT hr = DwmSetWindowAttribute((HWND)(uintptr_t)hwnd, 20, &val, sizeof(val));
    return (int32_t)hr;
}

int32_t marrow_win32_set_backdrop(uint64_t hwnd, int32_t kind) {
    if (hwnd == 0) {
        return (int32_t)E_INVALIDARG;
    }
    // DWMWA_SYSTEMBACKDROP_TYPE = 38 (0=Auto, 1=None, 2=Mica, 3=Acrylic, 4=Tabbed/MicaAlt)
    int backdrop = (int)kind;
    HRESULT hr = DwmSetWindowAttribute((HWND)(uintptr_t)hwnd, 38, &backdrop, sizeof(backdrop));
    return (int32_t)hr;
}

uint64_t marrow_win32_single_instance_acquire(const uint8_t* name, size_t name_len) {
    char buf[260];
    const char* prefix = "Local\\";
    size_t plen = 6;
    if (name == NULL || name_len == 0 || plen + name_len + 1 > sizeof(buf)) {
        return 0;
    }
    memcpy(buf, prefix, plen);
    memcpy(buf + plen, name, name_len);
    buf[plen + name_len] = '\0';

    SetLastError(0);
    HANDLE h = CreateMutexA(NULL, TRUE, buf);
    if (h == NULL) {
        return 0;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(h);
        return 0;
    }
    return (uint64_t)(uintptr_t)h;
}

void marrow_win32_single_instance_release(uint64_t handle) {
    if (handle != 0) {
        HANDLE h = (HANDLE)(uintptr_t)handle;
        ReleaseMutex(h);
        CloseHandle(h);
    }
}

#else

uint32_t marrow_win32_system_dpi(void) { return 96u; }
int32_t marrow_win32_is_dark_mode(void) { return 0; }
int32_t marrow_win32_is_high_contrast(void) { return 0; }
int32_t marrow_win32_set_dark_titlebar(uint64_t hwnd, int32_t enabled) { (void)hwnd; (void)enabled; return 0; }
int32_t marrow_win32_set_backdrop(uint64_t hwnd, int32_t kind) { (void)hwnd; (void)kind; return 0; }
uint64_t marrow_win32_single_instance_acquire(const uint8_t* name, size_t name_len) { (void)name; (void)name_len; return 1; }
void marrow_win32_single_instance_release(uint64_t handle) { (void)handle; }
uint32_t marrow_win32_memory_load_pct(void) { return 42u; }
uint64_t marrow_win32_memory_used_mb(void) { return 6800u; }
uint64_t marrow_win32_memory_total_mb(void) { return 16384u; }
uint32_t marrow_win32_cpu_sample_pct(void) { return 18u; }
uint64_t marrow_win32_uptime_sec(void) { return 3600u; }
uint64_t marrow_win32_process_rss_kb(void) { return 8192u; }
uint32_t marrow_win32_logical_cores(void) { return 8u; }
int32_t marrow_win32_apply_mica_active(int32_t dark, int32_t backdrop) { (void)dark; (void)backdrop; return 1; }

#endif
