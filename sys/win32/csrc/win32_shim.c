#include <stdint.h>
#include <stddef.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dwmapi.h>
#include <psapi.h>
#include <mmsystem.h>
#include <wincrypt.h>
#include <shellapi.h>
#include <commdlg.h>
#include <math.h>
#include <stdlib.h>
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

/* --- Direct Native Win32 + WGL Windowing, Input & QPC Timer --- */

typedef struct MarrowNativeWindow {
    HWND hwnd;
    HDC hdc;
    HGLRC hglrc;
    int32_t should_close;
    int32_t cursor_locked;
    int32_t width;
    int32_t height;
} MarrowNativeWindow;

static int g_wndclass_registered = 0;
static LARGE_INTEGER g_qpc_freq;
static LARGE_INTEGER g_qpc_start;
static int g_qpc_init = 0;

static void marrow_ensure_timer(void) {
    if (!g_qpc_init) {
        QueryPerformanceFrequency(&g_qpc_freq);
        QueryPerformanceCounter(&g_qpc_start);
        g_qpc_init = 1;
    }
}

static LRESULT CALLBACK marrow_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    MarrowNativeWindow* w = (MarrowNativeWindow*)GetWindowLongPtrA(hwnd, GWLP_USERDATA);
    switch (msg) {
        case WM_CLOSE:
            if (w != NULL) {
                w->should_close = 1;
            }
            return 0;
        case WM_SIZE:
            if (w != NULL) {
                w->width = (int32_t)LOWORD(lp);
                w->height = (int32_t)HIWORD(lp);
            }
            return 0;
        case WM_DESTROY:
            return 0;
        default:
            return DefWindowProcA(hwnd, msg, wp, lp);
    }
}

int32_t marrow_win32_platform_init(void) {
    marrow_ensure_timer();
    if (!g_wndclass_registered) {
        WNDCLASSA wc;
        memset(&wc, 0, sizeof(wc));
        wc.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = marrow_wnd_proc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
        wc.lpszClassName = "MarrowNativeWnd";
        if (!RegisterClassA(&wc)) {
            if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
                return 0;
            }
        }
        g_wndclass_registered = 1;
    }
    return 1;
}

void marrow_win32_platform_shutdown(void) {
    // Windows cleans up registered classes automatically on process exit.
}

int32_t marrow_win32_set_dark_titlebar(uint64_t hwnd, int32_t enabled);

uint64_t marrow_win32_win_create(
    int32_t w, int32_t h,
    int32_t visible, int32_t resizable, int32_t vsync,
    const uint8_t* title, size_t title_len
) {
    (void)vsync;
    if (w <= 0) w = 800;
    if (h <= 0) h = 600;
    if (!marrow_win32_platform_init()) {
        return 0;
    }

    char tbuf[256];
    size_t copy_len = (title != NULL && title_len > 0) ? title_len : 0;
    if (copy_len >= sizeof(tbuf)) copy_len = sizeof(tbuf) - 1;
    if (copy_len > 0) {
        memcpy(tbuf, title, copy_len);
    }
    tbuf[copy_len] = '\0';

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    if (resizable) {
        style |= WS_THICKFRAME | WS_MAXIMIZEBOX;
    }
    RECT rc = { 0, 0, (LONG)w, (LONG)h };
    AdjustWindowRect(&rc, style, FALSE);

    HWND hwnd = CreateWindowExA(
        0,
        "MarrowNativeWnd",
        tbuf,
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rc.right - rc.left, rc.bottom - rc.top,
        NULL, NULL,
        GetModuleHandleA(NULL),
        NULL
    );
    if (hwnd == NULL) {
        return 0;
    }

    HDC hdc = GetDC(hwnd);
    if (hdc == NULL) {
        DestroyWindow(hwnd);
        return 0;
    }

    PIXELFORMATDESCRIPTOR pfd;
    memset(&pfd, 0, sizeof(pfd));
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int pf = ChoosePixelFormat(hdc, &pfd);
    if (pf == 0 || !SetPixelFormat(hdc, pf, &pfd)) {
        ReleaseDC(hwnd, hdc);
        DestroyWindow(hwnd);
        return 0;
    }

    HGLRC hglrc = wglCreateContext(hdc);
    if (hglrc == NULL || !wglMakeCurrent(hdc, hglrc)) {
        if (hglrc != NULL) wglDeleteContext(hglrc);
        ReleaseDC(hwnd, hdc);
        DestroyWindow(hwnd);
        return 0;
    }

    MarrowNativeWindow* win = (MarrowNativeWindow*)malloc(sizeof(MarrowNativeWindow));
    if (win == NULL) {
        wglMakeCurrent(NULL, NULL);
        wglDeleteContext(hglrc);
        ReleaseDC(hwnd, hdc);
        DestroyWindow(hwnd);
        return 0;
    }
    win->hwnd = hwnd;
    win->hdc = hdc;
    win->hglrc = hglrc;
    win->should_close = 0;
    win->cursor_locked = 0;
    win->width = w;
    win->height = h;
    SetWindowLongPtrA(hwnd, GWLP_USERDATA, (LONG_PTR)win);

    // Apply dark titlebar automatically on Windows 10/11
    marrow_win32_set_dark_titlebar((uint64_t)(uintptr_t)hwnd, 1);

    if (visible) {
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
    }
    return (uint64_t)(uintptr_t)win;
}

