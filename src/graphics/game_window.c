#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include "kernel.h"
#include "functions.h"
#include "mac_libraries.h"
#include <windowsx.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <GL/wglext.h>
#include "gl_wrappers.inc"

static void report_missing_gl_function(int i) {
    static uint8_t seen[GL_FUNCTION_COUNT];
    if (!seen[i]) {
        seen[i] = 1;
        LOG_WARNING("gl: %s is not available from the Windows driver", g_gl_names[i]);
    }
}

typedef struct {
    double x, y, w, h;
} NSRect;

typedef struct {
    double x, y;
} NSPoint;

static HWND g_game_window;
static HDC g_game_dc;
static uint32_t g_mac_window_id;
static uint64_t g_mac_window;
static HWND g_helper_window;
static HDC g_helper_dc;
static int g_pixel_format;

#ifndef NO_FAST_GPU
__declspec(dllexport) DWORD NvOptimusEnablement = 1;
__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
#endif
static char g_gpu_name[256] = "unknown";
static int g_client_width = 800, g_client_height = 600;
static char g_window_title[256] = "Roblox";

static volatile int g_pointer_x, g_pointer_y;
static double g_window_origin_x, g_window_origin_y;
static int g_log_clicks = 1;
static int g_event_button, g_pointer_inside;
static double g_warp_delta_x, g_warp_delta_y;
static int g_active_press;
static int g_in_mouse_event, g_event_x, g_event_y;
static double g_event_delta_x, g_event_delta_y;
static volatile int g_pointer_locked, g_pointer_hidden;
#define WM_UPDATE_POINTER_LOCK (WM_APP + 3)
#define WM_MOVE_POINTER (WM_APP + 4)
#define WM_CHANGE_CURSOR (WM_APP + 5)
static HCURSOR g_cursor;
static HCURSOR get_current_cursor(void);
static volatile LONG g_ignored_moves, g_lock_count, g_unlock_count, g_warp_count;
static volatile uint8_t g_keys_down[256];
static int g_resizing_from_windows;
#define WM_FIT_TO_APP (WM_APP + 2)

static uint64_t get_mac_app(void) {
    static uint64_t app_variable;
    if (!app_variable) {
        app_variable = find_mac_function(LIBRARY_APP_KIT, "_NSApp");
    }
    return *(uint64_t *)app_variable;
}

static uint64_t objc_msg_send_address, objc_msg_send_struct_address;

static void find_objc_functions(void) {
    if (!objc_msg_send_address) {
        objc_msg_send_address = find_mac_function("/usr/lib/libobjc.A.dylib", "_objc_msgSend");
        objc_msg_send_struct_address = find_mac_function("/usr/lib/libobjc.A.dylib", "_objc_msgSend_stret");
    }
}

static NSRect objc_send_rect(uint64_t object, const char *sel) {
    find_objc_functions();
    NSRect rect = {0, 0, 0, 0};
    if (object) {
        ((MAC void (*)(NSRect *, uint64_t, uint64_t))objc_msg_send_struct_address)(&rect, object, objc_selector(sel));
    }
    return rect;
}

enum { APP_ACTIVATED = 1, APP_DEACTIVATED = 2 };

enum {
    EVENT_LEFT_DOWN = 1,
    EVENT_LEFT_UP,
    EVENT_RIGHT_DOWN,
    EVENT_RIGHT_UP,
    EVENT_MOVED,
    EVENT_LEFT_DRAG,
    EVENT_RIGHT_DRAG,
    EVENT_KEY_DOWN = 10,
    EVENT_KEY_UP,
    EVENT_MODIFIERS_CHANGED,
    EVENT_APP_KIT_DEFINED = 13,
    EVENT_SCROLL = 22,
    EVENT_OTHER_DOWN = 25,
    EVENT_OTHER_UP,
    EVENT_OTHER_DRAG
};

enum {
    INPUT_MOUSE_EVENT,
    INPUT_KEY_EVENT,
    INPUT_SCROLL_EVENT,
    INPUT_WINDOW_SIZE,
    INPUT_CLOSE_WINDOW,
    INPUT_FOCUS_CHANGE
};

typedef struct {
    int kind, type, x, y, button, clicks, windows_key;
    uint64_t modifiers;
    wchar_t characters[4];
    int character_count, repeat, width, height;
    double scroll_y, delta_x, delta_y;
} Input;

static uint64_t read_modifier_keys(void) {
    uint64_t modifiers = 0;
    if (GetKeyState(VK_CAPITAL) & 1) {
        modifiers |= 1 << 16;
    }
    if (GetKeyState(VK_SHIFT) < 0) {
        modifiers |= 1 << 17;
    }
    if (GetKeyState(VK_CONTROL) < 0) {
        modifiers |= 1 << 18;
    }
    if (GetKeyState(VK_MENU) < 0) {
        modifiers |= 1 << 19;
    }
    if (GetKeyState(VK_LWIN) < 0 || GetKeyState(VK_RWIN) < 0) {
        modifiers |= 1 << 20;
    }
    return modifiers;
}

static int mac_key_from_windows(int windows_key) {
    static const uint8_t letters[26] = {0,  11, 8,  2,  14, 3, 5,  4,  34, 38, 40, 37, 46,
                                        45, 31, 35, 12, 15, 1, 17, 32, 9,  13, 7,  16, 6};
    static const uint8_t digits[10] = {29, 18, 19, 20, 21, 23, 22, 26, 28, 25};
    static const uint8_t number_pad_keys[10] = {82, 83, 84, 85, 86, 87, 88, 89, 91, 92};
    static const uint8_t function_keys[12] = {122, 120, 99, 118, 96, 97, 98, 100, 101, 109, 103, 111};
    if (windows_key >= 'A' && windows_key <= 'Z') {
        return letters[windows_key - 'A'];
    }
    if (windows_key >= '0' && windows_key <= '9') {
        return digits[windows_key - '0'];
    }
    if (windows_key >= VK_NUMPAD0 && windows_key <= VK_NUMPAD9) {
        return number_pad_keys[windows_key - VK_NUMPAD0];
    }
    if (windows_key >= VK_F1 && windows_key <= VK_F12) {
        return function_keys[windows_key - VK_F1];
    }
    switch (windows_key) {
        case VK_RETURN:
            return 36;
        case VK_TAB:
            return 48;
        case VK_SPACE:
            return 49;
        case VK_BACK:
            return 51;
        case VK_ESCAPE:
            return 53;
        case VK_LEFT:
            return 123;
        case VK_RIGHT:
            return 124;
        case VK_DOWN:
            return 125;
        case VK_UP:
            return 126;
        case VK_HOME:
            return 115;
        case VK_END:
            return 119;
        case VK_PRIOR:
            return 116;
        case VK_NEXT:
            return 121;
        case VK_DELETE:
            return 117;
        case VK_INSERT:
            return 114;
        case VK_LSHIFT:
        case VK_SHIFT:
            return 56;
        case VK_RSHIFT:
            return 60;
        case VK_LCONTROL:
        case VK_CONTROL:
            return 59;
        case VK_RCONTROL:
            return 62;
        case VK_LMENU:
        case VK_MENU:
            return 58;
        case VK_RMENU:
            return 61;
        case VK_LWIN:
            return 55;
        case VK_RWIN:
            return 54;
        case VK_CAPITAL:
            return 57;
        case VK_OEM_MINUS:
            return 27;
        case VK_OEM_PLUS:
            return 24;
        case VK_OEM_4:
            return 33;
        case VK_OEM_6:
            return 30;
        case VK_OEM_5:
            return 42;
        case VK_OEM_1:
            return 41;
        case VK_OEM_7:
            return 39;
        case VK_OEM_COMMA:
            return 43;
        case VK_OEM_PERIOD:
            return 47;
        case VK_OEM_2:
            return 44;
        case VK_OEM_3:
            return 50;
        case VK_MULTIPLY:
            return 67;
        case VK_ADD:
            return 69;
        case VK_SUBTRACT:
            return 78;
        case VK_DECIMAL:
            return 65;
        case VK_DIVIDE:
            return 75;
    }
    return -1;
}

static uint32_t special_key_character(int windows_key) {
    if (windows_key >= VK_F1 && windows_key <= VK_F12) {
        return 0xF704 + (uint32_t)(windows_key - VK_F1);
    }
    switch (windows_key) {
        case VK_UP:
            return 0xF700;
        case VK_DOWN:
            return 0xF701;
        case VK_LEFT:
            return 0xF702;
        case VK_RIGHT:
            return 0xF703;
        case VK_DELETE:
            return 0xF728;
        case VK_HOME:
            return 0xF729;
        case VK_END:
            return 0xF72B;
        case VK_PRIOR:
            return 0xF72C;
        case VK_NEXT:
            return 0xF72D;
        case VK_BACK:
            return 0x7F;
        case VK_RETURN:
            return 0x0D;
        case VK_TAB:
            return 0x09;
        case VK_ESCAPE:
            return 0x1B;
    }
    return 0;
}

static uint64_t make_mac_string(const wchar_t *wide_text, int count) {
    return objc_send(objc_class("NSString"), "stringWithCharacters:length:", (uint64_t)wide_text, (uint64_t)count, 0,
                     0);
}

static void install_event_hooks(void);

static uint64_t make_mouse_event(const Input *input, double time_stamp) {
    static int64_t event_number;
    NSPoint point = {input->x, (double)g_client_height - input->y};
    typedef MAC uint64_t (*MakeMouseEvent)(uint64_t, uint64_t, uint64_t, NSPoint, uint64_t, double, int64_t, uint64_t,
                                           int64_t, int64_t, float);
    return ((MakeMouseEvent)objc_msg_send_address)(
        objc_class("NSEvent"),
        objc_selector("mouseEventWithType:location:modifierFlags:timestamp:windowNumber:context:eventNumber:"
                      "clickCount:pressure:"),
        (uint64_t)input->type, point, input->modifiers, time_stamp,
        (int64_t)objc_send(g_mac_window, "windowNumber", 0, 0, 0, 0), 0, ++event_number, input->clicks, 1.0f);
}

static uint64_t make_key_event(const Input *input, double time_stamp) {
    uint32_t special_character = special_key_character(input->windows_key);
    wchar_t characters[4];
    int count = input->character_count;
    memcpy(characters, input->characters, sizeof characters);
    if (special_character) {
        characters[0] = (wchar_t)special_character;
        count = 1;
    }
    if (input->type == EVENT_MODIFIERS_CHANGED) {
        count = 0;
    }
    uint64_t text = make_mac_string(characters, count);
    typedef MAC uint64_t (*MakeKeyEvent)(uint64_t, uint64_t, uint64_t, NSPoint, uint64_t, double, int64_t, uint64_t,
                                         uint64_t, uint64_t, int, int);
    return ((MakeKeyEvent)objc_msg_send_address)(
        objc_class("NSEvent"),
        objc_selector("keyEventWithType:location:modifierFlags:timestamp:windowNumber:context:characters:"
                      "charactersIgnoringModifiers:isARepeat:keyCode:"),
        (uint64_t)input->type, (NSPoint){0, 0}, input->modifiers, time_stamp,
        (int64_t)objc_send(g_mac_window, "windowNumber", 0, 0, 0, 0), 0, text, text, input->repeat,
        mac_key_from_windows(input->windows_key));
}

