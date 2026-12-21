#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#define COBJMACROS
#include <windows.h>
#include <initguid.h>
#include <dxgi.h>
#include <stdio.h>
#include <stdint.h>

typedef struct {
    HDC hDc;
    UINT hAdapter;
    LUID luid;
    UINT source;
} AdapterFromHdc;

typedef struct {
    WCHAR name[32];
    UINT hAdapter;
    LUID luid;
    UINT source;
} AdapterFromName;

typedef struct {
    LUID luid;
    UINT hAdapter;
} AdapterFromLuid;

static LUID g_chosen_adapter;
static LONG(WINAPI *real_adapter_from_luid)(AdapterFromLuid *);

static LONG WINAPI hook_adapter_from_hdc(AdapterFromHdc *request) {
    AdapterFromLuid luid_request = {g_chosen_adapter, 0};
    LONG value = real_adapter_from_luid(&luid_request);
    request->hAdapter = luid_request.hAdapter;
    request->luid = g_chosen_adapter;
    request->source = 0;
    return value;
}

static LONG WINAPI hook_adapter_from_name(AdapterFromName *request) {
    AdapterFromLuid luid_request = {g_chosen_adapter, 0};
    LONG value = real_adapter_from_luid(&luid_request);
    request->hAdapter = luid_request.hAdapter;
    request->luid = g_chosen_adapter;
    request->source = 0;
    return value;
}

static void replace_windows_function(const char *library_name, const char *function_name, void *replacement) {
    HMODULE module = GetModuleHandleA(library_name);
    uint8_t *bytes = module ? (uint8_t *)(void *)GetProcAddress(module, function_name) : NULL;
    DWORD old_protection;
    if (!bytes) {
        return;
    }
    uint8_t j[12] = {0x48, 0xB8};
    memcpy(j + 2, &replacement, 8);
    j[10] = 0xFF;
    j[11] = 0xE0;
    VirtualProtect(bytes, 12, PAGE_EXECUTE_READWRITE, &old_protection);
    memcpy(bytes, j, 12);
    VirtualProtect(bytes, 12, old_protection, &old_protection);
    FlushInstructionCache(GetCurrentProcess(), bytes, 12);
}

void choose_graphics_card(void) {
    const char *want = getenv("ROBLOX_GRAPHICS_CARD");
    if (!want) {
        return;
    }
    IDXGIFactory1 *factory = NULL;
    HMODULE module = LoadLibraryA("dxgi.dll");
    HRESULT(WINAPI * create_factory)(REFIID, void **) = (void *)GetProcAddress(module, "CreateDXGIFactory1");
    if (!create_factory || FAILED(create_factory(&IID_IDXGIFactory1, (void **)&factory))) {
        return;
    }
    IDXGIAdapter1 *adapter;
    for (UINT i = 0; IDXGIFactory1_EnumAdapters1(factory, i, &adapter) == S_OK; i++) {
        DXGI_ADAPTER_DESC1 description;
        char text[128];
        IDXGIAdapter1_GetDesc1(adapter, &description);
        WideCharToMultiByte(CP_UTF8, 0, description.Description, -1, text, sizeof text, 0, 0);
        IDXGIAdapter1_Release(adapter);
        if (!strstr(text, want)) {
            continue;
        }
        g_chosen_adapter = description.AdapterLuid;
        HMODULE graphics_library = LoadLibraryA("gdi32.dll");
        real_adapter_from_luid = (void *)GetProcAddress(graphics_library, "D3DKMTOpenAdapterFromLuid");
        replace_windows_function("gdi32.dll", "D3DKMTOpenAdapterFromHdc", hook_adapter_from_hdc);
        replace_windows_function("gdi32.dll", "D3DKMTOpenAdapterFromGdiDisplayName", hook_adapter_from_name);
        replace_windows_function("win32u.dll", "NtGdiDdDDIOpenAdapterFromHdc", hook_adapter_from_hdc);
        replace_windows_function("win32u.dll", "NtGdiDdDDIOpenAdapterFromGdiDisplayName", hook_adapter_from_name);
        fprintf(stderr, "gpu: OpenGL is sent to %s\n", text);
        break;
    }
    IDXGIFactory1_Release(factory);
}

unsigned gpu_memory_mb(void) {
    unsigned best = 0;
    IDXGIFactory1 *factory = NULL;
    HMODULE module = LoadLibraryA("dxgi.dll");
    HRESULT(WINAPI * create_factory)(REFIID, void **) =
        module ? (void *)GetProcAddress(module, "CreateDXGIFactory1") : NULL;
    if (!create_factory || FAILED(create_factory(&IID_IDXGIFactory1, (void **)&factory))) {
        return 0;
    }
    IDXGIAdapter1 *adapter;
    const char *only = getenv("ROBLOX_GRAPHICS_CARD");
    for (UINT i = 0; IDXGIFactory1_EnumAdapters1(factory, i, &adapter) == S_OK; i++) {
        DXGI_ADAPTER_DESC1 description;
        char text[128];
        IDXGIAdapter1_GetDesc1(adapter, &description);
        WideCharToMultiByte(CP_UTF8, 0, description.Description, -1, text, sizeof text, 0, 0);
        unsigned megabytes = (unsigned)(description.DedicatedVideoMemory >> 20);
        IDXGIAdapter1_Release(adapter);
        if (!(description.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) && (!only || strstr(text, only)) && megabytes > best) {
            best = megabytes;
        }
    }
    IDXGIFactory1_Release(factory);
    return best;
}