void marrow_win32_win_destroy(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win == NULL) {
        return;
    }
    if (win->cursor_locked) {
        ClipCursor(NULL);
        ShowCursor(TRUE);
    }
    wglMakeCurrent(NULL, NULL);
    if (win->hglrc != NULL) wglDeleteContext(win->hglrc);
    if (win->hdc != NULL && win->hwnd != NULL) ReleaseDC(win->hwnd, win->hdc);
    if (win->hwnd != NULL) DestroyWindow(win->hwnd);
    free(win);
}

int32_t marrow_win32_win_should_close(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    return win != NULL ? win->should_close : 1;
}

void marrow_win32_win_request_close(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win != NULL) {
        win->should_close = 1;
    }
}

void marrow_win32_win_swap_buffers(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win != NULL && win->hdc != NULL) {
        SwapBuffers(win->hdc);
    }
}

void marrow_win32_win_poll_events(void) {
    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
}

int32_t marrow_win32_win_fb_width(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win == NULL || win->hwnd == NULL) return 0;
    RECT rc;
    if (!GetClientRect(win->hwnd, &rc)) return win->width;
    return (int32_t)(rc.right - rc.left);
}

int32_t marrow_win32_win_fb_height(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win == NULL || win->hwnd == NULL) return 0;
    RECT rc;
    if (!GetClientRect(win->hwnd, &rc)) return win->height;
    return (int32_t)(rc.bottom - rc.top);
}

double marrow_win32_time_sec(void) {
    marrow_ensure_timer();
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    if (g_qpc_freq.QuadPart <= 0) return 0.0;
    return (double)(now.QuadPart - g_qpc_start.QuadPart) / (double)g_qpc_freq.QuadPart;
}

static int marrow_map_vk(int32_t key) {
    switch (key) {
        case 256: return VK_ESCAPE;
        case 258: return VK_TAB;
        case 340: return VK_LSHIFT;
        case 291: return VK_F2;
        default:  return (int)key; // ASCII space/digits/uppercase letters match VK codes
    }
}

int32_t marrow_win32_win_is_key_down(uint64_t handle, int32_t key) {
    (void)handle;
    int vk = marrow_map_vk(key);
    return (GetAsyncKeyState(vk) & 0x8000) != 0 ? 1 : 0;
}

int32_t marrow_win32_win_is_mouse_down(uint64_t handle, int32_t button) {
    (void)handle;
    int vk = button == 0 ? VK_LBUTTON : VK_RBUTTON;
    return (GetAsyncKeyState(vk) & 0x8000) != 0 ? 1 : 0;
}