static uint64_t make_scroll_event(const Input *input) {
    static uint64_t create_event, set_location, release;
    if (!create_event) {
        create_event = find_mac_function(LIBRARY_CORE_GRAPHICS, "_CGEventCreateScrollWheelEvent2");
        set_location = find_mac_function(LIBRARY_CORE_GRAPHICS, "_CGEventSetLocation");
        release = find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFRelease");
    }
    typedef MAC uint64_t (*CreateScrollEvent)(uint64_t, uint32_t, uint32_t, int32_t, int32_t, int32_t);
    int32_t lines = (int32_t)(input->scroll_y > 0 ? ceil(input->scroll_y) : floor(input->scroll_y));
    uint64_t scroll_event = ((CreateScrollEvent)create_event)(0, 1, 1, lines, 0, 0);
    if (!scroll_event) {
        return 0;
    }
    NSRect frame = objc_send_rect(g_mac_window, "frame");
    ((MAC void (*)(uint64_t, NSPoint))set_location)(scroll_event, (NSPoint){frame.x + input->x, input->y});
    uint64_t event = objc_send(objc_class("NSEvent"), "eventWithCGEvent:", scroll_event, 0, 0, 0);
    ((MacFunction1)release)(scroll_event);
    return event;
}

static uint64_t find_view_under_pointer(const Input *input) {
    uint64_t view = objc_send(g_mac_window, "contentView", 0, 0, 0, 0);
    NSPoint point = {input->x, (double)g_client_height - input->y};
    typedef MAC uint64_t (*HitTest)(uint64_t, uint64_t, NSPoint);
    return view ? ((HitTest)objc_msg_send_address)(view, objc_selector("hitTest:"), point) : 0;
}

static void resize_mac_window(const Input *input) {
    g_resizing_from_windows = 1;
    NSRect frame = objc_send_rect(g_mac_window, "frame");
    NSRect content = objc_send_rect(objc_send(g_mac_window, "contentView", 0, 0, 0, 0), "frame");
    double title_bar_height = frame.h > content.h ? frame.h - content.h : 0;
    NSRect wanted = {0, 0, input->width, input->height + title_bar_height};
    ((MAC void (*)(uint64_t, uint64_t, NSRect, int))objc_msg_send_address)(
        g_mac_window, objc_selector("setFrame:display:"), wanted, 1);
    content = objc_send_rect(objc_send(g_mac_window, "contentView", 0, 0, 0, 0), "frame");
    LOG_INFO("window: resized to %dx%d, macOS content is now %.0fx%.0f", input->width, input->height, content.w,
             content.h);
    g_resizing_from_windows = 0;
}

static int is_app_active(void) {
    return (int)(objc_send(get_mac_app(), "isActive", 0, 0, 0, 0) & 0xFF);
}

static int is_key_window(void) {
    return (int)(objc_send(g_mac_window, "isKeyWindow", 0, 0, 0, 0) & 0xFF);
}

static void log_mac_screens(void) {
    uint64_t screens = objc_send(objc_class("NSScreen"), "screens", 0, 0, 0, 0);
    uint64_t count = objc_send(screens, "count", 0, 0, 0, 0);
    for (uint64_t i = 0; i < count; i++) {
        uint64_t screen = objc_send(screens, "objectAtIndex:", i, 0, 0, 0);
        NSRect frame = objc_send_rect(screen, "frame");
        LOG_INFO("window: macOS screen %llu: %.0f,%.0f %.0fx%.0f, up to %lld fps", (unsigned long long)i, frame.x,
                 frame.y, frame.w, frame.h, (long long)objc_send(screen, "maximumFramesPerSecond", 0, 0, 0, 0));
    }
}

static void change_mac_focus(int is_focused, double time_stamp) {
    g_pointer_inside = 0;
    typedef MAC uint64_t (*MakeOtherEvent)(uint64_t, uint64_t, uint64_t, NSPoint, uint64_t, double, int64_t, uint64_t,
                                           int16_t, int64_t, int64_t);
    uint64_t event = ((MakeOtherEvent)objc_msg_send_address)(
        objc_class("NSEvent"),
        objc_selector("otherEventWithType:location:modifierFlags:timestamp:windowNumber:context:subtype:data1:data2:"),
        EVENT_APP_KIT_DEFINED, (NSPoint){0, 0}, 0, time_stamp, 0, 0, is_focused ? APP_ACTIVATED : APP_DEACTIVATED, 0,
        0);
    objc_send(get_mac_app(), "sendEvent:", event, 0, 0, 0);
    if (is_focused) {
        objc_send(g_mac_window, "makeKeyAndOrderFront:", 0, 0, 0, 0);
    }
    LOG_INFO("window: %s; app active %d, key %d", is_focused ? "focused" : "unfocused", is_app_active(),
             is_key_window());
    log_mac_screens();
}

static int get_button_number(int event_type) {
    switch (event_type) {
        case EVENT_RIGHT_DOWN:
        case EVENT_RIGHT_UP:
        case EVENT_RIGHT_DRAG:
            return 1;
        case EVENT_OTHER_DOWN:
        case EVENT_OTHER_UP:
        case EVENT_OTHER_DRAG:
            return 2;
        default:
            return 0;
    }
}

static int is_pointer_movement(int event_type) {
    return event_type == EVENT_MOVED || event_type == EVENT_LEFT_DRAG || event_type == EVENT_RIGHT_DRAG ||
           event_type == EVENT_OTHER_DRAG;
}

static int is_button_press(int event_type) {
    return event_type == EVENT_LEFT_DOWN || event_type == EVENT_RIGHT_DOWN || event_type == EVENT_OTHER_DOWN;
}

static void remember_mouse_event(Input *input) {
    if (is_pointer_movement(input->type)) {
        input->delta_x += g_warp_delta_x;
        input->delta_y += g_warp_delta_y;
        g_warp_delta_x = g_warp_delta_y = 0;
    }
    g_in_mouse_event = 1;
    g_event_x = input->x;
    g_event_y = input->y;
    g_event_delta_x = input->delta_x;
    g_event_delta_y = input->delta_y;
    g_event_button = get_button_number(input->type);
    if (g_log_clicks && input->type != EVENT_MOVED) {
        LOG_INFO("input: type %d at %d,%d clicks %d delta %.0f,%.0f, pointer now %d,%d, locked %d key %d active %d",
                 input->type, input->x, input->y, input->clicks, input->delta_x, input->delta_y, g_pointer_x,
                 g_pointer_y, g_pointer_locked, is_key_window(), is_app_active());
    }
}

static void send_pointer_move(const Input *input, uint64_t event) {
    uint64_t view = find_view_under_pointer(input);
    if (!view) {
        return;
    }
    if (!g_pointer_inside && is_key_window()) {
        g_pointer_inside = 1;
        objc_send(view, "mouseEntered:", event, 0, 0, 0);
        objc_send(g_mac_window, "resetCursorRects", 0, 0, 0, 0);
    }
    objc_send(view, "mouseMoved:", event, 0, 0, 0);
}

static void send_mouse_input(Input *input, double time_stamp) {
    uint64_t event = make_mouse_event(input, time_stamp);
    remember_mouse_event(input);
    if (event && input->type == EVENT_MOVED) {
        send_pointer_move(input, event);
    } else if (event) {
        if (is_button_press(input->type)) {
            g_active_press = input->type;
        }
        objc_send(get_mac_app(), "sendEvent:", event, 0, 0, 0);
    }
    g_in_mouse_event = g_active_press = 0;
}

static void send_key_input(const Input *input, double time_stamp) {
    uint64_t event = make_key_event(input, time_stamp);
    if (event) {
        objc_send(get_mac_app(), "sendEvent:", event, 0, 0, 0);
    }
}

static void send_scroll_input(const Input *input) {
    uint64_t event = make_scroll_event(input), view = find_view_under_pointer(input);
    if (event && view) {
        objc_send(view, "scrollWheel:", event, 0, 0, 0);
    }
}

static MAC void deliver_input(void *data) {
    Input *input = data;
    find_objc_functions();
    install_event_hooks();
    uint64_t pool = objc_send(objc_send(objc_class("NSAutoreleasePool"), "alloc", 0, 0, 0, 0), "init", 0, 0, 0, 0);
    double time_stamp = (double)mach_time_now() / 1e9;
    if (get_mac_app() && g_mac_window) {
        NSRect frame = objc_send_rect(g_mac_window, "frame");
        g_window_origin_x = frame.x;
        g_window_origin_y = GetSystemMetrics(SM_CYSCREEN) - (frame.y + g_client_height);
        switch (input->kind) {
            case INPUT_MOUSE_EVENT:
                send_mouse_input(input, time_stamp);
                break;
            case INPUT_KEY_EVENT:
                send_key_input(input, time_stamp);
                break;
            case INPUT_SCROLL_EVENT:
                send_scroll_input(input);
                break;
            case INPUT_WINDOW_SIZE:
                resize_mac_window(input);
                break;
            case INPUT_CLOSE_WINDOW:
                objc_send(g_mac_window, "performClose:", 0, 0, 0, 0);
                break;
            case INPUT_FOCUS_CHANGE:
                change_mac_focus(input->type, time_stamp);
                break;
        }
    }
    objc_send(pool, "drain", 0, 0, 0, 0);
    free(input);
}

static SRWLOCK g_input_lock = SRWLOCK_INIT;
static Input *g_input_queue[1024];
static int g_input_head, g_input_count, g_input_scheduled;

static MAC void deliver_queued_input(void *data) {
    (void)data;
    for (;;) {
        AcquireSRWLockExclusive(&g_input_lock);
        if (!g_input_count) {
            g_input_scheduled = 0;
            ReleaseSRWLockExclusive(&g_input_lock);
            return;
        }
        Input *input = g_input_queue[g_input_head];
        g_input_head = (g_input_head + 1) % 1024;
        g_input_count--;
        ReleaseSRWLockExclusive(&g_input_lock);
        deliver_input(input);
    }
}

static void add_to_input_queue(Input in);

static void queue_input(Input input) {
    if (input.kind == INPUT_MOUSE_EVENT &&
        (input.type == EVENT_LEFT_DOWN || input.type == EVENT_RIGHT_DOWN || input.type == EVENT_OTHER_DOWN)) {
        Input entry = input;
        entry.type = EVENT_MOVED;
        entry.clicks = 0;
        entry.delta_x = entry.delta_y = 0;
        LONG value = InterlockedExchange(&g_ignored_moves, 0) + 1;
        if (value > 9) {
            value = 9;
        }
        while (value--) {
            entry.repeat = 1;
            add_to_input_queue(entry);
        }
    } else if (input.kind == INPUT_MOUSE_EVENT && g_ignored_moves > 0) {
        InterlockedDecrement(&g_ignored_moves);
    }
    add_to_input_queue(input);
}

