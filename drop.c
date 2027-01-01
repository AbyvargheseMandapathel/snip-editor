// Accepts files dragged from Explorer onto the Snip window.
//
// The UI toolkit has no file-drop event, so this hooks the window Snip already owns. A helper
// thread waits for the window to exist, marks it as accepting drops and puts its own window
// procedure in front. Dropped paths (UTF-8, one per line) wait in a buffer until the app asks for
// them with snip_drop_take. Windows only.
#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <psapi.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define QUEUE_CAP 65536

static CRITICAL_SECTION g_lock;
static volatile LONG g_started = 0;
static char g_queue[QUEUE_CAP];
static size_t g_queue_len = 0;
static HWND g_hwnd = NULL;
static WNDPROC g_old_proc = NULL;

static BOOL CALLBACK find_window(HWND h, LPARAM out) {
    DWORD pid = 0;
    wchar_t title[16];
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER) != NULL) return TRUE;
    if (GetWindowTextW(h, title, 16) < 4) return TRUE;
    if (title[0] == L'S' && title[1] == L'n' && title[2] == L'i' && title[3] == L'p') {
        *(HWND *)out = h;
        return FALSE;
    }
    return TRUE;
}

static void queue_path(const wchar_t *w) {
    char utf8[4096];
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, utf8, (int)sizeof(utf8), NULL, NULL);
    if (n <= 1) return;
    n -= 1; // without the terminating NUL
    EnterCriticalSection(&g_lock);
    if (g_queue_len + (size_t)n + 1 <= QUEUE_CAP) {
        memcpy(g_queue + g_queue_len, utf8, (size_t)n);
        g_queue_len += (size_t)n;
        g_queue[g_queue_len++] = '\n';
    }
    LeaveCriticalSection(&g_lock);
}

static LRESULT CALLBACK drop_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_DROPFILES) {
        HDROP drop = (HDROP)wp;
        POINT pt = {1, 1};
        UINT count = DragQueryFileW(drop, 0xFFFFFFFF, NULL, 0);
        for (UINT i = 0; i < count; i++) {
            wchar_t path[2048];
            if (DragQueryFileW(drop, i, path, 2048) > 0) queue_path(path);
        }
        DragQueryPoint(drop, &pt);
        DragFinish(drop);
        // The toolkit only runs the app's timers after its first input event. A mouse move at the
        // drop point is that event, so a drop before any other input still gets picked up.
        PostMessageW(h, WM_MOUSEMOVE, 0, MAKELPARAM((WORD)pt.x, (WORD)pt.y));
        return 0;
    }
    return CallWindowProcW(g_old_proc, h, msg, wp, lp);
}

static DWORD WINAPI hook_thread(LPVOID unused) {
    (void)unused;
    for (int i = 0; i < 600; i++) { // up to one minute for the window to appear
        HWND h = NULL;
        EnumWindows(find_window, (LPARAM)&h);
        if (h) {
            g_old_proc = (WNDPROC)SetWindowLongPtrW(h, GWLP_WNDPROC, (LONG_PTR)drop_proc);
            g_hwnd = h;
            DragAcceptFiles(h, TRUE);
            // Let drops through when Snip runs elevated and Explorer does not.
            ChangeWindowMessageFilterEx(h, WM_DROPFILES, MSGFLT_ALLOW, NULL);
            ChangeWindowMessageFilterEx(h, 0x0049 /* WM_COPYGLOBALDATA */, MSGFLT_ALLOW, NULL);
            return 0;
        }
        Sleep(100);
    }
    return 1;
}

// Starts waiting for the window. Safe to call more than once. Returns 1 the first time.
int32_t snip_drop_install(void) {
    if (InterlockedCompareExchange(&g_started, 1, 0) != 0) return 0;
    InitializeCriticalSection(&g_lock);
    HANDLE t = CreateThread(NULL, 0, hook_thread, NULL, 0, NULL);
    if (t) CloseHandle(t);
    return t ? 1 : -1;
}

// Copies whole waiting lines into buf (at most len bytes) and removes them. Returns the byte count.
size_t snip_drop_take(uint8_t *buf, size_t len) {
    size_t take = 0;
    if (!g_started) return 0;
    EnterCriticalSection(&g_lock);
    size_t i = 0;
    while (i < g_queue_len) {
        size_t j = i;
        while (j < g_queue_len && g_queue[j] != '\n') j++;
        if (j >= g_queue_len) break;
        if (j + 1 > len) break;
        take = j + 1;
        i = j + 1;
    }
    if (take > 0) {
        memcpy(buf, g_queue, take);
        memmove(g_queue, g_queue + take, g_queue_len - take);
        g_queue_len -= take;
    }
    LeaveCriticalSection(&g_lock);
    return take;
}

// Memory this program holds in RAM right now (its working set), in bytes.
uint64_t snip_mem_bytes(void) {
    PROCESS_MEMORY_COUNTERS pmc;
    if (!GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) return 0;
    return (uint64_t)pmc.WorkingSetSize;
}