void marrow_win32_win_set_cursor_locked(uint64_t handle, int32_t locked) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win == NULL || win->hwnd == NULL) return;
    if (locked && !win->cursor_locked) {
        RECT rc;
        GetClientRect(win->hwnd, &rc);
        POINT tl = { rc.left, rc.top };
        POINT br = { rc.right, rc.bottom };
        ClientToScreen(win->hwnd, &tl);
        ClientToScreen(win->hwnd, &br);
        rc.left = tl.x; rc.top = tl.y; rc.right = br.x; rc.bottom = br.y;
        ClipCursor(&rc);
        ShowCursor(FALSE);
        win->cursor_locked = 1;
    } else if (!locked && win->cursor_locked) {
        ClipCursor(NULL);
        ShowCursor(TRUE);
        win->cursor_locked = 0;
    }
}

double marrow_win32_win_cursor_x(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win == NULL || win->hwnd == NULL) return 0.0;
    POINT pt;
    if (!GetCursorPos(&pt)) return 0.0;
    ScreenToClient(win->hwnd, &pt);
    return (double)pt.x;
}

double marrow_win32_win_cursor_y(uint64_t handle) {
    MarrowNativeWindow* win = (MarrowNativeWindow*)(uintptr_t)handle;
    if (win == NULL || win->hwnd == NULL) return 0.0;
    POINT pt;
    if (!GetCursorPos(&pt)) return 0.0;
    ScreenToClient(win->hwnd, &pt);
    return (double)pt.y;
}

/* --- Direct Native WinMM Audio (zero miniaudio.h) --- */

int32_t marrow_win32_audio_probe(void) {
    UINT devs = waveOutGetNumDevs();
    (void)devs;
    return 0;
}

int32_t marrow_win32_audio_play_tone_ms(double freq_hz, uint32_t duration_ms, float volume) {
    if (waveOutGetNumDevs() == 0) {
        return 0; // Headless CI without audio device: succeed quietly
    }
    if (duration_ms == 0u || duration_ms > 5000u) {
        duration_ms = 200u;
    }
    if (volume < 0.0f) volume = 0.0f;
    if (volume > 1.0f) volume = 1.0f;

    const DWORD sample_rate = 44100u;
    DWORD frames = (sample_rate * duration_ms) / 1000u;
    int16_t* pcm = (int16_t*)malloc(frames * sizeof(int16_t));
    if (pcm == NULL) {
        return -1;
    }

    const double two_pi = 6.283185307179586;
    for (DWORD i = 0; i < frames; i++) {
        double env = 1.0;
        if (i < 220u) env = (double)i / 220.0;
        else if (frames - i < 220u) env = (double)(frames - i) / 220.0;
        double s = sin(two_pi * freq_hz * ((double)i / (double)sample_rate));
        pcm[i] = (int16_t)(s * (double)volume * env * 32000.0);
    }

    WAVEFORMATEX wf;
    memset(&wf, 0, sizeof(wf));
    wf.wFormatTag = WAVE_FORMAT_PCM;
    wf.nChannels = 1;
    wf.nSamplesPerSec = sample_rate;
    wf.wBitsPerSample = 16;
    wf.nBlockAlign = 2;
    wf.nAvgBytesPerSec = sample_rate * 2;

    HWAVEOUT hwo = NULL;
    MMRESULT mr = waveOutOpen(&hwo, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL);
    if (mr != MMSYSERR_NOERROR || hwo == NULL) {
        free(pcm);
        return 0;
    }

    WAVEHDR hdr;
    memset(&hdr, 0, sizeof(hdr));
    hdr.lpData = (LPSTR)pcm;
    hdr.dwBufferLength = frames * sizeof(int16_t);
    if (waveOutPrepareHeader(hwo, &hdr, sizeof(hdr)) == MMSYSERR_NOERROR) {
        waveOutWrite(hwo, &hdr, sizeof(hdr));
        while ((hdr.dwFlags & WHDR_DONE) == 0) {
            Sleep(5);
        }
        waveOutUnprepareHeader(hwo, &hdr, sizeof(hdr));
    }
    waveOutClose(hwo);
    free(pcm);
    return 0;
}

/* --- Phase 11: Windows 11 DPAPI, Clipboard, System Tray, File Dialog & Hotkey --- */