static void add_to_input_queue(Input input) {
    AcquireSRWLockExclusive(&g_input_lock);
    Input *entry = g_input_count ? g_input_queue[(g_input_head + g_input_count - 1) % 1024] : NULL;
    int kick = 0;
    if (entry && g_input_count >= 4 && !input.repeat && !entry->repeat && input.kind == INPUT_MOUSE_EVENT &&
        entry->kind == INPUT_MOUSE_EVENT && entry->type == input.type &&
        (input.type == EVENT_MOVED || input.type == EVENT_LEFT_DRAG || input.type == EVENT_RIGHT_DRAG ||
         input.type == EVENT_OTHER_DRAG)) {
        entry->x = input.x;
        entry->y = input.y;
        entry->delta_x += input.delta_x;
        entry->delta_y += input.delta_y;
        entry->modifiers = input.modifiers;
    } else if (g_input_count < 1024) {
        Input *move = malloc(sizeof input);
        *move = input;
        g_input_queue[(g_input_head + g_input_count++) % 1024] = move;
        if (!g_input_scheduled) {
            kick = g_input_scheduled = 1;
        }
    }
    ReleaseSRWLockExclusive(&g_input_lock);
    if (kick) {
        run_on_main_queue(0, deliver_queued_input, NULL);
    }
}

HWND get_game_window(uint64_t *nswin, int *w, int *h) {
    if (nswin) {
        *nswin = g_mac_window;
    }
    if (w) {
        *w = g_client_width;
    }
    if (h) {
        *h = g_client_height;
    }
    return g_game_window;
}

static HCURSOR get_current_cursor(void) {
    return g_pointer_hidden ? NULL : g_cursor ? g_cursor : LoadCursorW(0, (LPCWSTR)IDC_ARROW);
}

static int g_last_x = -1, g_last_y;
static int g_is_locked_here;
static double g_carried_x, g_carried_y;
static int g_buttons_down, g_held_buttons, g_click_count;

static int has_fake_pointer(void) {
    static int has_fake = -1;
    if (has_fake < 0) {
        has_fake = getenv("ROBLOX_WINDOW_TITLE") != NULL;
    }
    return has_fake;
}

static int is_test_window(void) {
    static int is_test = -1;
    if (is_test < 0) {
        is_test = is_background_test();
    }
    return is_test;
}

static POINT get_pointer_in_window(HWND window) {
    POINT point;
    GetCursorPos(&point);
    ScreenToClient(window, &point);
    return point;
}

static void set_last_position(int x, int y) {
    g_last_x = x;
    g_last_y = y;
}

static void hold_pointer_at(POINT screen_point) {
    RECT rect = {screen_point.x, screen_point.y, screen_point.x + 1, screen_point.y + 1};
    ClipCursor(&rect);
}

static void queue_mouse_input(int type, int x, int y, double delta_x, double delta_y, int clicks) {
    queue_input((Input){.kind = INPUT_MOUSE_EVENT,
                        .type = type,
                        .x = x,
                        .y = y,
                        .delta_x = delta_x,
                        .delta_y = delta_y,
                        .clicks = clicks,
                        .modifiers = read_modifier_keys()});
}

static void fit_window_to_app(HWND window, int width, int height) {
    RECT rect = {0, 0, width, height};
    AdjustWindowRectEx(&rect, (DWORD)GetWindowLongW(window, GWL_STYLE), FALSE, 0);
    g_client_width = width;
    g_client_height = height;
    LOG_INFO("window: the app chose %dx%d", g_client_width, g_client_height);
    SetWindowPos(window, 0, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static void on_window_resized(int width, int height) {
    if (width && height && (width != g_client_width || height != g_client_height)) {
        g_client_width = width;
        g_client_height = height;
        queue_input((Input){.kind = INPUT_WINDOW_SIZE, .width = width, .height = height});
    }
}

static int is_modifier_key(int windows_key) {
    return (windows_key >= VK_LSHIFT && windows_key <= VK_RMENU) || windows_key == VK_LWIN || windows_key == VK_RWIN;
}

static void release_all_keys(void) {
    for (int windows_key = 1; windows_key < 256; windows_key++) {
        int mac_key = mac_key_from_windows(windows_key);
        if (mac_key < 0 || !g_keys_down[mac_key]) {
            continue;
        }
        g_keys_down[mac_key] = 0;
        queue_input((Input){.kind = INPUT_KEY_EVENT,
                            .type = is_modifier_key(windows_key) ? EVENT_MODIFIERS_CHANGED : EVENT_KEY_UP,
                            .windows_key = windows_key});
    }
}

static void release_all_buttons(void) {
    static const int release_types[] = {EVENT_LEFT_UP, EVENT_RIGHT_UP, EVENT_OTHER_UP};
    if (!g_buttons_down) {
        return;
    }
    g_buttons_down = 0;
    ReleaseCapture();
    for (int i = 0; i < 3; i++) {
        if (g_held_buttons & (1 << i)) {
            queue_input((Input){
                .kind = INPUT_MOUSE_EVENT, .type = release_types[i], .x = g_pointer_x, .y = g_pointer_y, .clicks = 1});
        }
    }
    g_held_buttons = 0;
}

static void on_focus_gained(HWND window) {
    refocus_web_page();
    queue_input((Input){.kind = INPUT_FOCUS_CHANGE, .type = 1});
    if (g_pointer_locked) {
        PostMessageW(window, WM_UPDATE_POINTER_LOCK, 0, 0);
    }
}

static void on_focus_lost(HWND window, HWND new_focus) {
    ClipCursor(NULL);
    g_is_locked_here = 0;
    g_last_x = -1;
    g_carried_x = g_carried_y = 0;
    release_all_keys();
    release_all_buttons();
    if (!new_focus || !IsChild(window, new_focus)) {
        queue_input((Input){.kind = INPUT_FOCUS_CHANGE, .type = 0});
    }
}

static void on_fake_locked_move(int x, int y, WPARAM buttons) {
    static int last_fake_x, last_fake_y;
    int delta_x = x - last_fake_x, delta_y = y - last_fake_y;
    last_fake_x = x;
    last_fake_y = y;
    if (g_is_locked_here && is_test_window() && (delta_x || delta_y)) {
        queue_mouse_input(buttons & MK_RBUTTON ? EVENT_RIGHT_DRAG : EVENT_MOVED, g_pointer_x, g_pointer_y, delta_x,
                          delta_y, 0);
    }
}

static void on_mouse_move(HWND window, int x, int y, WPARAM buttons) {
    on_fake_locked_move(x, y, buttons);
    if (g_is_locked_here) {
        return;
    }
    if (!has_fake_pointer()) {
        POINT point = get_pointer_in_window(window);
        x = point.x;
        y = point.y;
    }
    double delta_x = (g_last_x < 0 ? 0 : x - g_last_x) + g_carried_x;
    double delta_y = (g_last_x < 0 ? 0 : y - g_last_y) + g_carried_y;
    set_last_position(x, y);
    g_carried_x = g_carried_y = 0;
    if (!delta_x && !delta_y) {
        return;
    }
    g_pointer_x = x;
    g_pointer_y = y;
    int type = buttons & MK_LBUTTON   ? EVENT_LEFT_DRAG
               : buttons & MK_RBUTTON ? EVENT_RIGHT_DRAG
               : buttons & MK_MBUTTON ? EVENT_OTHER_DRAG
                                      : EVENT_MOVED;
    queue_mouse_input(type, x, y, delta_x, delta_y, 0);
}

static void move_pointer_for_app(HWND window, int x, int y) {
    if (is_test_window()) {
        set_last_position(x, y);
        g_pointer_x = x;
        g_pointer_y = y;
        return;
    }
    if (GetForegroundWindow() != window) {
        return;
    }
    POINT point = get_pointer_in_window(window);
    if (!g_is_locked_here && g_last_x >= 0) {
        g_carried_x += point.x - g_last_x;
        g_carried_y += point.y - g_last_y;
    }
    set_last_position(x, y);
    g_pointer_x = x;
    g_pointer_y = y;
    if (point.x == x && point.y == y) {
        return;
    }
    POINT target = {x, y};
    ClipCursor(NULL);
    ClientToScreen(window, &target);
    SetCursorPos(target.x, target.y);
    if (g_is_locked_here) {
        hold_pointer_at(target);
    }
}

static void on_raw_mouse_input(HRAWINPUT handle) {
    RAWINPUT raw_input;
    UINT size = sizeof raw_input;
    if (!g_is_locked_here ||
        GetRawInputData(handle, RID_INPUT, &raw_input, &size, sizeof(RAWINPUTHEADER)) == (UINT)-1 ||
        raw_input.header.dwType != RIM_TYPEMOUSE) {
        return;
    }
    const RAWMOUSE *mouse = &raw_input.data.mouse;
    if ((mouse->usFlags & MOUSE_MOVE_ABSOLUTE) || (!mouse->lLastX && !mouse->lLastY)) {
        return;
    }
    int type = GetKeyState(VK_LBUTTON) < 0   ? EVENT_LEFT_DRAG
               : GetKeyState(VK_RBUTTON) < 0 ? EVENT_RIGHT_DRAG
                                             : EVENT_MOVED;
    queue_mouse_input(type, g_pointer_x, g_pointer_y, mouse->lLastX, mouse->lLastY, 0);
}

static void update_pointer_lock(HWND window) {
    int was_locked = g_is_locked_here;
    g_is_locked_here = g_pointer_locked && (is_test_window() || GetForegroundWindow() == window);
    if (was_locked && !g_is_locked_here) {
        POINT point = get_pointer_in_window(window);
        set_last_position(point.x, point.y);
        g_carried_x = g_carried_y = 0;
    }
    if (!is_test_window()) {
        if (g_is_locked_here) {
            POINT point;
            GetCursorPos(&point);
            hold_pointer_at(point);
        } else {
            ClipCursor(NULL);
        }
    }
    SetCursor(get_current_cursor());
}

static void change_window_cursor(HWND window, HCURSOR cursor) {
    HCURSOR old_cursor = g_cursor;
    POINT point;
    g_cursor = cursor;
    LOG_INFO("pointer: window now uses %p", (void *)g_cursor);
    GetCursorPos(&point);
    if (WindowFromPoint(point) == window &&
        SendMessageW(window, WM_NCHITTEST, 0, MAKELPARAM(point.x, point.y)) == HTCLIENT) {
        SetCursor(get_current_cursor());
    }
    if (old_cursor) {
        DestroyCursor(old_cursor);
    }
}

static int count_clicks(UINT message, int x, int y) {
    static int last_x, last_y;
    static UINT last_message;
    static DWORD last_time;
    DWORD now = GetTickCount();
    int is_repeat = now - last_time < GetDoubleClickTime() && last_message == message && abs(x - last_x) <= 4 &&
                    abs(y - last_y) <= 4;
    last_time = now;
    last_x = x;
    last_y = y;
    last_message = message;
    return is_repeat ? g_click_count + 1 : 1;
}

static void on_button_down(HWND window, UINT message, int x, int y) {
    int button = message == WM_LBUTTONDOWN ? 0 : message == WM_RBUTTONDOWN ? 1 : 2;
    static const int press_types[] = {EVENT_LEFT_DOWN, EVENT_RIGHT_DOWN, EVENT_OTHER_DOWN};
    g_pointer_x = x;
    g_pointer_y = y;
    g_click_count = count_clicks(message, x, y);
    if (!g_buttons_down++) {
        SetCapture(window);
    }
    g_held_buttons |= 1 << button;
    if (g_is_locked_here) {
        x = g_last_x;
        y = g_last_y;
    } else {
        set_last_position(x, y);
        g_carried_x = g_carried_y = 0;
    }
    queue_mouse_input(press_types[button], x, y, 0, 0, g_click_count);
}

static void on_button_up(UINT message, int x, int y) {
    int button = message == WM_LBUTTONUP ? 0 : message == WM_RBUTTONUP ? 1 : 2;
    static const int release_types[] = {EVENT_LEFT_UP, EVENT_RIGHT_UP, EVENT_OTHER_UP};
    if (g_buttons_down > 0 && !--g_buttons_down) {
        ReleaseCapture();
    }
    g_held_buttons &= ~(1 << button);
    if (g_is_locked_here) {
        x = g_last_x;
        y = g_last_y;
    }
    queue_mouse_input(release_types[button], x, y, 0, 0, g_click_count ? g_click_count : 1);
}

static void on_mouse_wheel(HWND window, int x, int y, WPARAM wparam) {
    POINT point = {x, y};
    ScreenToClient(window, &point);
    queue_input((Input){.kind = INPUT_SCROLL_EVENT,
                        .x = point.x,
                        .y = point.y,
                        .scroll_y = GET_WHEEL_DELTA_WPARAM(wparam) / (double)WHEEL_DELTA * 3});
}

static int find_left_or_right_key(int windows_key, LPARAM lparam) {
    int is_extended = (lparam & (1 << 24)) != 0;
    switch (windows_key) {
        case VK_SHIFT:
            return (int)MapVirtualKeyW((lparam >> 16) & 0xFF, MAPVK_VSC_TO_VK_EX);
        case VK_CONTROL:
            return is_extended ? VK_RCONTROL : VK_LCONTROL;
        case VK_MENU:
            return is_extended ? VK_RMENU : VK_LMENU;
        default:
            return windows_key;
    }
}

static void read_typed_characters(Input *input, WPARAM wparam, LPARAM lparam) {
    BYTE key_state[256];
    GetKeyboardState(key_state);
    key_state[VK_CONTROL] = key_state[VK_LCONTROL] = key_state[VK_RCONTROL] = 0;
    int count = ToUnicode((UINT)wparam, (UINT)(lparam >> 16) & 0xFF, key_state, input->characters, 4, 4);
    input->character_count = count > 0 ? count : 0;
}

static void on_key(int is_release, WPARAM wparam, LPARAM lparam) {
    int windows_key = find_left_or_right_key((int)wparam, lparam);
    int mac_key = mac_key_from_windows(windows_key);
    if (mac_key < 0) {
        return;
    }
    if (windows_key != VK_CAPITAL) {
        g_keys_down[mac_key] = (uint8_t)!is_release;
    }
    Input input = {.kind = INPUT_KEY_EVENT,
                   .type = is_release ? EVENT_KEY_UP : EVENT_KEY_DOWN,
                   .windows_key = windows_key,
                   .modifiers = read_modifier_keys(),
                   .repeat = !is_release && (lparam & (1 << 30)) != 0};
    if (is_modifier_key(windows_key) || windows_key == VK_CAPITAL) {
        if (input.repeat) {
            return;
        }
        input.type = EVENT_MODIFIERS_CHANGED;
    } else {
        read_typed_characters(&input, wparam, lparam);
    }
    queue_input(input);
}

static int is_real_mouse_message(HWND window, UINT message, int x, int y) {
    if (message < WM_MOUSEFIRST || message > WM_MOUSELAST || message == WM_MOUSEWHEEL) {
        return 0;
    }
    POINT point = get_pointer_in_window(window);
    return point.x == x && point.y == y;
}

static LRESULT CALLBACK game_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (window != g_game_window) {
        return DefWindowProcW(window, message, wparam, lparam);
    }
    int x = GET_X_LPARAM(lparam), y = GET_Y_LPARAM(lparam);
    if (is_test_window()) {
        if (message == WM_MOUSEACTIVATE) {
            return MA_NOACTIVATEANDEAT;
        }
        if (message == WM_KILLFOCUS || is_real_mouse_message(window, message, x, y)) {
            return 0;
        }
    }
    switch (message) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            ValidateRect(window, NULL);
            return 0;
        case WM_FIT_TO_APP:
            fit_window_to_app(window, (int)wparam, (int)lparam);
            return 0;
        case WM_SIZE:
            if (wparam != SIZE_MINIMIZED) {
                on_window_resized(LOWORD(lparam), HIWORD(lparam));
            }
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wparam) != WA_INACTIVE && refocus_web_page()) {
                queue_input((Input){.kind = INPUT_FOCUS_CHANGE, .type = 1});
                return 0;
            }
            break;
        case WM_SETFOCUS:
            on_focus_gained(window);
            return 0;
        case WM_KILLFOCUS:
            on_focus_lost(window, (HWND)wparam);
            return 0;
        case WM_CLOSE:
            signal_launcher(1);
            queue_input((Input){.kind = INPUT_CLOSE_WINDOW});
            return 0;
        case WM_MOUSEMOVE:
            on_mouse_move(window, x, y, wparam);
            return 0;
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
            on_button_down(window, message, x, y);
            return 0;
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        case WM_MBUTTONUP:
            on_button_up(message, x, y);
            return 0;
        case WM_MOUSEWHEEL:
            on_mouse_wheel(window, x, y, wparam);
            return 0;
        case WM_INPUT:
            on_raw_mouse_input((HRAWINPUT)lparam);
            break;
        case WM_MOVE_POINTER:
            move_pointer_for_app(window, (int)(intptr_t)wparam, (int)lparam);
            return 0;
        case WM_UPDATE_POINTER_LOCK:
            update_pointer_lock(window);
            return 0;
        case WM_CHANGE_CURSOR:
            change_window_cursor(window, (HCURSOR)wparam);
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lparam) == HTCLIENT) {
                SetCursor(get_current_cursor());
                return 1;
            }
            break;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        case WM_KEYUP:
        case WM_SYSKEYUP:
            if (wparam == VK_F4 && message == WM_SYSKEYDOWN) {
                break;
            }
            on_key(message == WM_KEYUP || message == WM_SYSKEYUP, wparam, lparam);
            return 0;
        case WM_SYSCHAR:
            return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

