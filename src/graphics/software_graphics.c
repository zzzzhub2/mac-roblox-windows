#include "app.h"
#include "functions.h"
#include <GL/gl.h>
#include <GL/glext.h>
#include <GL/wglext.h>

#define SOFTWARE_GRAPHICS_RESOURCE 106
#define SWITCH_NAME "ROBLOX_SOFTWARE_GRAPHICS"
#define GRAPHICS_CHECK_WAIT_MS 20000

typedef struct {
    uint32_t opengl_size;
    uint32_t driver_size;
} PackedDrivers;

typedef struct {
    int is_usable;
    char card_name[256];
} GraphicsCheck;

static GraphicsCheck g_check = {.is_usable = 1};
static HANDLE g_check_thread;

static void get_driver_path(char *path, size_t size, const char *name) {
    char local_app_data[MAX_PATH];
    GetEnvironmentVariableA("LOCALAPPDATA", local_app_data, sizeof local_app_data);
    snprintf(path, size, "%s\\MacRoblox\\software_graphics\\%s", local_app_data, name);
}

static int can_create_mac_context(HDC device_context) {
    static const int format_attributes[] = {WGL_DRAW_TO_WINDOW_ARB,
                                            1,
                                            WGL_SUPPORT_OPENGL_ARB,
                                            1,
                                            WGL_DOUBLE_BUFFER_ARB,
                                            1,
                                            WGL_ACCELERATION_ARB,
                                            WGL_FULL_ACCELERATION_ARB,
                                            WGL_PIXEL_TYPE_ARB,
                                            WGL_TYPE_RGBA_ARB,
                                            WGL_COLOR_BITS_ARB,
                                            32,
                                            WGL_ALPHA_BITS_ARB,
                                            8,
                                            WGL_DEPTH_BITS_ARB,
                                            24,
                                            WGL_STENCIL_BITS_ARB,
                                            8,
                                            0};
    static const int context_attributes[] = {
        WGL_CONTEXT_MAJOR_VERSION_ARB,    4, WGL_CONTEXT_MINOR_VERSION_ARB, 1, WGL_CONTEXT_PROFILE_MASK_ARB,
        WGL_CONTEXT_CORE_PROFILE_BIT_ARB, 0};
    PFNWGLCHOOSEPIXELFORMATARBPROC choose_format = (void *)wglGetProcAddress("wglChoosePixelFormatARB");
    PFNWGLCREATECONTEXTATTRIBSARBPROC create_context = (void *)wglGetProcAddress("wglCreateContextAttribsARB");
    int format;
    UINT format_count = 0;
    if (!choose_format || !create_context ||
        !choose_format(device_context, format_attributes, NULL, 1, &format, &format_count) || !format_count) {
        return 0;
    }
    HGLRC context = create_context(device_context, NULL, context_attributes);
    if (!context) {
        return 0;
    }
    wglDeleteContext(context);
    return 1;
}

static DWORD WINAPI check_graphics_thread(LPVOID context) {
    (void)context;
    PIXELFORMATDESCRIPTOR format = {sizeof format, 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER,
                                    PFD_TYPE_RGBA, 32};
    format.cAlphaBits = 8;
    format.cDepthBits = 24;
    format.cStencilBits = 8;
    HWND window = CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 8, 8, 0, 0, 0, 0);
    HDC device_context = GetDC(window);
    SetPixelFormat(device_context, ChoosePixelFormat(device_context, &format), &format);
    HGLRC basic_context = wglCreateContext(device_context);
    if (getenv("ROBLOX_TEST_NO_GRAPHICS")) {
        g_check.is_usable = 0;
    } else if (basic_context && wglMakeCurrent(device_context, basic_context)) {
        const char *name = (const char *)glGetString(GL_RENDERER);
        snprintf(g_check.card_name, sizeof g_check.card_name, "%s", name ? name : "unknown");
        g_check.is_usable = can_create_mac_context(device_context);
        wglMakeCurrent(NULL, NULL);
    } else {
        g_check.is_usable = 0;
    }
    if (basic_context) {
        wglDeleteContext(basic_context);
    }
    ReleaseDC(window, device_context);
    DestroyWindow(window);
    return 0;
}

void start_graphics_check(void) {
    if (!getenv(SWITCH_NAME)) {
        g_check_thread = CreateThread(NULL, 0, check_graphics_thread, NULL, 0, NULL);
    }
}

