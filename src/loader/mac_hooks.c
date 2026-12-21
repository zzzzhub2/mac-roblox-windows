#include "kernel.h"
#include "functions.h"
#include "mac_libraries.h"

uint64_t find_mac_function(const char *image, const char *symbol) {
    MacImage *other_image = cache_image_by_path(image);
    if (!other_image) {
        LOG_WARNING("mac_sym: no image %s", image);
        return 0;
    }
    uint64_t value = find_symbol(other_image, symbol, 0, NULL);
    if (!value) {
        LOG_WARNING("mac_sym: no symbol %s in %s", symbol, image);
    }
    return value;
}

static struct {
    uint8_t *p;
    int used;
} g_trampoline_pool[32];

static int g_pool_count;

uint8_t *allocate_trampoline(uint64_t near_address) {
    for (int i = 0; i < g_pool_count; i++) {
        int64_t distance = (int64_t)((uint64_t)g_trampoline_pool[i].p - near_address);
        if (distance > -0x70000000ll && distance < 0x70000000ll && g_trampoline_pool[i].used < 0x10000 - 16) {
            g_trampoline_pool[i].used += 16;
            return g_trampoline_pool[i].p + g_trampoline_pool[i].used - 16;
        }
    }
    for (uint64_t offset = 0x10000; offset < 0x70000000ull; offset += 0x100000) {
        for (int direction = -1; direction <= 1; direction += 2) {
            uint64_t want = (near_address + (uint64_t)(direction * (int64_t)offset)) & ~0xFFFFull;
            uint8_t *bytes = VirtualAlloc((void *)want, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
            if (bytes) {
                g_trampoline_pool[g_pool_count].p = bytes;
                g_trampoline_pool[g_pool_count++].used = 16;
                return bytes;
            }
        }
    }
    stop_with_error("no room for hook trampolines near %#llx", (unsigned long long)near_address);
}

void replace_mac_function(const char *image, const char *symbol, void *replacement) {
    uint8_t *bytes = (uint8_t *)find_mac_function(image, symbol);
    if (!bytes) {
        return;
    }
    uint8_t *cursor = allocate_trampoline((uint64_t)bytes);
    static const uint8_t jump_code[6] = {0xFF, 0x25, 0, 0, 0, 0};
    memcpy(cursor, jump_code, 6);
    memcpy(cursor + 6, &replacement, 8);
    int32_t relative = (int32_t)(cursor - (bytes + 5));
    bytes[0] = 0xE9;
    memcpy(bytes + 1, &relative, 4);
}

typedef struct {
    uint64_t addr;
    const char *name;
    uint8_t byte;
} TracePoint;

static TracePoint *g_trace_points;
static int g_trace_point_count, g_trace_point_capacity;

static int compare_trace_points(const void *data, const void *context) {
    uint64_t x = ((const TracePoint *)data)->addr, y = ((const TracePoint *)context)->addr;
    return x < y ? -1 : x > y;
}

static void add_trace_points_from_trie(MacImage *image, const uint8_t *node, char *buffer, int length_value,
                                       uint64_t text_low, uint64_t text_high) {
    const uint8_t *end = image->trie + image->trie_size, *bytes = node;
    uint64_t term = read_unsigned_leb(&bytes, end);
    if (term) {
        const uint8_t *cursor = bytes;
        uint64_t flags = read_unsigned_leb(&cursor, end);
        if (!(flags & 8) && (flags & 3) == 0) {
            uint64_t address = (uint64_t)image->header + read_unsigned_leb(&cursor, end);
            if (address >= text_low && address < text_high && *(uint8_t *)address != 0xE9) {
                if (g_trace_point_count == g_trace_point_capacity) {
                    g_trace_point_capacity = g_trace_point_capacity ? g_trace_point_capacity * 2 : 4096;
                    g_trace_points = realloc(g_trace_points, g_trace_point_capacity * sizeof *g_trace_points);
                }
                buffer[length_value] = 0;
                g_trace_points[g_trace_point_count++] = (TracePoint){address, copy_string(buffer), *(uint8_t *)address};
            }
        }
    }
    const uint8_t *child = bytes + term;
    if (child >= end) {
        return;
    }
    for (uint8_t i = 0, edge_count = *child++; i < edge_count; i++) {
        size_t length = strlen((const char *)child);
        const char *text = (const char *)child;
        child += length + 1;
        uint64_t offset = read_unsigned_leb(&child, end);
        if (length_value + length < 1000) {
            memcpy(buffer + length_value, text, length);
            add_trace_points_from_trie(image, image->trie + offset, buffer, length_value + (int)length, text_low,
                                       text_high);
        }
    }
}

static void install_trace_points(void) {
    char text[256];
    if (GetEnvironmentVariableA("ROBLOX_TRACE_ADDRESSES", text, sizeof text)) {
        FILE *file = fopen(text, "r");
        unsigned long long address;
        char name_text[400];
        while (file && fscanf(file, "%llx %399s", &address, name_text) == 2) {
            if (g_trace_point_count == g_trace_point_capacity) {
                g_trace_point_capacity = g_trace_point_capacity ? g_trace_point_capacity * 2 : 4096;
                g_trace_points = realloc(g_trace_points, g_trace_point_capacity * sizeof *g_trace_points);
            }
            g_trace_points[g_trace_point_count++] = (TracePoint){address, copy_string(name_text), *(uint8_t *)address};
        }
        if (file) {
            fclose(file);
        }
    }
    if (!GetEnvironmentVariableA("ROBLOX_TRACE_LIBRARIES", text, sizeof text)) {
        text[0] = 0;
    }
    for (char *cursor = strtok(text, ","); cursor; cursor = strtok(NULL, ",")) {
        for (int i = 0; i < cache_image_count(); i++) {
            const char *name = cache_image_path(i), *part = strrchr(name, '/');
            if (!part || strcmp(part + 1, cursor)) {
                continue;
            }
            MacImage *image = cache_image_by_index(i);
            if (!image->trie) {
                continue;
            }
            mach_header_64 *mach_header = (mach_header_64 *)image->header;
            uint8_t *command_bytes = (uint8_t *)(mach_header + 1);
            char buffer[1024];
            for (uint32_t k = 0; k < mach_header->ncmds; k++) {
                segment_command_64 *segment = (segment_command_64 *)command_bytes;
                section_64 *section = (section_64 *)(segment + 1);
                if (segment->cmd == LC_SEGMENT_64) {
                    for (uint32_t j = 0; j < segment->nsects; j++) {
                        if (!strncmp(section[j].sectname, "__text", 16)) {
                            add_trace_points_from_trie(image, image->trie, buffer, 0, section[j].addr + image->offset,
                                                       section[j].addr + image->offset + section[j].size);
                        }
                    }
                }
                command_bytes += segment->cmdsize;
            }
        }
    }
    qsort(g_trace_points, g_trace_point_count, sizeof *g_trace_points, compare_trace_points);
    for (int i = 0; i < g_trace_point_count; i++) {
        DWORD old_protection;
        if (!cache_contains((void *)g_trace_points[i].addr)) {
            VirtualProtect((void *)g_trace_points[i].addr, 1, PAGE_EXECUTE_READWRITE, &old_protection);
        }
        *(uint8_t *)g_trace_points[i].addr = 0xCC;
    }
    LOG_INFO("tracing %d functions", g_trace_point_count);
}

int handle_trace_point(uint64_t addr, CONTEXT *registers) {
    int low = 0, high = g_trace_point_count;
    while (low < high) {
        int middle = (low + high) / 2;
        if (g_trace_points[middle].addr < addr) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    if (low >= g_trace_point_count || g_trace_points[low].addr != addr) {
        return 0;
    }
    if (*(uint8_t *)addr == 0xCC) {
        char text[256];
        DWORD old_protection;
        if (!cache_contains((void *)addr)) {
            VirtualProtect((void *)addr, 1, PAGE_EXECUTE_READWRITE, &old_protection);
        }
        *(uint8_t *)addr = g_trace_points[low].byte;
        FlushInstructionCache(GetCurrentProcess(), (void *)addr, 1);
        LOG_INFO("call: %s(%#llx, %#llx, %#llx, %#llx) from %s", g_trace_points[low].name,
                 (unsigned long long)registers->Rdi, (unsigned long long)registers->Rsi,
                 (unsigned long long)registers->Rdx, (unsigned long long)registers->Rcx,
                 describe_address(*(uint64_t *)registers->Rsp, text, sizeof text));
    }
    return 1;
}

typedef const void *CFRef;
static uint64_t dictionary_create_address, dictionary_key_callbacks, dictionary_value_callbacks,
    serial_number_create_address;

static CFRef find_mac_constant(const char *image, const char *name) {
    uint64_t pointer_address = find_mac_function(image, name);
    return pointer_address ? *(CFRef *)pointer_address : NULL;
}

static uint64_t objc_msg_send_address, selector_register_address, get_class_address;

uint64_t objc_class(const char *text) {
    if (!get_class_address) {
        get_class_address = find_mac_function(LIBRARY_OBJC, "_objc_getClass");
    }
    return ((MacFunction1)get_class_address)((uint64_t)text);
}

uint64_t objc_selector(const char *text) {
    if (!selector_register_address) {
        selector_register_address = find_mac_function(LIBRARY_OBJC, "_sel_registerName");
    }
    return ((MacFunction1)selector_register_address)((uint64_t)text);
}

uint64_t objc_send(uint64_t object, const char *sel, uint64_t address, uint64_t argument2, uint64_t argument3,
                   uint64_t argument4) {
    if (!objc_msg_send_address) {
        objc_msg_send_address = find_mac_function(LIBRARY_OBJC, "_objc_msgSend");
    }
    return ((MacFunction6)objc_msg_send_address)(object, objc_selector(sel), address, argument2, argument3, argument4);
}

void run_on_main_queue(uint64_t milliseconds, MAC void (*function)(void *), void *context) {
    static uint64_t main_queue, after, fire_time;
    if (!main_queue) {
        main_queue = find_mac_function(LIBRARY_DISPATCH, "__dispatch_main_q");
        after = find_mac_function(LIBRARY_DISPATCH, "_dispatch_after_f");
        fire_time = find_mac_function(LIBRARY_DISPATCH, "_dispatch_time");
    }
    static uint64_t async;
    if (!async) {
        async = find_mac_function(LIBRARY_DISPATCH, "_dispatch_async_f");
    }
    if (!milliseconds) {
        ((MacFunction3)async)(main_queue, (uint64_t)context, (uint64_t)function);
        return;
    }
    ((MacFunction4)after)(((MacFunction2)fire_time)(0, milliseconds * 1000000), main_queue, (uint64_t)context,
                          (uint64_t)function);
}

static MAC void send_open_event(void *context) {
    (void)context;
    uint64_t mac_app =
        *(uint64_t *)find_mac_function("/System/Library/Frameworks/AppKit.framework/Versions/C/AppKit", "_NSApp");
    if (!mac_app || !(objc_send(mac_app, "isRunning", 0, 0, 0, 0) & 0xFF)) {
        run_on_main_queue(50, send_open_event, NULL);
        return;
    }
    uint64_t pool = objc_send(objc_send(objc_class("NSAutoreleasePool"), "alloc", 0, 0, 0, 0), "init", 0, 0, 0, 0);
    typedef MAC uint64_t (*SendEventFunction)(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t, int16_t, int32_t);
    uint64_t event = ((SendEventFunction)objc_msg_send_address)(
        objc_class("NSAppleEventDescriptor"),
        objc_selector("appleEventWithEventClass:eventID:targetDescriptor:returnID:transactionID:"), 0x61657674,
        0x6f617070, 0, -1, 0);
    LOG_INFO("launchservices: sending the open-application event");
    objc_send(mac_app, "_handleCoreEvent:withReplyEvent:", event, 0, 0, 0);
    objc_send(pool, "drain", 0, 0, 0, 0);
}

static CFRef get_app_info(void) {
    static CFRef dict;
    if (!dict) {
        CFRef serial_number = (CFRef)((MacFunction3)serial_number_create_address)(0, 0, (uint64_t)g_process_id);
        CFRef k[2] = {find_mac_constant(LIBRARY_LAUNCH_SERVICES, "__kLSASNKey"),
                      find_mac_constant(LIBRARY_LAUNCH_SERVICES, "__kLSApplicationTypeKey")};
        CFRef values[2] = {serial_number,
                           find_mac_constant(LIBRARY_LAUNCH_SERVICES, "__kLSApplicationForegroundTypeKey")};
        dict = (CFRef)((MacFunction6)dictionary_create_address)(0, (uint64_t)k, (uint64_t)values, 2,
                                                                dictionary_key_callbacks, dictionary_value_callbacks);
        run_on_main_queue(50, send_open_event, NULL);
        LOG_INFO("launchservices: registered as a foreground app, ASN 0:%#x", g_process_id);
    }
    return (CFRef)((MacFunction1)find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFRetain"))((uint64_t)dict);
}

static MAC CFRef hook_application_check_in(int session, CFRef info) {
    (void)session;
    (void)info;
    return get_app_info();
}

static MAC CFRef hook_copy_application_information(int session, CFRef serial_number, CFRef keys) {
    (void)session;
    (void)serial_number;
    (void)keys;
    return get_app_info();
}

static struct {
    char name[128];
    uint32_t port;
} g_services[16];

static int g_service_count;

void publish_service(const char *name) {
    for (int i = 0; i < g_service_count; i++) {
        if (!strcmp(g_services[i].name, name)) {
            return;
        }
    }
    if (g_service_count == 16) {
        return;
    }
    snprintf(g_services[g_service_count].name, 128, "%s", name);
    g_services[g_service_count].port = mach_new_queue_port();
    g_service_count++;
}

static int find_service(const char *name, uint32_t *port) {
    for (int i = 0; i < g_service_count; i++) {
        if (!strcmp(g_services[i].name, name)) {
            *port = g_services[i].port;
            return 0;
        }
    }
    static char last[128];
    if (strcmp(last, name)) {
        snprintf(last, sizeof last, "%s", name);
        LOG_INFO("bootstrap: no service %s", name);
    }
    *port = 0;
    return 1102;
}

static MAC int hook_bootstrap_look_up(uint32_t bootstrap_port, const char *name, uint32_t *port) {
    (void)bootstrap_port;
    return find_service(name, port);
}

static MAC int hook_bootstrap_look_up2(uint32_t bootstrap_port, const char *name, uint32_t *port, int pid,
                                       uint64_t flags) {
    (void)bootstrap_port;
    (void)pid;
    (void)flags;
    return find_service(name, port);
}

static MAC int hook_bootstrap_look_up3(uint32_t bootstrap_port, const char *name, uint32_t *port, int pid,
                                       const void *uuid, uint64_t flags) {
    (void)bootstrap_port;
    (void)pid;
    (void)uuid;
    (void)flags;
    return find_service(name, port);
}

static MAC uint64_t hook_context_with_connection(uint64_t class_object, uint64_t sel, uint32_t connection_id,
                                                 uint64_t options) {
    (void)sel;
    (void)connection_id;
    uint64_t layer_context = objc_send(class_object, "localContextWithOptions:", options, 0, 0, 0);
    if (!layer_context) {
        layer_context = objc_send(class_object, "localContext", 0, 0, 0, 0);
    }
    return layer_context;
}

static MAC int hook_return_no(uint64_t self, uint64_t sel) {
    (void)self;
    (void)sel;
    return 0;
}

static void skip_window_server_wait(void) {
    uint8_t *bytes = g_cache_base + (0x7ff8092dc200ull - g_cache_original_base);
    static const uint8_t original_code[6] = {0x41, 0xB9, 0xF4, 0x01, 0, 0};
    if (memcmp(bytes, original_code, 6)) {
        LOG_WARNING("SkyLight's transaction wait is not where expected");
        return;
    }
    bytes[2] = 0;
    bytes[3] = 0;
}

#include <objbase.h>
#include <shellapi.h>

static DWORD WINAPI open_link_thread(LPVOID context) {
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    INT_PTR result = (INT_PTR)ShellExecuteW(NULL, L"open", context, NULL, NULL, SW_SHOWNORMAL);
    if (result <= 32) {
        LOG_WARNING("cannot open the browser (%d)", (int)result);
    }
    free(context);
    CoUninitialize();
    return 0;
}

static int open_in_browser(uint64_t url) {
    uint64_t text_object = url ? objc_send(url, "absoluteString", 0, 0, 0, 0) : 0;
    const char *text = text_object ? (const char *)objc_send(text_object, "UTF8String", 0, 0, 0, 0) : NULL;
    if (!text || (_strnicmp(text, "https://", 8) && _strnicmp(text, "http://", 7))) {
        return 0;
    }
    char host[128];
    snprintf(host, sizeof host, "%.*s", (int)strcspn(strstr(text, "//") + 2, "/?#"), strstr(text, "//") + 2);
    LOG_INFO("web: opening a page of %s in the browser", host);
    if (getenv("ROBLOX_BACKGROUND_TEST")) {
        return 1;
    }
    int count = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
    wchar_t *wide_text = malloc(count * 2);
    MultiByteToWideChar(CP_UTF8, 0, text, -1, wide_text, count);
    HANDLE handle = CreateThread(NULL, 0, open_link_thread, wide_text, 0, NULL);
    if (!handle) {
        free(wide_text);
        return 0;
    }
    CloseHandle(handle);
    return 1;
}

static MAC int hook_open_url(uint64_t self, uint64_t sel, uint64_t url) {
    (void)self;
    (void)sel;
    return open_in_browser(url);
}

static DWORD WINAPI web_missing_thread(LPVOID context) {
    static LONG shown;
    (void)context;
    if (getenv("ROBLOX_BACKGROUND_TEST") || InterlockedExchange(&shown, 1)) {
        return 0;
    }
    MessageBoxW(NULL,
                L"Roblox wants to show a web page here (for example the \"are you human\" check), but the browser part "
                L"of Windows it needs (Microsoft Edge WebView2 Runtime) did not start on this PC.\n\n"
                L"You can install it from Microsoft: search for \"WebView2 Runtime\". Then start Roblox again.\n\n"
                L"Or sign in without it: choose Sign In, then Quick Sign-in, and approve the code on a phone or PC "
                L"where you are already signed in.",
                L"Roblox", MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
    InterlockedExchange(&shown, 0);
    return 0;
}

void show_web_missing_notice(void) {
    HANDLE handle = CreateThread(NULL, 0, web_missing_thread, NULL, 0, NULL);
    if (handle) {
        CloseHandle(handle);
    }
}

static uint64_t get_app_delegate(void) {
    return objc_send(
        *(uint64_t *)find_mac_function("/System/Library/Frameworks/AppKit.framework/Versions/C/AppKit", "_NSApp"),
        "delegate", 0, 0, 0, 0);
}

static uint64_t make_mac_string(const char *text) {
    return objc_send(objc_class("NSString"), "stringWithUTF8String:", (uint64_t)text, 0, 0, 0);
}

static MAC void run_test_script(void *data) {
    (void)data;
    uint64_t value = objc_send(get_app_delegate(), "valueForKey:", make_mac_string("embeddedWebView"), 0, 0, 0);
    LOG_INFO("web test: script");
    if (value) {
        objc_send(value, "executeJavaScript:", make_mac_string(getenv("ROBLOX_TEST_PAGE_SCRIPT")), 0, 0, 0);
    }
}

static MAC void open_test_page(void *data) {
    (void)data;
    LOG_INFO("web test: open");
    const char *text = getenv("ROBLOX_TEST_PAGE");
    uint64_t url[3] = {0x1001, strlen(text), (uint64_t)text}, title[3] = {0x1001, 9, (uint64_t)"Test page"};
    objc_send(get_app_delegate(), "openUrlInApp:withTitle:", (uint64_t)url, (uint64_t)title, 0, 0);
    if (getenv("ROBLOX_TEST_PAGE_SCRIPT")) {
        run_on_main_queue(8000, run_test_script, NULL);
    }
}

static uint64_t real_system_symbol[2];

static uint64_t image_or_blank(uint64_t i) {
    static uint64_t blank;

    typedef struct {
        double w, h;
    } S;

    if (i) {
        return i;
    }
    if (!blank) {
        blank = ((MAC uint64_t (*)(uint64_t, uint64_t, S))find_mac_function(LIBRARY_OBJC, "_objc_msgSend"))(
            objc_send(objc_class("NSImage"), "alloc", 0, 0, 0, 0), objc_selector("initWithSize:"), (S){16, 16});
    }
    return blank;
}

static MAC uint64_t hook_system_symbol(uint64_t self, uint64_t sel, uint64_t name, uint64_t description) {
    return image_or_blank(((MacFunction4)real_system_symbol[0])(self, sel, name, description));
}

static MAC uint64_t hook_system_symbol_bundle(uint64_t self, uint64_t sel, uint64_t name, uint64_t description) {
    return image_or_blank(((MacFunction4)real_system_symbol[1])(self, sel, name, description));
}

void install_objc_hooks(void) {
    install_screen_hooks();

    static LONG done;
    if (InterlockedExchange(&done, 1)) {
        return;
    }
    uint64_t meta = ((MacFunction1)find_mac_function(LIBRARY_OBJC, "_object_getClass"))(objc_class("CAContext")),
             replace_method = find_mac_function(LIBRARY_OBJC, "_class_replaceMethod");
    if (meta) {
        ((MacFunction4)replace_method)(meta, objc_selector("contextWithCGSConnection:options:"),
                                       (uint64_t)hook_context_with_connection, (uint64_t)"@@:I@");
    }
    ((MacFunction4)replace_method)(objc_class("NSWorkspace"), objc_selector("openURL:"), (uint64_t)hook_open_url,
                                   (uint64_t)"c@:@");
    uint64_t image_class = ((MacFunction1)find_mac_function(LIBRARY_OBJC, "_object_getClass"))(objc_class("NSImage"));
    real_system_symbol[0] = ((MacFunction4)replace_method)(
        image_class, objc_selector("imageWithSystemSymbolName:accessibilityDescription:"), (uint64_t)hook_system_symbol,
        (uint64_t)"@@:@@");
    real_system_symbol[1] = ((MacFunction4)replace_method)(
        image_class, objc_selector("imageWithPrivateSystemSymbolName:accessibilityDescription:"),
        (uint64_t)hook_system_symbol_bundle, (uint64_t)"@@:@@");
    install_alert_hooks();
    install_web_hooks();
    if (getenv("ROBLOX_TEST_PAGE")) {
        run_on_main_queue(12000, open_test_page, NULL);
    }
    ((MacFunction4)replace_method)(objc_class("NSWindow"), objc_selector("isRestorable"), (uint64_t)hook_return_no,
                                   (uint64_t)"c@:");
}

static MAC int hook_add_matching_notification(void *port, const char *type, CFRef match, void *callback,
                                              void *callback_context, uint32_t *iterator_out) {
    (void)port;
    (void)type;
    (void)match;
    (void)callback;
    (void)callback_context;
    *iterator_out = mach_iokit_port();
    return 0;
}

static MAC uint32_t hook_iterator_next(uint32_t iterator) {
    (void)iterator;
    return 0;
}

static volatile LONG g_notify_token_count;
static uint8_t g_notify_seen[65536];

static MAC uint32_t hook_notify_register_check(const char *name, int *token) {
    (void)name;
    *token = (int)(InterlockedIncrement(&g_notify_token_count) & 0xFFFF) | 0x40000000;
    g_notify_seen[*token & 0xFFFF] = 0;
    return 0;
}

static MAC uint32_t hook_notify_check(int token, int *check) {
    if (!(token & 0x40000000)) {
        *check = 0;
        return 0;
    }
    *check = !g_notify_seen[token & 0xFFFF];
    g_notify_seen[token & 0xFFFF] = 1;
    return 0;
}

static MAC void hook_os_crash(const char *message) {
    LOG_ERROR("macOS library stopped the app: %s", message ? message : "(no message)");
}

void install_hooks(void) {
    dictionary_create_address = find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFDictionaryCreate");
    dictionary_key_callbacks = find_mac_function(LIBRARY_CORE_FOUNDATION, "_kCFTypeDictionaryKeyCallBacks");
    dictionary_value_callbacks = find_mac_function(LIBRARY_CORE_FOUNDATION, "_kCFTypeDictionaryValueCallBacks");
    serial_number_create_address = find_mac_function(LIBRARY_LAUNCH_SERVICES, "__LSASNCreate");
    replace_mac_function(LIBRARY_LAUNCH_SERVICES, "__LSApplicationCheckIn", hook_application_check_in);
    replace_mac_function(LIBRARY_LAUNCH_SERVICES, "__LSCopyApplicationInformation", hook_copy_application_information);
    replace_mac_function(LIBRARY_XPC, "_bootstrap_look_up", hook_bootstrap_look_up);
    replace_mac_function(LIBRARY_XPC, "_bootstrap_look_up2", hook_bootstrap_look_up2);
    replace_mac_function(LIBRARY_XPC, "_bootstrap_look_up3", hook_bootstrap_look_up3);
    replace_mac_function("/usr/lib/system/libsystem_c.dylib", "__os_crash", hook_os_crash);
    replace_mac_function(LIBRARY_IOKIT, "_IOServiceAddMatchingNotification", hook_add_matching_notification);
    replace_mac_function(LIBRARY_IOKIT, "_IOIteratorNext", hook_iterator_next);
    replace_mac_function(LIBRARY_NOTIFY, "_notify_register_check", hook_notify_register_check);
    replace_mac_function(LIBRARY_NOTIFY, "_notify_check", hook_notify_check);
    install_rwlock_hooks();
    skip_window_server_wait();
    install_network_hooks();
    install_audio_hooks();
    install_graphics_hooks();
    install_window_server_hooks();
    install_trace_points();
}