static int find_gl_function(const char *n);
static HANDLE g_ui_ready;
#define WM_CREATE_GAME_WINDOW (WM_APP + 1)
static DWORD g_ui_thread_id;

static DWORD WINAPI game_window_thread(LPVOID context) {
    (void)context;
    g_ui_thread_id = GetCurrentThreadId();
    WNDCLASSW window_class = {.style = CS_OWNDC,
                              .hIcon = LoadIconW(GetModuleHandleW(0), (LPCWSTR)MAKEINTRESOURCEW(1)),
                              .lpfnWndProc = game_window_proc,
                              .hInstance = GetModuleHandleW(0),
                              .hCursor = LoadCursorW(0, (LPCWSTR)IDC_ARROW),
                              .lpszClassName = L"macload"};
    RegisterClassW(&window_class);
    g_helper_window = CreateWindowW(L"macload", L"", WS_POPUP, 0, 0, 16, 16, 0, 0, window_class.hInstance, 0);
    g_helper_dc = GetDC(g_helper_window);
    SetEvent(g_ui_ready);
    MSG message;
    while (GetMessageW(&message, 0, 0, 0) > 0) {
        if (message.message == WM_CREATE_GAME_WINDOW && !message.hwnd) {
            RECT rect = {0, 0, g_client_width, g_client_height};
            AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
            if (getenv("ROBLOX_WINDOW_TITLE")) {
                snprintf(g_window_title, sizeof g_window_title, "%s", getenv("ROBLOX_WINDOW_TITLE"));
            }
            wchar_t text[256];
            MultiByteToWideChar(CP_UTF8, 0, g_window_title, -1, text, 256);
            HWND window =
                CreateWindowW(L"macload", text, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                              rect.right - rect.left, rect.bottom - rect.top, 0, 0, window_class.hInstance, 0);
            g_game_dc = GetDC(window);
            g_game_window = window;
            PIXELFORMATDESCRIPTOR format_info = {sizeof format_info, 1};
            DescribePixelFormat(g_game_dc, g_pixel_format, sizeof format_info, &format_info);
            if (!SetPixelFormat(g_game_dc, g_pixel_format, &format_info)) {
                LOG_ERROR("window: SetPixelFormat failed (%lu)", GetLastError());
            }
            {
                RAWINPUTDEVICE raw_device = {1, 2, 0, window};
                RegisterRawInputDevices(&raw_device, 1, sizeof raw_device);
            }
            if (getenv("ROBLOX_BACKGROUND_TEST")) {
                SetWindowPos(window, HWND_BOTTOM, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            } else {
                ShowWindow(window, SW_SHOW);
                SetForegroundWindow(window);
            }
            LOG_INFO("window: opened \"%s\", %dx%d", g_window_title, g_client_width, g_client_height);
            queue_input((Input){.kind = INPUT_FOCUS_CHANGE, .type = 1});
            SetEvent(g_ui_ready);
            continue;
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return 0;
}

static void create_game_window(void) {
    static SRWLOCK lock = SRWLOCK_INIT;
    AcquireSRWLockExclusive(&lock);
    if (!g_ui_ready) {
        g_ui_ready = CreateEventW(0, 0, 0, 0);
        CloseHandle(CreateThread(0, 0, game_window_thread, 0, 0, 0));
        WaitForSingleObject(g_ui_ready, INFINITE);
    }
    ReleaseSRWLockExclusive(&lock);
}

static int find_gl_function(const char *text) {
    for (int i = 0; i < GL_FUNCTION_COUNT; i++) {
        if (!strcmp(g_gl_names[i], text)) {
            return i;
        }
    }
    stop_with_error("no GL function %s", text);
}

static MAC void hook_gl_compile_shader(GLuint object) {
    static PFNGLCOMPILESHADERPROC comp;
    static PFNGLGETSHADERIVPROC getiv;
    static PFNGLGETSHADERSOURCEPROC getsrc;
    static PFNGLSHADERSOURCEPROC setsrc;
    if (!comp) {
        getiv = g_gl_functions[find_gl_function("glGetShaderiv")];
        getsrc = g_gl_functions[find_gl_function("glGetShaderSource")];
        setsrc = g_gl_functions[find_gl_function("glShaderSource")];
        comp = g_gl_functions[find_gl_function("glCompileShader")];
    }

    static int upgrade;
    GLint ok = 0, length = 0;
    if (!upgrade) {
        comp(object);
        getiv(object, GL_COMPILE_STATUS, &ok);
        if (ok) {
            return;
        }
    }
    getiv(object, GL_SHADER_SOURCE_LENGTH, &length);
    if (length <= 0) {
        if (upgrade) {
            comp(object);
        }
        return;
    }
    char *source = malloc((size_t)length + 64);
    getsrc(object, length, NULL, source);
    char *text = strstr(source, "#version"), *cursor = text ? strchr(text, '\n') : NULL;
    if (cursor && atoi(text + 8) < 410) {
        const char *parts[2] = {"#version 410 core", cursor};
        GLint lengths[2] = {17, (GLint)strlen(cursor)};
        setsrc(object, 2, parts, lengths);
        comp(object);
        getiv(object, GL_COMPILE_STATUS, &ok);
        if (!upgrade) {
            upgrade = 1;
            LOG_INFO("gl: compiling shaders as GLSL 4.10, the driver is stricter than Apple's");
        }
        if (!ok) {
            const char *name = source;
            setsrc(object, 1, &name, NULL);
            comp(object);
            getiv(object, GL_COMPILE_STATUS, &ok);
            if (!ok) {
                char compile_log[600] = "";
                ((PFNGLGETSHADERINFOLOGPROC)g_gl_functions[find_gl_function("glGetShaderInfoLog")])(
                    object, sizeof compile_log, NULL, compile_log);
                LOG_WARNING("gl: shader fails: %.300s", compile_log);
            }
        }
    } else if (upgrade) {
        comp(object);
    }
    free(source);
}

static int driver_is_newer_than_mac(void) {
    static int is_newer = -1;
    if (is_newer < 0) {
        GLint major = 0, minor = 0;
        glGetIntegerv(GL_MAJOR_VERSION, &major);
        glGetIntegerv(GL_MINOR_VERSION, &minor);
        if (!major) {
            return 0;
        }
        is_newer = major > 4 || (major == 4 && minor > 1);
    }
    return is_newer;
}

static MAC const GLubyte *hook_gl_get_string(GLenum name) {
    static char version[300];
    if (name == GL_VERSION && driver_is_newer_than_mac()) {
        snprintf(version, sizeof version, "4.1 (%s)", (const char *)glGetString(GL_VERSION));
        return (const GLubyte *)version;
    }
    if (name == GL_SHADING_LANGUAGE_VERSION && driver_is_newer_than_mac()) {
        return (const GLubyte *)"4.10";
    }
    return glGetString(name);
}

static MAC void hook_gl_get_integerv(GLenum name, GLint *value) {
    glGetIntegerv(name, value);
    if (name == GL_MAJOR_VERSION && driver_is_newer_than_mac()) {
        *value = 4;
    } else if (name == GL_MINOR_VERSION && driver_is_newer_than_mac()) {
        *value = 1;
    }
}

static MAC const GLubyte *hook_gl_get_stringi(GLenum name, GLuint i) {
    static const char *const mac_extensions[] = {
        "GL_ARB_blend_func_extended",
        "GL_ARB_draw_buffers_blend",
        "GL_ARB_draw_indirect",
        "GL_ARB_ES2_compatibility",
        "GL_ARB_explicit_attrib_location",
        "GL_ARB_gpu_shader_fp64",
        "GL_ARB_gpu_shader5",
        "GL_ARB_instanced_arrays",
        "GL_ARB_internalformat_query",
        "GL_ARB_occlusion_query2",
        "GL_ARB_sample_shading",
        "GL_ARB_sampler_objects",
        "GL_ARB_separate_shader_objects",
        "GL_ARB_shader_bit_encoding",
        "GL_ARB_shader_subroutine",
        "GL_ARB_shading_language_include",
        "GL_ARB_tessellation_shader",
        "GL_ARB_texture_buffer_object_rgb32",
        "GL_ARB_texture_cube_map_array",
        "GL_ARB_texture_gather",
        "GL_ARB_texture_query_lod",
        "GL_ARB_texture_rgb10_a2ui",
        "GL_ARB_texture_storage",
        "GL_ARB_texture_swizzle",
        "GL_ARB_timer_query",
        "GL_ARB_transform_feedback2",
        "GL_ARB_transform_feedback3",
        "GL_ARB_vertex_attrib_64bit",
        "GL_ARB_vertex_type_2_10_10_10_rev",
        "GL_ARB_viewport_array",
        "GL_EXT_framebuffer_multisample_blit_scaled",
        "GL_EXT_texture_compression_s3tc",
        "GL_EXT_texture_filter_anisotropic",
        "GL_EXT_texture_sRGB_decode",
        "GL_ATI_texture_mirror_once",
        "GL_NV_texture_barrier",
    };
    const GLubyte *extension = ((PFNGLGETSTRINGIPROC)g_gl_functions[find_gl_function("glGetStringi")])(name, i);
    if (!extension || name != GL_EXTENSIONS) {
        return extension;
    }
    for (size_t k = 0; k < sizeof mac_extensions / sizeof *mac_extensions; k++) {
        if (!strcmp((const char *)extension, mac_extensions[k])) {
            return extension;
        }
    }
    return (const GLubyte *)"GL_macload_hidden";
}

typedef struct {
    int refs, color, alpha, depth, stencil, double_buffered, samples, profile;
} PixelFormat;

typedef struct GlContext {
    HGLRC handle;
    int refs;
    PixelFormat *pixel_format;
    HDC dc;
    int params[1024 / 4];
    int interval;
    CRITICAL_SECTION lock;
    uint32_t connection_id, window_id, surface_id;
    int dirty;
} GlContext;

static int64_t g_video_memory;
static DWORD g_context_slot = TLS_OUT_OF_INDEXES;
static PFNWGLCREATECONTEXTATTRIBSARBPROC real_create_context;
static PFNWGLCHOOSEPIXELFORMATARBPROC real_choose_pixel_format;
static PFNWGLSWAPINTERVALEXTPROC real_swap_interval;

static void load_windows_opengl(void) {
    static SRWLOCK lock = SRWLOCK_INIT;
    static int done;
    AcquireSRWLockExclusive(&lock);
    if (!done) {
        done = 1;
        g_context_slot = TlsAlloc();
        create_game_window();
        HWND window = CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 8, 8, 0, 0, 0, 0);
        HDC device_context = GetDC(window);
        PIXELFORMATDESCRIPTOR format_info = {
            sizeof format_info, 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER, PFD_TYPE_RGBA, 32};
        format_info.cDepthBits = 24;
        format_info.cStencilBits = 8;
        SetPixelFormat(device_context, ChoosePixelFormat(device_context, &format_info), &format_info);
        HGLRC gl_handle = wglCreateContext(device_context);
        wglMakeCurrent(device_context, gl_handle);
        real_create_context = (void *)wglGetProcAddress("wglCreateContextAttribsARB");
        real_choose_pixel_format = (void *)wglGetProcAddress("wglChoosePixelFormatARB");
        real_swap_interval = (void *)wglGetProcAddress("wglSwapIntervalEXT");
        snprintf(g_gpu_name, sizeof g_gpu_name, "%s, %s", (const char *)glGetString(GL_RENDERER),
                 (const char *)glGetString(GL_VERSION));
        LOG_INFO("gl: Windows driver: %s, %s", (const char *)glGetString(GL_RENDERER),
                 (const char *)glGetString(GL_VERSION));
        {
            GLint memory_info[4] = {0};
            glGetIntegerv(0x9047, memory_info);
            if (!memory_info[0]) {
                glGetIntegerv(0x87FC, memory_info);
            }
            while (glGetError())
                ;
            if (memory_info[0] > 0) {
                g_video_memory = (int64_t)memory_info[0] * 1024;
            }
            LOG_INFO("gl: %lld MB of graphics memory", (long long)(g_video_memory >> 20));
        }
        HMODULE module = GetModuleHandleW(L"opengl32.dll");
        int count = 0;
        for (int i = 0; i < GL_FUNCTION_COUNT; i++) {
            void *data = (void *)wglGetProcAddress(g_gl_names[i]);
            if (!data || (uintptr_t)data <= 3 || data == (void *)-1) {
                data = (void *)GetProcAddress(module, g_gl_names[i]);
            }
            g_gl_functions[i] = data;
            count += data != NULL;
        }
        install_texture_filter((void **)g_gl_functions, find_gl_function);
        install_picture_hooks((void **)g_gl_functions, find_gl_function);
        install_texture_hooks((void **)g_gl_functions, find_gl_function);
        LOG_INFO("gl: %d of %d functions available", count, GL_FUNCTION_COUNT);
        wglMakeCurrent(0, 0);
        wglDeleteContext(gl_handle);
        ReleaseDC(window, device_context);
        DestroyWindow(window);
    }
    ReleaseSRWLockExclusive(&lock);
}

static int attribute_has_value(int attribute) {
    switch (attribute) {
        case 7:
        case 8:
        case 11:
        case 12:
        case 13:
        case 14:
        case 50:
        case 54:
        case 55:
        case 56:
        case 70:
        case 84:
        case 99:
        case 120:
        case 128:
            return 1;
    }
    return 0;
}

static MAC int hook_choose_pixel_format(const int *attributes, PixelFormat **out, int *count_out) {
    load_windows_opengl();
    PixelFormat *format = calloc(1, sizeof *format);
    format->refs = 1;
    format->color = 32;
    format->alpha = 8;
    format->depth = 24;
    format->stencil = 8;
    format->profile = 0x1000;
    for (; attributes && *attributes; attributes++) {
        int attribute = *attributes, value = attribute_has_value(attribute) ? *++attributes : 1;
        if (attribute == 8) {
            format->color = value;
        } else if (attribute == 11) {
            format->alpha = value;
        } else if (attribute == 12) {
            format->depth = value;
        } else if (attribute == 13) {
            format->stencil = value;
        } else if (attribute == 5) {
            format->double_buffered = 1;
        } else if (attribute == 56) {
            format->samples = value;
        } else if (attribute == 99) {
            format->profile = value;
        }
    }
    *out = format;
    if (count_out) {
        *count_out = 1;
    }
    LOG_INFO("gl: pixel format color %d depth %d stencil %d samples %d profile %#x", format->color, format->depth,
             format->stencil, format->samples, format->profile);
    return 0;
}

static MAC int hook_describe_pixel_format(PixelFormat *format, int screen, int attribute, int *value_out) {
    (void)screen;
    switch (attribute) {
        case 5:
            *value_out = format->double_buffered;
            break;
        case 8:
            *value_out = format->color;
            break;
        case 11:
            *value_out = format->alpha;
            break;
        case 12:
            *value_out = format->depth;
            break;
        case 13:
            *value_out = format->stencil;
            break;
        case 55:
            *value_out = format->samples > 0;
            break;
        case 56:
            *value_out = format->samples;
            break;
        case 70:
            *value_out = 0x00022600;
            break;
        case 73:
        case 76:
        case 80:
            *value_out = 1;
            break;
        case 84:
            *value_out = 1;
            break;
        case 99:
            *value_out = format->profile;
            break;
        case 128:
            *value_out = 1;
            break;
        default:
            *value_out = 0;
    }
    return 0;
}

static MAC PixelFormat *hook_retain_pixel_format(PixelFormat *format) {
    if (format) {
        InterlockedIncrement((LONG *)&format->refs);
    }
    return format;
}

static MAC void hook_release_pixel_format(PixelFormat *format) {
    if (format && !InterlockedDecrement((LONG *)&format->refs)) {
        free(format);
    }
}

static MAC int hook_destroy_pixel_format(PixelFormat *format) {
    hook_release_pixel_format(format);
    return 0;
}

static void APIENTRY log_gl_message(GLenum source, GLenum type, GLuint id, GLenum sev, GLsizei size,
                                    const GLchar *middle, const void *url_object) {
    (void)url_object;
    static GLuint seen[400];
    static int nanoseconds;
    if (sev == GL_DEBUG_SEVERITY_NOTIFICATION || type == GL_DEBUG_TYPE_PERFORMANCE) {
        return;
    }
    for (int i = 0; i < nanoseconds; i++) {
        if (seen[i] == (id ^ type << 16)) {
            return;
        }
    }
    if (nanoseconds < 400) {
        seen[nanoseconds++] = id ^ type << 16;
    }
    void *at[1] = {__builtin_return_address(0)};
    (void)at;
    LOG_WARNING("gl says (%s, source %#x, id %u): %.*s",
                type == GL_DEBUG_TYPE_ERROR                ? "ERROR"
                : type == GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR ? "undefined"
                : type == GL_DEBUG_TYPE_PORTABILITY        ? "portability"
                                                           : "other",
                source, id, (int)(size > 300 ? 300 : size), middle);
}

static MAC int hook_create_context(PixelFormat *format, GlContext *share, GlContext **out) {
    load_windows_opengl();
    if (!g_pixel_format) {
        int attributes[] = {WGL_DRAW_TO_WINDOW_ARB,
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
        UINT format_count = 0;
        if (!real_choose_pixel_format ||
            !real_choose_pixel_format(g_helper_dc, attributes, NULL, 1, &g_pixel_format, &format_count) ||
            !format_count) {
            stop_with_error("This PC's graphics card does not offer what Roblox needs (OpenGL 4.1).\n\nGraphics: %s",
                            g_gpu_name);
        }
        PIXELFORMATDESCRIPTOR format_info = {sizeof format_info, 1};
        DescribePixelFormat(g_helper_dc, g_pixel_format, sizeof format_info, &format_info);
        SetPixelFormat(g_helper_dc, g_pixel_format, &format_info);
    }
    int core = format->profile != 0x1000;
    int attributes[12] = {WGL_CONTEXT_MAJOR_VERSION_ARB,
                          core ? 4 : 2,
                          WGL_CONTEXT_MINOR_VERSION_ARB,
                          1,
                          core ? WGL_CONTEXT_PROFILE_MASK_ARB : 0,
                          WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
                          0};
    if (getenv("ROBLOX_GL_DEBUG")) {
        attributes[6] = WGL_CONTEXT_FLAGS_ARB;
        attributes[7] = WGL_CONTEXT_DEBUG_BIT_ARB;
        attributes[8] = 0;
    }
    HGLRC gl_handle =
        real_create_context ? real_create_context(g_helper_dc, share ? share->handle : NULL, attributes) : NULL;
    if (!gl_handle) {
        if (core) {
            stop_with_error(
                "This PC's graphics driver does not offer OpenGL 4.1, which Roblox needs.\n\nGraphics: %s\n\nUpdate "
                "the graphics driver from the maker's site (Intel, AMD or NVIDIA). Intel graphics need to be HD 5500 "
                "(2015) or newer.",
                g_gpu_name);
        }
        LOG_ERROR("gl: context creation failed (%lu)", GetLastError());
        return 10004;
    }
    if (getenv("ROBLOX_GL_DEBUG")) {
        wglMakeCurrent(g_helper_dc, gl_handle);
        PFNGLDEBUGMESSAGECALLBACKPROC set_debug_callback = (void *)wglGetProcAddress("glDebugMessageCallback");
        if (set_debug_callback) {
            set_debug_callback(log_gl_message, NULL);
            glEnable(GL_DEBUG_OUTPUT);
            glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        }
        wglMakeCurrent(0, 0);
    }
    GlContext *context = calloc(1, sizeof *context);
    context->handle = gl_handle;
    context->refs = 1;
    context->pixel_format = hook_retain_pixel_format(format);
    context->dc = g_helper_dc;
    context->interval = 1;
    InitializeCriticalSection(&context->lock);
    *out = context;
    LOG_INFO("gl: created an OpenGL %s context", core ? "4.1 core" : "2.1");
    return 0;
}

static MAC GlContext *hook_get_current_context(void) {
    return g_context_slot == TLS_OUT_OF_INDEXES ? NULL : TlsGetValue(g_context_slot);
}

static MAC int hook_set_current_context(GlContext *context) {
    load_windows_opengl();
    if (!wglMakeCurrent(context ? context->dc : 0, context ? context->handle : 0) && context) {
        LOG_ERROR("gl: wglMakeCurrent failed (%lu)", GetLastError());
        return 10009;
    }
    TlsSetValue(g_context_slot, context);
    if (context && real_swap_interval) {
        real_swap_interval(context->interval);
    }
    return 0;
}

static MAC GlContext *hook_retain_context(GlContext *context) {
    if (context) {
        InterlockedIncrement((LONG *)&context->refs);
    }
    return context;
}

static MAC void hook_release_context(GlContext *context) {
    if (!context || InterlockedDecrement((LONG *)&context->refs)) {
        return;
    }
    if (hook_get_current_context() == context) {
        hook_set_current_context(NULL);
    }
    wglDeleteContext(context->handle);
    hook_release_pixel_format(context->pixel_format);
    DeleteCriticalSection(&context->lock);
    free(context);
}

static MAC int hook_destroy_context(GlContext *context) {
    hook_release_context(context);
    return 0;
}

static MAC int hook_set_surface(GlContext *context, uint32_t connection_id, uint32_t window_id, uint32_t surface_id) {
    LOG_INFO("gl: attach context to window %u surface %u", window_id, surface_id);
    context->connection_id = connection_id;
    context->window_id = window_id;
    context->surface_id = surface_id;
    if (!window_id) {
        return 0;
    }
    if (!g_game_window) {
        g_mac_window_id = window_id;

        uint64_t windows = objc_send(get_mac_app(), "windows", 0, 0, 0, 0);
        uint64_t size = windows ? objc_send(windows, "count", 0, 0, 0, 0) : 0;
        double best = 0;
        for (uint64_t i = 0; i < size; i++) {
            uint64_t mac_window = objc_send(windows, "objectAtIndex:", i, 0, 0, 0);
            int64_t window_number = (int64_t)objc_send(mac_window, "windowNumber", 0, 0, 0, 0);
            NSRect rect = objc_send_rect(mac_window, "frame");
            if (window_number == window_id) {
                g_mac_window = mac_window;
                break;
            }
            if (window_number <= 0 && rect.w * rect.h > best) {
                best = rect.w * rect.h;
                g_mac_window = mac_window;
            }
        }
        if (g_mac_window) {
            NSRect rect = objc_send_rect(objc_send(g_mac_window, "contentView", 0, 0, 0, 0), "frame");
            LOG_INFO("window: macOS content view is %.0fx%.0f", rect.w, rect.h);
            if (rect.w >= 64 && rect.h >= 64) {
                g_client_width = (int)rect.w;
                g_client_height = (int)rect.h;
            }
            uint64_t title = objc_send(g_mac_window, "title", 0, 0, 0, 0);
            const char *text = title ? (const char *)objc_send(title, "UTF8String", 0, 0, 0, 0) : NULL;
            if (text && *text) {
                snprintf(g_window_title, sizeof g_window_title, "%s", text);
            }
        } else {
            LOG_WARNING("window: no NSWindow with number %u", window_id);
        }
        PostThreadMessageW(g_ui_thread_id, WM_CREATE_GAME_WINDOW, 0, 0);
        WaitForSingleObject(g_ui_ready, 10000);
    }
    context->dc = g_game_dc;
    if (hook_get_current_context() == context) {
        hook_set_current_context(context);
    }
    return 0;
}

static MAC int hook_get_surface(GlContext *context, uint32_t *connection_id, uint32_t *window_id,
                                uint32_t *surface_id) {
    if (connection_id) {
        *connection_id = context->connection_id;
    }
    if (window_id) {
        *window_id = context->window_id;
    }
    if (surface_id) {
        *surface_id = context->surface_id;
    }
    return 0;
}

static MAC int hook_clear_drawable(GlContext *context) {
    context->dc = g_helper_dc;
    if (hook_get_current_context() == context) {
        wglMakeCurrent(context->dc, context->handle);
    }
    return 0;
}

static MAC int hook_update_context(GlContext *context) {
    if (context->window_id == g_mac_window_id && g_game_window && g_mac_window && !g_resizing_from_windows &&
        current_thread()->kind == 0) {
        NSRect rect = objc_send_rect(objc_send(g_mac_window, "contentView", 0, 0, 0, 0), "frame");
        if (rect.w >= 64 && rect.h >= 64 && ((int)rect.w != g_client_width || (int)rect.h != g_client_height)) {
            PostMessageW(g_game_window, WM_FIT_TO_APP, (WPARAM)rect.w, (LPARAM)rect.h);
        }
    }
    return 0;
}

static volatile LONG64 g_last_frame_time;

static DWORD WINAPI stall_watch_thread(LPVOID context) {
    (void)context;
    LONG64 seen = 0;
    for (;;) {
        Sleep(20);
        LONG64 last_frame = g_last_frame_time;
        if (last_frame && last_frame != seen && (LONG64)GetTickCount64() - last_frame > 120) {
            seen = last_frame;
            LOG_WARNING("stall: no frame for %lld ms", (long long)(GetTickCount64() - last_frame));
            dump_all_threads();
        }
    }
    return 0;
}

static MAC int hook_flush_drawable(GlContext *context) {
    {
        static LONG on;
        if (getenv("ROBLOX_REPORT_STALLS") && !InterlockedExchange(&on, 1)) {
            CloseHandle(CreateThread(0, 0, stall_watch_thread, 0, 0, 0));
        }
    }
    g_last_frame_time = (LONG64)GetTickCount64();
    {
        static int frame_count = -1;
        static LONG value;
        if (frame_count < 0) {
            frame_count = getenv("ROBLOX_TEST_FAULT") ? atoi(getenv("ROBLOX_TEST_FAULT")) : 0;
        }
        if (frame_count && InterlockedIncrement(&value) == 300) {
            run_fault_test(frame_count);
        }
    }
    static LONG frames;
    if (InterlockedIncrement(&frames) == 1) {
        LOG_INFO("gl: first frame presented");
        signal_launcher(0);
    }
    static LARGE_INTEGER frequency, started, last;
    static int count;
    static double worst;
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    if (!frequency.QuadPart) {
        QueryPerformanceFrequency(&frequency);
        started = last = counter;
    }
    double milliseconds = (counter.QuadPart - last.QuadPart) * 1000.0 / frequency.QuadPart,
           elapsed = (counter.QuadPart - started.QuadPart) / (double)frequency.QuadPart;
    last = counter;
    count++;
    if (milliseconds > worst) {
        worst = milliseconds;
    }
    if (milliseconds > 200 && count > 1) {
        LOG_INFO("speed: a %.0f ms stall", milliseconds);
    }
    if (elapsed >= 5) {
        report_speed(count / elapsed, worst);
        count = 0;
        worst = 0;
        started = counter;
    }
    SwapBuffers(context->dc);
    return 0;
}

static MAC int hook_set_parameter(GlContext *context, int parameter, const int *values) {
    if (parameter == 222) {
        LOG_INFO("gl: swap interval %d asked", *values);
        context->interval = *values;
        if (hook_get_current_context() == context && real_swap_interval) {
            real_swap_interval(*values);
        }
    } else if (parameter >= 0 && parameter < 1024) {
        context->params[parameter / 4] = *values;
    }
    return 0;
}

static MAC int hook_get_parameter(GlContext *context, int parameter, int *value_out) {
    if (parameter == 222) {
        *value_out = context->interval;
    } else if (parameter == 309) {
        *value_out = 0x00022600;
    } else if (parameter == 310 || parameter == 311) {
        *value_out = 1;
    } else {
        *value_out = parameter >= 0 && parameter < 1024 ? context->params[parameter / 4] : 0;
    }
    return 0;
}

static MAC int hook_lock_context(GlContext *context) {
    EnterCriticalSection(&context->lock);
    return 0;
}

static MAC int hook_unlock_context(GlContext *context) {
    LeaveCriticalSection(&context->lock);
    return 0;
}

static MAC PixelFormat *hook_get_pixel_format(GlContext *context) {
    return context->pixel_format;
}

static MAC int hook_set_virtual_screen(GlContext *context, int screen) {
    (void)context;
    (void)screen;
    return 0;
}

static MAC int hook_get_virtual_screen(GlContext *context, int *screen_out) {
    (void)context;
    *screen_out = 0;
    return 0;
}

static MAC int hook_enable(GlContext *context, int error) {
    (void)context;
    (void)error;
    return 0;
}

static MAC int hook_is_enabled(GlContext *context, int error, int *value_out) {
    (void)context;
    (void)error;
    *value_out = 0;
    return 0;
}

static MAC int hook_query_renderer_info(uint32_t mask, void **renderer_out, int *count_out) {
    (void)mask;
    *renderer_out = malloc(16);
    *count_out = 1;
    return 0;
}

static MAC int hook_describe_renderer(void *renderer, int i, int property, int *value_out) {
    (void)renderer;
    (void)i;
    switch (property) {
        case 70:
            *value_out = 0x00022600;
            break;
        case 73:
        case 80:
        case 128:
            *value_out = 1;
            break;
        case 84:
            *value_out = 1;
            break;
        case 120:
        case 121:
            *value_out = 2000000000;
            break;
        case 131:
        case 132:
            *value_out = 4096;
            break;
        case 133:
            *value_out = 4;
            break;
        default:
            *value_out = 0;
    }
    return 0;
}

static MAC int hook_destroy_renderer_info(void *renderer) {
    free(renderer);
    return 0;
}

static MAC void hook_get_version(int *major, int *minor) {
    if (major) {
        *major = 1;
    }
    if (minor) {
        *minor = 4;
    }
}

static MAC int hook_add_surface(uint32_t connection_id, uint32_t window_id, uint32_t *surface_id) {
    (void)connection_id;
    (void)window_id;
    static uint32_t count;
    *surface_id = ++count;
    return 0;
}

static MAC NSPoint hook_pointer_position(void) {
    int use_event_position = g_in_mouse_event && current_thread()->kind == 0;
    return (NSPoint){g_window_origin_x + (use_event_position ? g_event_x : g_pointer_x),
                     g_window_origin_y + (use_event_position ? g_event_y : g_pointer_y)};
}

static MAC int hook_associate_pointer(int on) {
    InterlockedIncrement(on ? &g_unlock_count : &g_lock_count);
    if (g_pointer_locked != !on) {
        g_pointer_locked = !on;
        if (g_game_window) {
            PostMessageW(g_game_window, WM_UPDATE_POINTER_LOCK, 0, 0);
        }
    }
    return 0;
}

static MAC uint8_t hook_key_state(int source, uint16_t k) {
    (void)source;
    return k < 256 && g_keys_down[k];
}

static MAC int hook_associate_pointer_connection(uint32_t connection_id, int on) {
    (void)connection_id;
    return hook_associate_pointer(on);
}

static MAC int hook_move_pointer(NSPoint point) {
    int x = (int)floor(point.x - g_window_origin_x + 0.5), y = (int)floor(point.y - g_window_origin_y + 0.5);
    InterlockedIncrement(&g_warp_count);
    InterlockedAdd(&g_ignored_moves, 4);
    {
        NSPoint position = hook_pointer_position();
        g_warp_delta_x += x - (position.x - g_window_origin_x);
        g_warp_delta_y += y - (position.y - g_window_origin_y);
        if (g_in_mouse_event) {
            g_event_x = x;
            g_event_y = y;
        }
    }
    g_pointer_x = x;
    g_pointer_y = y;
    if (g_game_window) {
        PostMessageW(g_game_window, WM_MOVE_POINTER, (WPARAM)(intptr_t)x, (LPARAM)y);
    }
    return 0;
}

void log_input_state(void) {
    LONG locks = InterlockedExchange(&g_lock_count, 0), unlocks = InterlockedExchange(&g_unlock_count, 0),
         index = InterlockedExchange(&g_warp_count, 0);
    if (locks || index) {
        LOG_INFO("input: pointer lock on %ld, off %ld, warps %ld", locks, unlocks, index);
    }
}

static MAC int hook_move_pointer_connection(uint32_t connection_id, NSPoint point) {
    (void)connection_id;
    return hook_move_pointer(point);
}

static MAC int hook_hide_pointer(uint32_t connection_id) {
    (void)connection_id;
    if (!g_pointer_hidden) {
        LOG_INFO("pointer: hidden");
    }
    g_pointer_hidden = 1;
    if (g_game_window) {
        PostMessageW(g_game_window, WM_UPDATE_POINTER_LOCK, 0, 0);
    }
    return 0;
}

static MAC int hook_show_pointer(uint32_t connection_id) {
    (void)connection_id;
    if (g_pointer_hidden) {
        LOG_INFO("pointer: shown");
    }
    g_pointer_hidden = 0;
    if (g_game_window) {
        PostMessageW(g_game_window, WM_UPDATE_POINTER_LOCK, 0, 0);
    }
    return 0;
}

static uint64_t real_delta_x, real_delta_y, real_button_number;

static MAC double hook_event_delta_x(uint64_t self, uint64_t sel) {
    return g_in_mouse_event && current_thread()->kind == 0
               ? g_event_delta_x
               : ((MAC double (*)(uint64_t, uint64_t))real_delta_x)(self, sel);
}

static MAC double hook_event_delta_y(uint64_t self, uint64_t sel) {
    return g_in_mouse_event && current_thread()->kind == 0
               ? g_event_delta_y
               : ((MAC double (*)(uint64_t, uint64_t))real_delta_y)(self, sel);
}

static MAC int64_t hook_event_button_number(uint64_t self, uint64_t sel) {
    return g_in_mouse_event && current_thread()->kind == 0
               ? g_event_button
               : ((MAC int64_t (*)(uint64_t, uint64_t))real_button_number)(self, sel);
}

static uint64_t real_add_cursor_rect, g_cursor_hash;

static HCURSOR convert_cursor(uint64_t current) {
    uint64_t image = objc_send(current, "image", 0, 0, 0, 0), reps = objc_send(image, "representations", 0, 0, 0, 0);
    if (!objc_send(reps, "count", 0, 0, 0, 0)) {
        return NULL;
    }
    uint64_t representation = objc_send(reps, "objectAtIndex:", 0, 0, 0, 0);
    if (!(objc_send(representation, "isKindOfClass:", objc_class("NSBitmapImageRep"), 0, 0, 0) & 0xFF)) {
        return NULL;
    }
    int w = (int)objc_send(representation, "pixelsWide", 0, 0, 0, 0),
        h = (int)objc_send(representation, "pixelsHigh", 0, 0, 0, 0),
        row_bytes = (int)objc_send(representation, "bytesPerRow", 0, 0, 0, 0);
    const uint8_t *pixels = (const uint8_t *)objc_send(representation, "bitmapData", 0, 0, 0, 0);
    if (!pixels || objc_send(representation, "samplesPerPixel", 0, 0, 0, 0) != 4 || w < 1 || h < 1 || w > 256 ||
        h > 256) {
        return NULL;
    }
    typedef MAC NSPoint (*PointFunction)(uint64_t, uint64_t);
    NSPoint point = ((PointFunction)objc_msg_send_address)(current, objc_selector("hotSpot"));
    BITMAPV5HEADER bitmap_info = {.bV5Size = sizeof bitmap_info,
                                  .bV5Width = w,
                                  .bV5Height = -h,
                                  .bV5Planes = 1,
                                  .bV5BitCount = 32,
                                  .bV5Compression = BI_BITFIELDS,
                                  .bV5RedMask = 0xFF0000,
                                  .bV5GreenMask = 0xFF00,
                                  .bV5BlueMask = 0xFF,
                                  .bV5AlphaMask = 0xFF000000};
    void *bits = NULL;
    HDC device_context = GetDC(NULL);
    HBITMAP color_bitmap = CreateDIBSection(device_context, (BITMAPINFO *)&bitmap_info, DIB_RGB_COLORS, &bits, NULL, 0);
    ReleaseDC(NULL, device_context);
    if (!color_bitmap) {
        return NULL;
    }
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            const uint8_t *bytes = pixels + y * row_bytes + x * 4;
            ((uint32_t *)bits)[y * w + x] =
                (uint32_t)bytes[3] << 24 | (uint32_t)bytes[0] << 16 | (uint32_t)bytes[1] << 8 | bytes[2];
        }
    }
    g_cursor_hash = 14695981039346656037ull ^ (uint64_t)point.x << 8 ^ (uint64_t)point.y;
    for (int i = 0; i < w * h; i++) {
        g_cursor_hash = (g_cursor_hash ^ ((uint32_t *)bits)[i]) * 1099511628211ull;
    }
    uint8_t *none = calloc((size_t)((w + 15) / 16 * 2) * h, 1);
    HBITMAP mask = CreateBitmap(w, h, 1, 1, none);
    free(none);
    ICONINFO icon_info = {FALSE, (DWORD)point.x, (DWORD)point.y, mask, color_bitmap};
    HCURSOR cursor = (HCURSOR)CreateIconIndirect(&icon_info);
    DeleteObject(color_bitmap);
    DeleteObject(mask);
    {
        static int count;
        static uint64_t lasth;
        if (g_cursor_hash != lasth && count++ < 40) {
            lasth = g_cursor_hash;
            int left = w, top_edge = h, right = 0, bottom_edge = 0;
            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    if (pixels[y * row_bytes + x * 4 + 3] > 32) {
                        if (x < left) {
                            left = x;
                        }
                        if (x > right) {
                            right = x;
                        }
                        if (y < top_edge) {
                            top_edge = y;
                        }
                        if (y > bottom_edge) {
                            bottom_edge = y;
                        }
                    }
                }
            }
            LOG_INFO("pointer: app image %dx%d, hot spot %.0f,%.0f, drawn %d,%d-%d,%d%s", w, h, point.x, point.y, left,
                     top_edge, right, bottom_edge, cursor ? "" : " (failed)");
            if (getenv("ROBLOX_SAVE_CURSORS")) {
                char dump_path[64];
                snprintf(dump_path, sizeof dump_path, "build/cur%02d_%dx%d.rgba", count, w, h);
                FILE *file = fopen(dump_path, "wb");
                for (int y = 0; file && y < h; y++) {
                    fwrite(pixels + y * row_bytes, 4, w, file);
                }
                if (file) {
                    fclose(file);
                }
            }
        }
    }
    return cursor;
}

