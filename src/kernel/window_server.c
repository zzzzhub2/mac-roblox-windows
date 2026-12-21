#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00

#include "message_reply.h"
#include "functions.h"
#include "mac_libraries.h"

static uint32_t g_server_port, g_connection_port;
uint32_t g_event_port;
#define CONN_ID 0x10001

static const char *find_calling_function(uint64_t rbp, char *out, size_t size) {
    char text[256];
    out[0] = 0;
    for (int i = 0; i < 7 && rbp && !(rbp & 7) && vm_is_mapped(rbp); i++) {
        uint64_t result = ((uint64_t *)rbp)[1], caller_frame = ((uint64_t *)rbp)[0];
        MacImage *image = result ? find_image_at((void *)result) : NULL;
        if (image && !strstr(image->path, "libsystem_kernel")) {
            describe_address(result, text, sizeof text);
            char *cursor = strstr(text, " [");
            if (cursor) {
                *cursor = 0;
            }
            size_t length = strlen(out);
            snprintf(out + length, size - length, "%s%s", length ? " < " : "", text);
        }
        if (caller_frame <= rbp) {
            break;
        }
        rbp = caller_frame;
    }
    return out;
}

void answer_window_server_call(uint32_t port, int id, const uint8_t *request_bytes, uint32_t size, RpcReply *reply,
                               uint64_t rbp) {
    (void)port;
    char callers[700];
    if (id == 32000) {
        g_event_port = REQUEST_U32(28);
        if (!g_connection_port) {
            g_connection_port = mach_new_winserver_port();
        }
        reply->size = 0;
        reply->is_complex = 1;
        reply_u32(reply, 2);
        static uint32_t shmem;
        if (!shmem) {
            shmem = mach_new_memory_entry(0, 0x10000);
        }
        uint32_t ports[2] = {g_connection_port, shmem};
        for (int i = 0; i < 2; i++) {
            reply_u32(reply, ports[i]);
            reply_u32(reply, 0);
            reply_u32(reply, 17u << 16);
            mach_add_send(ports[i]);
        }
        reply_ndr(reply);
        reply_u32(reply, CONN_ID);
        LOG_INFO("windowserver: client connected, event port %#x", g_event_port);
        return;
    }
    if (id == 32003) {
        reply_result(reply, 0);
        reply_u32(reply, 0);
        return;
    }
    if (id == 30263) {
        static volatile LONG next = 100;
        uint32_t window_id = (uint32_t)InterlockedIncrement(&next);
        uint32_t memory_port = mach_new_memory_entry(0, 0x10000);
        reply->size = 0;
        reply->is_complex = 1;
        reply_u32(reply, 1);
        reply_u32(reply, memory_port);
        reply_u32(reply, 0);
        reply_u32(reply, 17u << 16);
        mach_add_send(memory_port);
        reply_ndr(reply);
        reply_u32(reply, window_id);
        reply_u32(reply, CONN_ID);
        reply_u32(reply, 0x30007);
        reply_u32(reply, 0);
        reply_u32(reply, 0);
        LOG_INFO("windowserver: window %u created (type %u)", window_id, REQUEST_U32(52));
        return;
    }
    static uint8_t seen[4096];
    if (!seen[id & 4095]++ || g_log_level >= LEVEL_TRACE) {
        LOG_INFO("windowserver: request %d (%u bytes) from %s", id, size,
                 find_calling_function(rbp, callers, sizeof callers));
    }
    reply_result(reply, 0);
}

static MAC uint32_t hook_server_port(void) {
    install_objc_hooks();
    if (!g_server_port) {
        g_server_port = mach_new_winserver_port();
    }
    return g_server_port;
}

typedef struct {
    double x, y, w, h;
} CGRect;

#define DISPLAY_ID 1u
static int g_display_width = 1920, g_display_height = 1080, g_display_hz = 60;