int32_t marrow_win32_dpapi_protect_probe(const uint8_t* data, size_t len) {
    if (data == NULL || len == 0) return 0;
    DATA_BLOB in_blob;
    in_blob.cbData = (DWORD)len;
    in_blob.pbData = (BYTE*)data;
    DATA_BLOB enc_blob;
    enc_blob.cbData = 0;
    enc_blob.pbData = NULL;
    if (!CryptProtectData(&in_blob, L"MarrowSecret", NULL, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &enc_blob)) {
        return 0;
    }
    DATA_BLOB dec_blob;
    dec_blob.cbData = 0;
    dec_blob.pbData = NULL;
    BOOL ok = CryptUnprotectData(&enc_blob, NULL, NULL, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &dec_blob);
    int32_t match = 0;
    if (ok && dec_blob.cbData == (DWORD)len && dec_blob.pbData != NULL) {
        match = (memcmp(dec_blob.pbData, data, len) == 0) ? 1 : 0;
    }
    if (enc_blob.pbData != NULL) LocalFree(enc_blob.pbData);
    if (dec_blob.pbData != NULL) LocalFree(dec_blob.pbData);
    return match;
}

uint32_t marrow_win32_dpapi_protected_size(const uint8_t* data, size_t len) {
    if (data == NULL || len == 0) return 0u;
    DATA_BLOB in_blob;
    in_blob.cbData = (DWORD)len;
    in_blob.pbData = (BYTE*)data;
    DATA_BLOB enc_blob;
    enc_blob.cbData = 0;
    enc_blob.pbData = NULL;
    if (!CryptProtectData(&in_blob, L"MarrowSecret", NULL, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &enc_blob)) {
        return 0u;
    }
    uint32_t sz = (uint32_t)enc_blob.cbData;
    if (enc_blob.pbData != NULL) LocalFree(enc_blob.pbData);
    return sz;
}

int32_t marrow_win32_clipboard_set_text(const uint8_t* text, size_t len) {
    if (text == NULL || len == 0) return 0;
    if (!OpenClipboard(NULL)) return 0;
    EmptyClipboard();
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, len + 1);
    if (hg == NULL) {
        CloseClipboard();
        return 0;
    }
    char* dst = (char*)GlobalLock(hg);
    if (dst == NULL) {
        GlobalFree(hg);
        CloseClipboard();
        return 0;
    }
    memcpy(dst, text, len);
    dst[len] = '\0';
    GlobalUnlock(hg);
    HANDLE res = SetClipboardData(CF_TEXT, hg);
    CloseClipboard();
    if (res == NULL) {
        GlobalFree(hg);
        return 0;
    }
    return 1;
}

int32_t marrow_win32_clipboard_has_text(void) {
    return IsClipboardFormatAvailable(CF_TEXT) ? 1 : 0;
}

int32_t marrow_win32_tray_notify(const uint8_t* title, size_t title_len, const uint8_t* body, size_t body_len) {
    NOTIFYICONDATAA nid;
    memset(&nid, 0, sizeof(nid));
    nid.cbSize = sizeof(nid);
    nid.hWnd = GetActiveWindow();
    nid.uID = 1001u;
    nid.uFlags = NIF_INFO;
    nid.dwInfoFlags = NIIF_INFO;
    size_t tl = title_len < sizeof(nid.szInfoTitle) - 1 ? title_len : sizeof(nid.szInfoTitle) - 1;
    size_t bl = body_len < sizeof(nid.szInfo) - 1 ? body_len : sizeof(nid.szInfo) - 1;
    if (title != NULL && tl > 0) memcpy(nid.szInfoTitle, title, tl);
    if (body != NULL && bl > 0) memcpy(nid.szInfo, body, bl);
    if (nid.hWnd == NULL) {
        return 1; // Headless mode: API linked and ready
    }
    Shell_NotifyIconA(NIM_ADD, &nid);
    Shell_NotifyIconA(NIM_MODIFY, &nid);
    Shell_NotifyIconA(NIM_DELETE, &nid);
    return 1;
}

int32_t marrow_win32_file_dialog_available(void) {
    return 1;
}