static MAC void hook_add_cursor_rect(uint64_t self, uint64_t sel, NSRect rect, uint64_t current) {
    static uint64_t shown = ~0ull;
    g_cursor_hash = 0;
    int whole = rect.w * rect.h >= 0.5 * g_client_width * g_client_height;
    HCURSOR cursor = whole ? convert_cursor(current) : NULL;
    if (getenv("ROBLOX_SAVE_CURSORS")) {
        LOG_INFO(
            "pointer: %s asks for %#llx over %.0fx%.0f: %s",
            (const char *)((MacFunction1)find_mac_function("/usr/lib/libobjc.A.dylib", "_object_getClassName"))(self),
            (unsigned long long)current, rect.w, rect.h, cursor ? "picture" : "no picture");
    }
    if (cursor && g_cursor_hash != shown && g_game_window) {
        shown = g_cursor_hash;
        PostMessageW(g_game_window, WM_CHANGE_CURSOR, (WPARAM)cursor, 0);
    } else if (cursor) {
        DestroyCursor(cursor);
    }
    ((MAC void (*)(uint64_t, uint64_t, NSRect, uint64_t))real_add_cursor_rect)(self, sel, rect, current);
}

static MAC int64_t hook_max_frames_per_second(uint64_t self, uint64_t sel) {
    (void)self;
    (void)sel;
    static int value;
    if (!value) {
        const char *text = getenv("ROBLOX_REPORTED_FPS");
        value = text ? atoi(text) : 1000;
    }
    return value;
}