static void read_display_mode(void) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    g_display_width = GetSystemMetrics(SM_CXSCREEN);
    g_display_height = GetSystemMetrics(SM_CYSCREEN);
    DEVMODEW display_mode = {.dmSize = sizeof display_mode};
    if (EnumDisplaySettingsW(NULL, ENUM_CURRENT_SETTINGS, &display_mode) && display_mode.dmDisplayFrequency > 1) {
        g_display_hz = (int)display_mode.dmDisplayFrequency;
    }
    LOG_INFO("windowserver: display %dx%d at %d Hz", g_display_width, g_display_height, g_display_hz);
}

static MAC uint32_t hook_main_display_id(void) {
    return DISPLAY_ID;
}

static MAC uint32_t hook_number_of_displays(void) {
    return 1;
}

static MAC int hook_display_list(uint32_t max, uint32_t *displays, uint32_t *count) {
    if (displays && max) {
        displays[0] = DISPLAY_ID;
    }
    if (count) {
        *count = 1;
    }
    return 0;
}

static MAC int hook_get_display_bounds(uint32_t id, CGRect *rect) {
    (void)id;
    *rect = (CGRect){0, 0, g_display_width, g_display_height};
    return 0;
}

static MAC CGRect *hook_display_bounds(CGRect *out, uint32_t id) {
    (void)id;
    *out = (CGRect){0, 0, g_display_width, g_display_height};
    return out;
}

static MAC int hook_display_status_query(uint32_t id, uint32_t what) {
    if (id != DISPLAY_ID) {
        return 0;
    }
    switch (what) {
        case 0x0:
        case 0x2:
        case 0x3:
        case 0x10:
        case 0x12:
            return 1;
        case 0x8:
            return DISPLAY_ID;
    }
    return 0;
}

static MAC int hook_get_displays_with_rect(const CGRect *rect, uint32_t max, uint32_t *displays, uint32_t *count) {
    int is_inside =
        rect->x < g_display_width && rect->y < g_display_height && rect->x + rect->w > 0 && rect->y + rect->h > 0;
    if (is_inside && displays && max) {
        displays[0] = DISPLAY_ID;
    }
    if (count) {
        *count = (uint32_t)is_inside;
    }
    return 0;
}

static MAC int hook_get_current_display_mode(uint32_t id, int *mode) {
    (void)id;
    *mode = 1;
    return 0;
}

static MAC int hook_get_number_of_display_modes(uint32_t id, int *count_out) {
    (void)id;
    *count_out = 1;
    return 0;
}

static MAC int hook_get_display_mode_description(uint32_t id, int index, uint8_t *bytes, uint32_t length) {
    (void)id;
    (void)index;
    uint8_t data_bytes[0xD4] = {0};
    uint32_t *words = (uint32_t *)data_bytes;
    words[0] = 1;
    words[1] = 7;
    words[2] = (uint32_t)g_display_width;
    words[3] = (uint32_t)g_display_height;
    words[4] = 8;
    uint16_t refresh_rate = (uint16_t)g_display_hz;
    memcpy(data_bytes + 190, &refresh_rate, 2);
    float density = 1.0f;
    memcpy(data_bytes + 0xD0, &density, 4);
    memcpy(bytes, data_bytes, length < sizeof data_bytes ? length : sizeof data_bytes);
    return 0;
}

static MAC int hook_return_ok(void) {
    return 0;
}

static CGRect g_surface_bounds[256];
static uint64_t g_surface_color_spaces[256];

static MAC int hook_set_surface_color_space(uint32_t connection_id, uint32_t window_id, uint32_t surface_id,
                                            uint64_t color_space) {
    (void)connection_id;
    (void)window_id;
    static uint64_t retain;
    if (!retain) {
        retain = find_mac_function("/System/Library/Frameworks/CoreFoundation.framework/Versions/A/CoreFoundation",
                                   "_CFRetain");
    }
    if (color_space) {
        ((MacFunction1)retain)(color_space);
    }
    g_surface_color_spaces[surface_id & 255] = color_space;
    return 0;
}