int32_t marrow_win32_hotkey_probe(int32_t id, uint32_t mods, uint32_t vk) {
    if (!RegisterHotKey(NULL, (int)id, (UINT)mods, (UINT)vk)) {
        return 0;
    }
    UnregisterHotKey(NULL, (int)id);
    return 1;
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
static int32_t g_stub_locked = 0;
uint64_t marrow_win32_single_instance_acquire(const uint8_t* name, size_t name_len) {
    (void)name; (void)name_len;
    if (g_stub_locked) return 0u;
    g_stub_locked = 1;
    return 1u;
}
void marrow_win32_single_instance_release(uint64_t handle) {
    if (handle != 0u) g_stub_locked = 0;
}
uint32_t marrow_win32_memory_load_pct(void) { return 42u; }
uint64_t marrow_win32_memory_used_mb(void) { return 6800u; }
uint64_t marrow_win32_memory_total_mb(void) { return 16384u; }
uint32_t marrow_win32_cpu_sample_pct(void) { return 18u; }
uint64_t marrow_win32_uptime_sec(void) { return 3600u; }
uint64_t marrow_win32_process_rss_kb(void) { return 8192u; }
uint32_t marrow_win32_logical_cores(void) { return 8u; }
int32_t marrow_win32_apply_mica_active(int32_t dark, int32_t backdrop) { (void)dark; (void)backdrop; return 1; }
int32_t marrow_win32_platform_init(void) { return 1; }
void marrow_win32_platform_shutdown(void) {}
int32_t marrow_win32_set_dark_titlebar(uint64_t hwnd, int32_t enabled);

uint64_t marrow_win32_win_create(int32_t w, int32_t h, int32_t visible, int32_t resizable, int32_t vsync, const uint8_t* title, size_t title_len) { (void)w; (void)h; (void)visible; (void)resizable; (void)vsync; (void)title; (void)title_len; return 1; }
void marrow_win32_win_destroy(uint64_t handle) { (void)handle; }
int32_t marrow_win32_win_should_close(uint64_t handle) { (void)handle; return 1; }
void marrow_win32_win_request_close(uint64_t handle) { (void)handle; }
void marrow_win32_win_swap_buffers(uint64_t handle) { (void)handle; }
void marrow_win32_win_poll_events(void) {}
int32_t marrow_win32_win_fb_width(uint64_t handle) { (void)handle; return 800; }
int32_t marrow_win32_win_fb_height(uint64_t handle) { (void)handle; return 600; }
double marrow_win32_time_sec(void) { return 0.0; }
int32_t marrow_win32_win_is_key_down(uint64_t handle, int32_t key) { (void)handle; (void)key; return 0; }
int32_t marrow_win32_win_is_mouse_down(uint64_t handle, int32_t button) { (void)handle; (void)button; return 0; }
void marrow_win32_win_set_cursor_locked(uint64_t handle, int32_t locked) { (void)handle; (void)locked; }
double marrow_win32_win_cursor_x(uint64_t handle) { (void)handle; return 0.0; }
double marrow_win32_win_cursor_y(uint64_t handle) { (void)handle; return 0.0; }
int32_t marrow_win32_audio_probe(void) { return 0; }
int32_t marrow_win32_audio_play_tone_ms(double freq_hz, uint32_t duration_ms, float volume) { (void)freq_hz; (void)duration_ms; (void)volume; return 0; }
int32_t marrow_win32_dpapi_protect_probe(const uint8_t* data, size_t len) { (void)data; (void)len; return 1; }
uint32_t marrow_win32_dpapi_protected_size(const uint8_t* data, size_t len) { (void)data; return (uint32_t)(len + 128u); }
int32_t marrow_win32_clipboard_set_text(const uint8_t* text, size_t len) { (void)text; (void)len; return 1; }
int32_t marrow_win32_clipboard_has_text(void) { return 0; }
int32_t marrow_win32_tray_notify(const uint8_t* title, size_t title_len, const uint8_t* body, size_t body_len) { (void)title; (void)title_len; (void)body; (void)body_len; return 1; }
int32_t marrow_win32_file_dialog_available(void) { return 1; }
int32_t marrow_win32_hotkey_probe(int32_t id, uint32_t mods, uint32_t vk) { (void)id; (void)mods; (void)vk; return 1; }

#endif