void install_screen_hooks(void) {
    static int done;
    if (done++) {
        return;
    }
    ((MacFunction4)find_mac_function("/usr/lib/libobjc.A.dylib", "_class_replaceMethod"))(
        objc_class("NSScreen"), objc_selector("maximumFramesPerSecond"), (uint64_t)hook_max_frames_per_second,
        (uint64_t)"q@:");
}

static uint64_t real_next_event;

static MAC uint64_t hook_next_event(uint64_t self, uint64_t sel, uint64_t mask, uint64_t until, uint64_t mode,
                                    int dequeue) {
    int release_type = g_active_press == EVENT_LEFT_DOWN    ? EVENT_LEFT_UP
                       : g_active_press == EVENT_RIGHT_DOWN ? EVENT_RIGHT_UP
                       : g_active_press == EVENT_OTHER_DOWN ? EVENT_OTHER_UP
                                                            : 0;
    if (release_type && current_thread()->kind == 0 && (mask >> release_type & 1)) {
        static int told;
        if (told++ < 20) {
            LOG_INFO("input: AppKit waits for the release of a press at %d,%d; released", g_event_x, g_event_y);
        }
        return ((MAC uint64_t (*)(uint64_t, uint64_t, uint64_t, NSPoint, uint64_t, double, int64_t, uint64_t, int64_t,
                                  int64_t, float))objc_msg_send_address)(
            objc_class("NSEvent"),
            objc_selector(
                "mouseEventWithType:location:modifierFlags:timestamp:windowNumber:context:eventNumber:clickCount:"
                "pressure:"),
            (uint64_t)release_type, (NSPoint){g_event_x, (double)g_client_height - g_event_y}, 0,
            (double)mach_time_now() / 1e9, (int64_t)objc_send(g_mac_window, "windowNumber", 0, 0, 0, 0), 0, 0, 1, 0.0f);
    }
    return ((MAC uint64_t (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, int))real_next_event)(
        self, sel, mask, until, mode, dequeue);
}