static MAC int hook_copy_surface_color_space(uint32_t connection_id, uint32_t window_id, uint32_t surface_id,
                                             uint64_t *color_space_out) {
    static uint64_t srgb;
    if (!srgb) {
        srgb = ((MacFunction0)find_mac_function(
            "/System/Library/Frameworks/CoreGraphics.framework/Versions/A/CoreGraphics",
            "_CGColorSpaceCreateDeviceRGB"))();
    }
    uint64_t color_space = g_surface_color_spaces[surface_id & 255] ? g_surface_color_spaces[surface_id & 255] : srgb;
    hook_set_surface_color_space(connection_id, window_id, surface_id, color_space);
    *color_space_out = color_space;
    return 0;
}

static MAC int hook_get_surface_opacity(uint32_t connection_id, uint32_t window_id, uint32_t surface_id,
                                        uint8_t *bytes) {
    (void)connection_id;
    (void)window_id;
    (void)surface_id;
    *bytes = 1;
    return 0;
}

static MAC int hook_get_surface_resolution(uint32_t connection_id, uint32_t window_id, uint32_t surface_id,
                                           double *resolution_out) {
    (void)connection_id;
    (void)window_id;
    (void)surface_id;
    *resolution_out = 1.0;
    return 0;
}

static MAC int hook_set_surface_bounds(uint32_t connection_id, uint32_t window_id, uint32_t surface_id, CGRect rect) {
    (void)connection_id;
    (void)window_id;
    g_surface_bounds[surface_id & 255] = rect;
    return 0;
}

static MAC int hook_get_surface_bounds(uint32_t connection_id, uint32_t window_id, uint32_t surface_id, CGRect *rect) {
    (void)connection_id;
    (void)window_id;
    *rect = g_surface_bounds[surface_id & 255];
    return 0;
}

static const char *const g_surface_ops[] = {
    "_SLSBindSurface",
    "_SLSFlushSurface",
    "_SLSFlushSurfaceWithOptions",
    "_SLSFlushSurfaceWithOptionsAndIndex",
    "_SLSOrderSurface",
    "_SLSRemoveAllSurfaces",
    "_SLSRemoveSurface",
    "_SLSSetSurfaceBackgroundBlur",
    "_SLSSetSurfaceLayerBackingOptions",
    "_SLSSetSurfaceListAlpha",
    "_SLSSetSurfaceOpacity",
    "_SLSSetSurfaceProperty",
    "_SLSSetSurfaceProxiesForNextFlush",
    "_SLSSetSurfaceResolution",
    "_SLSSetSurfaceShape",
    "_SLSSetSurfaceVersionedProxiesForNextFlush",
};

void install_window_server_hooks(void) {
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSSetSurfaceColorSpace", hook_set_surface_color_space);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSCopySurfaceColorSpace", hook_copy_surface_color_space);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetSurfaceOpacity", hook_get_surface_opacity);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetSurfaceResolution", hook_get_surface_resolution);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSSetSurfaceBounds", hook_set_surface_bounds);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetSurfaceBounds", hook_get_surface_bounds);
    for (size_t i = 0; i < sizeof g_surface_ops / sizeof *g_surface_ops; i++) {
        replace_mac_function(LIBRARY_SKY_LIGHT, g_surface_ops[i], hook_return_ok);
    }
    read_display_mode();
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSMainDisplayID", hook_main_display_id);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLMainDisplayID", hook_main_display_id);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetNumberOfDisplays", hook_number_of_displays);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetOnlineDisplayList", hook_display_list);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetActiveDisplayList", hook_display_list);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetDisplayBounds", hook_get_display_bounds);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLDisplayBounds", hook_display_bounds);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSDisplayStatusQuery", hook_display_status_query);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetDisplaysWithRect", hook_get_displays_with_rect);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetCurrentDisplayMode", hook_get_current_display_mode);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetNumberOfDisplayModes", hook_get_number_of_display_modes);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetDisplayModeDescriptionOfLength", hook_get_display_mode_description);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSServerPort", hook_server_port);
}
