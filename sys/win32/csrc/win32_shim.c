#include <stdint.h>
#include <stddef.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dwmapi.h>
#include <string.h>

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

#endif