static void install_event_hooks(void) {
    static int done;
    if (done++) {
        return;
    }
    uint64_t replace_method = find_mac_function("/usr/lib/libobjc.A.dylib", "_class_replaceMethod"),
             event_class = objc_class("NSEvent");
    real_delta_x = ((MacFunction4)replace_method)(event_class, objc_selector("deltaX"), (uint64_t)hook_event_delta_x,
                                                  (uint64_t)"d@:");
    real_delta_y = ((MacFunction4)replace_method)(event_class, objc_selector("deltaY"), (uint64_t)hook_event_delta_y,
                                                  (uint64_t)"d@:");
    real_button_number = ((MacFunction4)replace_method)(event_class, objc_selector("buttonNumber"),
                                                        (uint64_t)hook_event_button_number, (uint64_t)"q@:");
    real_next_event = ((MacFunction4)replace_method)(objc_class("NSApplication"),
                                                     objc_selector("nextEventMatchingMask:untilDate:inMode:dequeue:"),
                                                     (uint64_t)hook_next_event, (uint64_t)"@@:Q@@c");
    {
        uint64_t value = objc_class("NSView"),
                 method = ((MacFunction2)find_mac_function("/usr/lib/libobjc.A.dylib", "_class_getInstanceMethod"))(
                     value, objc_selector("addCursorRect:cursor:"));
        real_add_cursor_rect =
            ((MacFunction1)find_mac_function("/usr/lib/libobjc.A.dylib", "_method_getImplementation"))(method);
        ((MacFunction4)replace_method)(value, objc_selector("addCursorRect:cursor:"), (uint64_t)hook_add_cursor_rect,
                                       (uint64_t)"v@:{CGRect=dddd}@");
        if (g_mac_window) {
            objc_send(g_mac_window, "resetCursorRects", 0, 0, 0, 0);
        }
    }
}