static int needs_software_graphics(void) {
    if (g_check_thread) {
        int is_finished = WaitForSingleObject(g_check_thread, GRAPHICS_CHECK_WAIT_MS) == WAIT_OBJECT_0;
        CloseHandle(g_check_thread);
        g_check_thread = NULL;
        return is_finished && !g_check.is_usable;
    }
    return getenv(SWITCH_NAME) != NULL;
}

static uint64_t get_file_size(const char *path) {
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &data)) {
        return 0;
    }
    return (uint64_t)data.nFileSizeHigh << 32 | data.nFileSizeLow;
}

static int write_driver_file(const char *path, const uint8_t *data, uint32_t size) {
    DWORD bytes_written = 0;
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    if (file == INVALID_HANDLE_VALUE) {
        return 0;
    }
    int is_good = WriteFile(file, data, size, &bytes_written, NULL) && bytes_written == size;
    CloseHandle(file);
    return is_good;
}

static int unpack_drivers(void) {
    char opengl_path[MAX_PATH * 2], driver_path[MAX_PATH * 2];
    HRSRC resource = FindResourceA(NULL, MAKEINTRESOURCEA(SOFTWARE_GRAPHICS_RESOURCE), (LPCSTR)RT_RCDATA);
    if (!resource) {
        return 0;
    }
    const PackedDrivers *header = LockResource(LoadResource(NULL, resource));
    get_driver_path(opengl_path, sizeof opengl_path, "opengl32.dll");
    get_driver_path(driver_path, sizeof driver_path, "libgallium_wgl.dll");
    if (get_file_size(opengl_path) == header->opengl_size && get_file_size(driver_path) == header->driver_size) {
        return 1;
    }
    size_t packed_size = SizeofResource(NULL, resource) - sizeof *header;
    size_t size = (size_t)header->opengl_size + header->driver_size;
    uint8_t *data = malloc(size);
    create_folders(opengl_path);
    int is_good = data && decompress_chunk(header + 1, packed_size, data, size) &&
                  write_driver_file(driver_path, data + header->opengl_size, header->driver_size) &&
                  write_driver_file(opengl_path, data, header->opengl_size);
    free(data);
    return is_good;
}

static int does_player_accept_slow_mode(void) {
    static const wchar_t *const buttons[] = {L"Start anyway", L"Close"};
    char marker_path[MAX_PATH * 2];
    wchar_t text[700];
    get_driver_path(marker_path, sizeof marker_path, "accepted.txt");
    if (is_background_test() || file_exists(marker_path)) {
        return 1;
    }
    swprintf(text, 700,
             L"The graphics card here (%hs) does not offer the OpenGL version Roblox needs, so the processor has to "
             L"draw the picture. The menus work, but games can be very slow.\n\nOn a normal PC, updating the graphics "
             L"driver usually fixes this. In a virtual machine this is as good as it gets.",
             g_check.card_name);
    if (ask_player(L"Roblox will run in slow mode", text, 2, buttons)) {
        return 0;
    }
    write_driver_file(marker_path, (const uint8_t *)"1", 1);
    return 1;
}

int prepare_graphics(void) {
    if (!needs_software_graphics()) {
        SetEnvironmentVariableA(SWITCH_NAME, NULL);
        return 1;
    }
    set_status(L"Preparing slow mode (drawing with the processor)...", 0);
    if (!unpack_drivers()) {
        static const wchar_t *const buttons[] = {L"Close"};
        ask_player(L"This graphics card cannot run Roblox",
                   L"It does not offer OpenGL 4.1, and the files for drawing with the processor could not be set "
                   L"up. The disk may be full.",
                   1, buttons);
        return 0;
    }
    if (!does_player_accept_slow_mode()) {
        return 0;
    }
    SetEnvironmentVariableA(SWITCH_NAME, "1");
    SetEnvironmentVariableA("ROBLOX_NO_TEXTURE_FILTER", "1");
    SetEnvironmentVariableA("GALLIUM_DRIVER", "llvmpipe");
    return 1;
}

int is_software_graphics(void) {
    return getenv(SWITCH_NAME) != NULL;
}

void load_software_graphics(void) {
    char path[MAX_PATH * 2];
    if (!is_software_graphics()) {
        return;
    }
    SetEnvironmentVariableA("GALLIUM_DRIVER", "llvmpipe");
    get_driver_path(path, sizeof path, "opengl32.dll");
    if (!LoadLibraryExA(path, NULL, LOAD_WITH_ALTERED_SEARCH_PATH)) {
        stop_with_error("The files for drawing with the processor could not be loaded (error %lu).", GetLastError());
    }
    LOG_INFO("gl: drawing with the processor");
}