static int64_t g_video_memory = 2ll << 30;

static MAC uint32_t hook_display_service(uint32_t id) {
    (void)id;
    return mach_iokit_port();
}

static MAC int hook_registry_properties(uint32_t entry, uint64_t *out, uint64_t alloc, uint32_t options) {
    (void)alloc;
    (void)options;
    if (entry != mach_iokit_port()) {
        return (int)0xE00002F0;
    }
    uint64_t k[1] = {((MacFunction3)find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFStringCreateWithCString"))(
        0, (uint64_t)"IOFBMemorySize", 0x08000100)};
    uint64_t values[1] = {
        ((MacFunction3)find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFNumberCreate"))(0, 4, (uint64_t)&g_video_memory)};
    uint64_t dictionary = ((MacFunction6)find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFDictionaryCreate"))(
        0, (uint64_t)k, (uint64_t)values, 1,
        find_mac_function(LIBRARY_CORE_FOUNDATION, "_kCFTypeDictionaryKeyCallBacks"),
        find_mac_function(LIBRARY_CORE_FOUNDATION, "_kCFTypeDictionaryValueCallBacks"));
    *out =
        ((MacFunction3)find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFDictionaryCreateMutableCopy"))(0, 0, dictionary);
    return 0;
}

static MAC int hook_cursor_location(uint32_t connection_id, NSPoint *location_out) {
    (void)connection_id;
    *location_out = hook_pointer_position();
    return 0;
}

void install_graphics_hooks(void) {
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSCurrentInputPointerPosition", hook_pointer_position);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLAssociateMouseAndMouseCursorPosition", hook_associate_pointer);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSAssociateMouseAndMouseCursorPosition",
                         hook_associate_pointer_connection);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLWarpMouseCursorPosition", hook_move_pointer);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSWarpCursorPosition", hook_move_pointer_connection);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSHideCursor", hook_hide_pointer);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSShowCursor", hook_show_pointer);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLEventSourceKeyState", hook_key_state);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLDisplayIOServicePort", hook_display_service);
    replace_mac_function("/System/Library/Frameworks/IOKit.framework/Versions/A/IOKit",
                         "_IORegistryEntryCreateCFProperties", hook_registry_properties);
    replace_mac_function(LIBRARY_SKY_LIGHT, "_SLSGetCurrentCursorLocation", hook_cursor_location);
    for (int i = 0; i < GL_FUNCTION_COUNT; i++) {
        char text[128];
        snprintf(text, sizeof text, "_%s", g_gl_names[i]);
        replace_mac_function(LIBRARY_GL, text, g_gl_wrappers[i]);
    }
    replace_mac_function(LIBRARY_GL, "_glCompileShader", hook_gl_compile_shader);
    replace_mac_function(LIBRARY_GL, "_glGetString", hook_gl_get_string);
    replace_mac_function(LIBRARY_GL, "_glGetIntegerv", hook_gl_get_integerv);
    replace_mac_function(LIBRARY_GL, "_glGetStringi", hook_gl_get_stringi);

    struct {
        const char *n;
        void *f;
    } h[] = {
        {"_CGLChoosePixelFormat", hook_choose_pixel_format},
        {"_CGLDescribePixelFormat", hook_describe_pixel_format},
        {"_CGLRetainPixelFormat", hook_retain_pixel_format},
        {"_CGLReleasePixelFormat", hook_release_pixel_format},
        {"_CGLDestroyPixelFormat", hook_destroy_pixel_format},
        {"_CGLCreateContext", hook_create_context},
        {"_CGLDestroyContext", hook_destroy_context},
        {"_CGLRetainContext", hook_retain_context},
        {"_CGLReleaseContext", hook_release_context},
        {"_CGLSetCurrentContext", hook_set_current_context},
        {"_CGLGetCurrentContext", hook_get_current_context},
        {"_CGLSetSurface", hook_set_surface},
        {"_CGLGetSurface", hook_get_surface},
        {"_CGLClearDrawable", hook_clear_drawable},
        {"_CGLUpdateContext", hook_update_context},
        {"_CGLFlushDrawable", hook_flush_drawable},
        {"_CGLSetParameter", hook_set_parameter},
        {"_CGLGetParameter", hook_get_parameter},
        {"_CGLLockContext", hook_lock_context},
        {"_CGLUnlockContext", hook_unlock_context},
        {"_CGLGetPixelFormat", hook_get_pixel_format},
        {"_CGLSetVirtualScreen", hook_set_virtual_screen},
        {"_CGLGetVirtualScreen", hook_get_virtual_screen},
        {"_CGLEnable", hook_enable},
        {"_CGLDisable", hook_enable},
        {"_CGLIsEnabled", hook_is_enabled},
        {"_CGLQueryRendererInfo", hook_query_renderer_info},
        {"_CGLDescribeRenderer", hook_describe_renderer},
        {"_CGLDestroyRendererInfo", hook_destroy_renderer_info},
        {"_CGLGetVersion", hook_get_version},
    };

    for (size_t i = 0; i < sizeof h / sizeof *h; i++) {
        replace_mac_function(LIBRARY_OPEN_GL, h[i].n, h[i].f);
    }
    replace_mac_function("/System/Library/PrivateFrameworks/SkyLight.framework/Versions/A/SkyLight", "_SLSAddSurface",
                         hook_add_surface);
}
