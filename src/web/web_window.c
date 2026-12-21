#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#define COBJMACROS
#include <WebView2.h>
#include "web.h"
#include "functions.h"
#include <objbase.h>
#include <windowsx.h>

static HANDLE g_thread_ready;
static HWND g_command_window;
volatile LONG g_web_unavailable;
#define WM_CMD (WM_APP + 20)

wchar_t *to_wide(const char *text) {
    if (!text) {
        text = "";
    }
    int count = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
    wchar_t *wide_text = malloc(count * 2);
    MultiByteToWideChar(CP_UTF8, 0, text, -1, wide_text, count);
    return wide_text;
}

char *to_utf8(const wchar_t *wide_text) {
    if (!wide_text) {
        wide_text = L"";
    }
    int count = WideCharToMultiByte(CP_UTF8, 0, wide_text, -1, NULL, 0, 0, 0);
    char *text = malloc(count);
    WideCharToMultiByte(CP_UTF8, 0, wide_text, -1, text, count, 0, 0);
    return text;
}

void free_cookies(Cookie *k) {
    free(k->name);
    SecureZeroMemory(k->value, wcslen(k->value) * 2);
    free(k->value);
    free(k->domain);
    free(k->path);
    free(k);
}

void send_web_command(WebCommand command) {
    WebCommand *copy = malloc(sizeof command);
    *copy = command;
    if (!PostMessageW(g_command_window, WM_CMD, 0, (LPARAM)copy)) {
        free(copy);
    }
}

typedef HRESULT (*EventFunction)(WebPage *w, void *a, void *b);

typedef struct EventHandler {
    const void *const *methods;
    volatile LONG refs;
    EventFunction function;
    WebPage *page;
    uint64_t context;
} EventHandler;

static HRESULT STDMETHODCALLTYPE handler_query_interface(EventHandler *handler, REFIID interface_id,
                                                         void **object_out) {
    static const IID agile = {0x94ea2b94, 0xe9cc, 0x49e0, {0xc0, 0xff, 0xee, 0x64, 0xca, 0x8f, 0x5b, 0x90}},
                     marshal = {3, 0, 0, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}};
    if (IsEqualIID(interface_id, &agile) || IsEqualIID(interface_id, &marshal)) {
        *object_out = NULL;
        return E_NOINTERFACE;
    }
    *object_out = handler;
    InterlockedIncrement(&handler->refs);
    return S_OK;
}

static ULONG STDMETHODCALLTYPE handler_add_ref(EventHandler *handler) {
    return InterlockedIncrement(&handler->refs);
}

static ULONG STDMETHODCALLTYPE handler_release(EventHandler *handler) {
    LONG value = InterlockedDecrement(&handler->refs);
    if (!value) {
        free(handler);
    }
    return value;
}

static uint64_t t_x;

static HRESULT STDMETHODCALLTYPE handler_invoke(EventHandler *handler, void *data, void *context) {
    uint64_t old_context = t_x;
    t_x = handler->context;
    HRESULT result = handler->function(handler->page, data, context);
    t_x = old_context;
    return result;
}

static const void *const g_handler_methods[4] = {handler_query_interface, handler_add_ref, handler_release,
                                                 handler_invoke};

static void *make_handler(WebPage *page, EventFunction function, uint64_t x) {
    EventHandler *handler = malloc(sizeof *handler);
    *handler = (EventHandler){g_handler_methods, 0, function, page, x};
    return handler;
}

#define GET_INTERFACE(T, o)                                                                \
    ({                                                                                     \
        T *found_interface = NULL;                                                         \
        if (o)                                                                             \
            IUnknown_QueryInterface((IUnknown *)(o), &IID_##T, (void **)&found_interface); \
        found_interface;                                                                   \
    })
#define TO_RESULT(p) ((HRESULT)(intptr_t)(p))

static ICoreWebView2Environment *g_environment;
static int g_environment_state;
static WebCommand *g_waiting_commands;
static Cookie *g_app_cookies;
static int g_old_cookies_removed;
static WebPage *g_live_pages[16];
static void run_web_command(WebCommand *c);
static void close_page_when_done(WebPage *w);

static void run_waiting_commands(WebCommand **list) {
    WebCommand *command = *list;
    *list = NULL;
    while (command) {
        WebCommand *copy = command->next;
        command->next = NULL;
        run_web_command(command);
        command = copy;
    }
}

static void queue_command(WebCommand **list, WebCommand *command) {
    while (*list) {
        list = &(*list)->next;
    }
    command->next = NULL;
    *list = command;
}

static void layout_page(WebPage *page) {
    if (!page->controller) {
        return;
    }
    RECT rect = {0, page->bar_height, page->current_rect.right - page->current_rect.left,
                 page->current_rect.bottom - page->current_rect.top};
    if (rect.bottom < rect.top) {
        rect.bottom = rect.top;
    }
    ICoreWebView2Controller_put_Bounds(page->controller, rect);
}

static RECT get_button_rect(WebPage *page, int back) {
    RECT rect;
    GetClientRect(page->window, &rect);
    int button_size = page->bar_height;
    return back ? (RECT){0, 0, button_size, button_size} : (RECT){rect.right - button_size, 0, rect.right, button_size};
}

static int find_button_at(WebPage *page, POINT point) {
    for (int i = 0; i < 2; i++) {
        RECT button_rect = get_button_rect(page, i);
        if (PtInRect(&button_rect, point) && (!i || page->can_back)) {
            return i + 1;
        }
    }
    return 0;
}

static void paint_bar(HWND window, WebPage *page) {
    PAINTSTRUCT paint;
    HDC device_context = BeginPaint(window, &paint);
    RECT rect;
    GetClientRect(window, &rect);
    int button_index = page->bar_height;
    HBRUSH background = CreateSolidBrush(RGB(25, 26, 31)), hot_brush = CreateSolidBrush(RGB(58, 60, 68));
    FillRect(device_context, &rect, background);
    if (button_index) {
        SetBkMode(device_context, TRANSPARENT);
        SetTextColor(device_context, RGB(240, 240, 244));
        HFONT font = CreateFontW(-button_index * 36 / 100, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, 0, 0, 0, CLEARTYPE_QUALITY, 0,
                                 L"Segoe UI"),
              old_font = SelectObject(device_context, font);
        RECT button_rect = {button_index + 8, 0, rect.right - button_index - 8, button_index};
        DrawTextW(device_context, page->bar_title, -1, &button_rect,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        HPEN cross_pen = CreatePen(PS_SOLID, button_index / 20 + 1, RGB(240, 240, 244)),
             old_pen = SelectObject(device_context, cross_pen);
        int cross_size = button_index / 7;
        for (int i = 0; i < 2; i++) {
            if (i && !page->can_back) {
                continue;
            }
            RECT text_rect = get_button_rect(page, i);
            int center_x = (text_rect.left + text_rect.right) / 2, center_y = button_index / 2;
            if (page->hot_button == i + 1) {
                FillRect(device_context, &text_rect, hot_brush);
            }
            if (!i) {
                MoveToEx(device_context, center_x - cross_size, center_y - cross_size, 0);
                LineTo(device_context, center_x + cross_size + 1, center_y + cross_size + 1);
                MoveToEx(device_context, center_x + cross_size, center_y - cross_size, 0);
                LineTo(device_context, center_x - cross_size - 1, center_y + cross_size + 1);
            } else {
                MoveToEx(device_context, center_x + cross_size / 2, center_y - cross_size, 0);
                LineTo(device_context, center_x - cross_size / 2, center_y);
                LineTo(device_context, center_x + cross_size / 2 + 1, center_y + cross_size + 1);
            }
        }
        SelectObject(device_context, old_pen);
        SelectObject(device_context, old_font);
        DeleteObject(cross_pen);
        DeleteObject(font);
    }
    DeleteObject(background);
    DeleteObject(hot_brush);
    EndPaint(window, &paint);
}

static LRESULT CALLBACK page_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    WebPage *page = (WebPage *)GetWindowLongPtrW(window, GWLP_USERDATA);
    if (!page) {
        return DefWindowProcW(window, message, wparam, lparam);
    }
    POINT point = {GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam)};
    switch (message) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            paint_bar(window, page);
            return 0;
        case WM_MOUSEMOVE:
        case WM_MOUSELEAVE: {
            int count = message == WM_MOUSEMOVE ? find_button_at(page, point) : 0;
            if (count != page->hot_button) {
                page->hot_button = count;
                InvalidateRect(window, NULL, FALSE);
                TRACKMOUSEEVENT tracking = {sizeof tracking, TME_LEAVE, window, 0};
                TrackMouseEvent(&tracking);
            }
            return 0;
        }
        case WM_LBUTTONDOWN:
            return 0;
        case WM_LBUTTONUP: {
            int count = find_button_at(page, point);
            if (count) {
                tell_main_thread((WebEvent){.kind = E_PRESS, .page = page, .x = count == 2});
            }
            return 0;
        }
        case WM_SETCURSOR:
            if (LOWORD(lparam) == HTCLIENT && (HWND)wparam == window) {
                SetCursor(LoadCursorW(0, (LPCWSTR)IDC_ARROW));
                return 1;
            }
            break;
        case WM_SETFOCUS:
            if (page->controller) {
                ICoreWebView2Controller_MoveFocus(page->controller, COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
            }
            return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

static int may_open_page(WebPage *page, const wchar_t *url, int kind, int type) {
    PageQuestion *question = calloc(1, sizeof *question);
    question->answered = CreateEventW(0, 1, 0, 0);
    question->answer = -1;
    LPWSTR from = NULL;
    if (page->view) {
        ICoreWebView2_get_Source(page->view, &from);
    }
    tell_main_thread((WebEvent){.kind = E_NAV,
                                .page = page,
                                .text = to_utf8(url),
                                .text2 = to_utf8(from),
                                .x = kind,
                                .y = type,
                                .question = question});
    CoTaskMemFree(from);
    for (DWORD started = GetTickCount(); question->answer < 0 && GetTickCount() - started < 10000;) {
        MsgWaitForMultipleObjectsEx(1, &question->answered, 50, QS_SENDMESSAGE, 0);
        MSG message;
        PeekMessageW(&message, 0, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
    }
    if (question->answer < 0) {
        LOG_WARNING("web: the app did not say whether a page may open");
    }
    return question->answer == 1;
}

static int is_web_address(const wchar_t *wide_text) {
    return !_wcsnicmp(wide_text, L"http:", 5) || !_wcsnicmp(wide_text, L"https:", 6) ||
           !_wcsnicmp(wide_text, L"about:", 6) || !_wcsnicmp(wide_text, L"data:", 5) ||
           !_wcsnicmp(wide_text, L"blob:", 5);
}

static HRESULT on_navigation_starting(WebPage *page, void *data, void *context) {
    (void)data;
    ICoreWebView2NavigationStartingEventArgs *event_args = context;
    LPWSTR wide_text = NULL;
    BOOL user = 0, post = 0;
    UINT64 id = 0;
    int frame = t_x == 1;
    ICoreWebView2NavigationStartingEventArgs_get_Uri(event_args, &wide_text);
    ICoreWebView2NavigationStartingEventArgs_get_IsUserInitiated(event_args, &user);
    ICoreWebView2NavigationStartingEventArgs_get_NavigationId(event_args, &id);
    ICoreWebView2HttpRequestHeaders *headers = NULL;
    ICoreWebView2NavigationStartingEventArgs_get_RequestHeaders(event_args, &headers);
    if (headers) {
        ICoreWebView2HttpRequestHeaders_Contains(headers, L"Content-Type", &post);
        ICoreWebView2HttpRequestHeaders_Release(headers);
    }
    if (!wide_text ||
        !may_open_page(page, wide_text, frame,
                       frame  ? -1
                       : post ? 1
                       : user ? 0
                              : -1) ||
        !is_web_address(wide_text)) {
        ICoreWebView2NavigationStartingEventArgs_put_Cancel(event_args, TRUE);
        const wchar_t *host_start = wide_text ? wcsstr(wide_text, L"//") : NULL;
        LOG_INFO("web: a %s of %.*ls was not opened", frame ? "frame" : "page",
                 host_start ? (int)wcscspn(host_start + 2, L"/?#") : 0, host_start ? host_start + 2 : L"");
    } else if (!frame) {
        page->navigation_id = id;
        tell_main_thread((WebEvent){.kind = E_START, .page = page, .text = to_utf8(wide_text)});
    }
    CoTaskMemFree(wide_text);
    return S_OK;
}

static HRESULT on_content_loading(WebPage *page, void *data, void *context) {
    (void)data;
    (void)context;
    tell_main_thread((WebEvent){.kind = E_COMMIT, .page = page});
    return S_OK;
}

static HRESULT on_state_changed(WebPage *page, void *data, void *context) {
    (void)context;
    ICoreWebView2 *view = data;
    LPWSTR wide_text = NULL, value_text = NULL;
    BOOL can_go_back = 0, can_go_forward = 0;
    ICoreWebView2_get_DocumentTitle(view, &wide_text);
    ICoreWebView2_get_Source(view, &value_text);
    ICoreWebView2_get_CanGoBack(view, &can_go_back);
    ICoreWebView2_get_CanGoForward(view, &can_go_forward);
    if (page->can_back != can_go_back) {
        page->can_back = can_go_back;
        if (page->window) {
            InvalidateRect(page->window, NULL, FALSE);
        }
    }
    tell_main_thread((WebEvent){.kind = E_TITLE,
                                .page = page,
                                .text = to_utf8(wide_text),
                                .text2 = to_utf8(value_text),
                                .x = can_go_back,
                                .y = can_go_forward});
    CoTaskMemFree(wide_text);
    CoTaskMemFree(value_text);
    return S_OK;
}

static HRESULT on_navigation_completed(WebPage *page, void *data, void *context) {
    ICoreWebView2NavigationCompletedEventArgs *event_args = context;
    BOOL ok = 0;
    COREWEBVIEW2_WEB_ERROR_STATUS error_status = 0;
    UINT64 id = 0;
    int http = 0;
    ICoreWebView2NavigationCompletedEventArgs_get_IsSuccess(event_args, &ok);
    ICoreWebView2NavigationCompletedEventArgs_get_WebErrorStatus(event_args, &error_status);
    ICoreWebView2NavigationCompletedEventArgs_get_NavigationId(event_args, &id);
    if (id != page->navigation_id) {
        return S_OK;
    }
    ICoreWebView2NavigationCompletedEventArgs2 *event_args2 =
        GET_INTERFACE(ICoreWebView2NavigationCompletedEventArgs2, event_args);
    if (event_args2) {
        ICoreWebView2NavigationCompletedEventArgs2_get_HttpStatusCode(event_args2, &http);
        ICoreWebView2NavigationCompletedEventArgs2_Release(event_args2);
    }
    on_state_changed(page, data, NULL);
    if (ok || http) {
        tell_main_thread((WebEvent){.kind = E_DONE, .page = page, .x = http});
    } else {
        tell_main_thread((WebEvent){.kind = E_BROKEN,
                                    .page = page,
                                    .x = error_status == COREWEBVIEW2_WEB_ERROR_STATUS_OPERATION_CANCELED       ? -999
                                         : error_status == COREWEBVIEW2_WEB_ERROR_STATUS_HOST_NAME_NOT_RESOLVED ? -1003
                                         : error_status == COREWEBVIEW2_WEB_ERROR_STATUS_TIMEOUT                ? -1001
                                         : error_status == COREWEBVIEW2_WEB_ERROR_STATUS_DISCONNECTED           ? -1009
                                                                                                      : -1004});
    }
    return S_OK;
}

static HRESULT on_message(WebPage *page, void *data, void *context) {
    (void)data;
    ICoreWebView2WebMessageReceivedEventArgs *event_args = context;
    LPWSTR wide_text = NULL, value_text = NULL;
    int top = t_x == 0;
    if (FAILED(ICoreWebView2WebMessageReceivedEventArgs_TryGetWebMessageAsString(event_args, &wide_text)) ||
        !wide_text) {
        return S_OK;
    }
    ICoreWebView2WebMessageReceivedEventArgs_get_Source(event_args, &value_text);
    wchar_t *cursor = wcschr(wide_text, L'\n');
    if (cursor) {
        *cursor = 0;
        size_t size = wcslen(wide_text) + wcslen(value_text ? value_text : L"") + 2;
        wchar_t *part = malloc(size * 2);
        swprintf(part, size, L"%ls\n%ls", wide_text, value_text ? value_text : L"");
        tell_main_thread(
            (WebEvent){.kind = E_MSG, .page = page, .text = to_utf8(cursor + 1), .text2 = to_utf8(part), .x = top});
        free(part);
    }
    CoTaskMemFree(wide_text);
    CoTaskMemFree(value_text);
    return S_OK;
}

static HRESULT on_frame_created(WebPage *page, void *data, void *context) {
    (void)data;
    ICoreWebView2Frame *page_frame = NULL;
    EventRegistrationToken token;
    ICoreWebView2FrameCreatedEventArgs_get_Frame((ICoreWebView2FrameCreatedEventArgs *)context, &page_frame);
    ICoreWebView2Frame2 *page_frame2 = GET_INTERFACE(ICoreWebView2Frame2, page_frame);
    if (page_frame2) {
        ICoreWebView2Frame2_add_WebMessageReceived(page_frame2, make_handler(page, on_message, 1), &token);
        ICoreWebView2Frame2_Release(page_frame2);
    }
    if (page_frame) {
        ICoreWebView2Frame_Release(page_frame);
    }
    return S_OK;
}

static HRESULT on_new_window(WebPage *page, void *data, void *context) {
    (void)data;
    ICoreWebView2NewWindowRequestedEventArgs *event_args = context;
    LPWSTR wide_text = NULL;
    BOOL user = 0;
    ICoreWebView2NewWindowRequestedEventArgs_get_Uri(event_args, &wide_text);
    ICoreWebView2NewWindowRequestedEventArgs_get_IsUserInitiated(event_args, &user);
    ICoreWebView2NewWindowRequestedEventArgs_put_Handled(event_args, TRUE);
    if (wide_text) {
        may_open_page(page, wide_text, 2, user ? 0 : -1);
    }
    CoTaskMemFree(wide_text);
    return S_OK;
}

static HRESULT on_download_starting(WebPage *page, void *data, void *context) {
    (void)page;
    (void)data;
    ICoreWebView2DownloadStartingEventArgs_put_Cancel((ICoreWebView2DownloadStartingEventArgs *)context, TRUE);
    LOG_INFO("web: a download was refused");
    return S_OK;
}

static HRESULT on_process_failed(WebPage *page, void *data, void *context) {
    (void)data;
    COREWEBVIEW2_PROCESS_FAILED_KIND k = 0;
    ICoreWebView2ProcessFailedEventArgs_get_ProcessFailedKind((ICoreWebView2ProcessFailedEventArgs *)context, &k);
    if (k <= COREWEBVIEW2_PROCESS_FAILED_KIND_RENDER_PROCESS_EXITED) {
        tell_main_thread((WebEvent){.kind = E_DIED, .page = page, .x = k});
    }
    return S_OK;
}

static HRESULT on_script_result(WebPage *page, void *status_code, void *results) {
    (void)page;
    int ok = SUCCEEDED(TO_RESULT(status_code));
    tell_main_thread(
        (WebEvent){.kind = E_JS, .block = t_x, .text = ok && results ? to_utf8(results) : NULL, .x = ok ? 0 : -1});
    return S_OK;
}

static ICoreWebView2CookieManager *get_cookie_manager(WebPage *page) {
    ICoreWebView2CookieManager *manager = NULL;
    ICoreWebView2_2 *extended_view = GET_INTERFACE(ICoreWebView2_2, page->view);
    if (extended_view) {
        ICoreWebView2_2_get_CookieManager(extended_view, &manager);
        ICoreWebView2_2_Release(extended_view);
    }
    return manager;
}

static void put_cookie(ICoreWebView2CookieManager *manager, Cookie *k) {
    ICoreWebView2Cookie *web_cookie = NULL;
    HRESULT result =
        ICoreWebView2CookieManager_CreateCookie(manager, k->name, k->value, k->domain, k->path, &web_cookie);
    if (FAILED(result) || !web_cookie) {
        LOG_WARNING("web: cookie not accepted (%#lx)", result);
        return;
    }
    ICoreWebView2Cookie_put_IsSecure(web_cookie, k->secure);
    ICoreWebView2Cookie_put_IsHttpOnly(web_cookie, k->http_only);
    if (k->expires > 0) {
        ICoreWebView2Cookie_put_Expires(web_cookie, k->expires);
    }
    ICoreWebView2CookieManager_AddOrUpdateCookie(manager, web_cookie);
    ICoreWebView2Cookie_Release(web_cookie);
}

static int is_same_cookie(Cookie *cookie, Cookie *list) {
    return !wcscmp(cookie->name, list->name) && !wcscmp(cookie->domain, list->domain) &&
           !wcscmp(cookie->path, list->path);
}

static WebPage *find_shared_page(void) {
    for (int i = 0; i < 16; i++) {
        if (g_live_pages[i] && !g_live_pages[i]->is_private && g_live_pages[i]->view) {
            return g_live_pages[i];
        }
    }
    return NULL;
}

static wchar_t *take_string(LPWSTR wide_text) {
    wchar_t *copy = _wcsdup(wide_text ? wide_text : L"");
    CoTaskMemFree(wide_text);
    return copy;
}

static HRESULT on_cookies(WebPage *page, void *status_code, void *results) {
    ICoreWebView2CookieList *cookie_list = results;
    Cookie *out = NULL;
    UINT cookie_count = 0;
    if (SUCCEEDED(TO_RESULT(status_code)) && cookie_list) {
        ICoreWebView2CookieList_get_Count(cookie_list, &cookie_count);
    }
    for (UINT i = 0; i < cookie_count; i++) {
        ICoreWebView2Cookie *web_cookie = NULL;
        if (FAILED(ICoreWebView2CookieList_GetValueAtIndex(cookie_list, i, &web_cookie)) || !web_cookie) {
            continue;
        }
        Cookie *k = calloc(1, sizeof *k);
        LPWSTR wide_text = NULL, value_text = NULL, name_text = NULL, domain_text = NULL;
        BOOL is_secure = 0, http = 0, sess = 1;
        ICoreWebView2Cookie_get_Name(web_cookie, &wide_text);
        ICoreWebView2Cookie_get_Value(web_cookie, &value_text);
        ICoreWebView2Cookie_get_Domain(web_cookie, &name_text);
        ICoreWebView2Cookie_get_Path(web_cookie, &domain_text);
        k->name = take_string(wide_text);
        k->value = take_string(value_text);
        k->domain = take_string(name_text);
        k->path = take_string(domain_text);
        ICoreWebView2Cookie_get_IsSecure(web_cookie, &is_secure);
        ICoreWebView2Cookie_get_IsHttpOnly(web_cookie, &http);
        ICoreWebView2Cookie_get_IsSession(web_cookie, &sess);
        if (!sess) {
            ICoreWebView2Cookie_get_Expires(web_cookie, &k->expires);
        }
        k->secure = is_secure;
        k->http_only = http;
        ICoreWebView2Cookie_Release(web_cookie);
        k->next = out;
        out = k;
    }
    tell_main_thread((WebEvent){.kind = E_COOKIES, .block = t_x, .cookies = out});
    page->cookies_out--;
    if (page->closing) {
        close_page_when_done(page);
    }
    return S_OK;
}

static void run_cookie_command(WebCommand *command) {
    Cookie *k = command->cookies;
    int all = !k->domain[0], is_delete = command->op == C_DELCOOKIE;
    ICoreWebView2CookieManager *manager;
    for (Cookie **cookie_link = &g_app_cookies; *cookie_link;) {
        if (is_delete && all ? !wcscmp((*cookie_link)->name, k->name) : is_same_cookie(*cookie_link, k)) {
            Cookie *x = *cookie_link;
            *cookie_link = x->next;
            free_cookies(x);
        } else {
            cookie_link = &(*cookie_link)->next;
        }
    }
    WebPage *page = find_shared_page();
    if (page && (manager = get_cookie_manager(page))) {
        if (!is_delete) {
            put_cookie(manager, k);
        } else if (all) {
            ICoreWebView2CookieManager_DeleteCookies(manager, k->name, L"");
        } else {
            ICoreWebView2CookieManager_DeleteCookiesWithDomainAndPath(manager, k->name, k->domain, k->path);
        }
        ICoreWebView2CookieManager_Release(manager);
    }
    if (is_delete) {
        free_cookies(k);
    } else {
        k->next = g_app_cookies;
        g_app_cookies = k;
    }
    if (command->block) {
        tell_main_thread((WebEvent){.kind = E_COOKIES, .block = command->block});
    }
    free(command);
}

static void run_get_cookies(WebCommand *command) {
    WebPage *page = find_shared_page();
    ICoreWebView2CookieManager *manager = page ? get_cookie_manager(page) : NULL;
    int sent = 0;
    if (manager) {
        page->cookies_out++;
        sent = SUCCEEDED(
            ICoreWebView2CookieManager_GetCookies(manager, L"", make_handler(page, on_cookies, command->block)));
        if (!sent) {
            page->cookies_out--;
        }
        ICoreWebView2CookieManager_Release(manager);
    }
    if (!sent) {
        tell_main_thread((WebEvent){.kind = E_COOKIES, .block = command->block});
    }
    free(command);
}

static const char g_bridge_script[] =
    "(function(){var c=window.chrome&&window.chrome.webview;if(!c)return;var "
    "post=c.postMessage.bind(c),h={};%s.forEach(function(n){h[n]={postMessage:function(b){"
    "var j=JSON.stringify(b);post(n+'\\n'+(j===undefined?'null':j));return "
    "Promise.resolve()}}});try{Object.defineProperty(window,'webkit',{value:{"
    "messageHandlers:h},configurable:true})}catch(e){}})();";

static HRESULT on_controller_ready(WebPage *page, void *status_code, void *results) {
    if (FAILED(TO_RESULT(status_code)) || !results) {
        LOG_ERROR("web: cannot create a page (%#lx)", TO_RESULT(status_code));
        g_web_unavailable = 1;
        tell_main_thread((WebEvent){.kind = E_DEADENGINE});
        run_waiting_commands(&page->waiting);
        return S_OK;
    }
    page->controller = results;
    ICoreWebView2Controller_AddRef(page->controller);
    ICoreWebView2Controller_get_CoreWebView2(page->controller, &page->view);
    ICoreWebView2 *view = page->view;
    EventRegistrationToken token;
    ICoreWebView2Settings *settings = NULL;
    ICoreWebView2_get_Settings(view, &settings);
    ICoreWebView2Settings2 *settings2 = GET_INTERFACE(ICoreWebView2Settings2, settings);
    if (settings2 && page->agent && *page->agent) {
        LPWSTR wide_text = NULL;
        ICoreWebView2Settings2_get_UserAgent(settings2, &wide_text);
        if (wide_text) {
            size_t size = wcslen(wide_text) + wcslen(page->agent) + 2;
            wchar_t *cursor = malloc(size * 2);
            swprintf(cursor, size, L"%ls %ls", wide_text, page->agent);
            ICoreWebView2Settings2_put_UserAgent(settings2, cursor);
            LOG_INFO("web: browser name '%ls'", cursor);
            free(cursor);
            CoTaskMemFree(wide_text);
        }
    }
    if (settings2) {
        ICoreWebView2Settings2_Release(settings2);
    }
    if (settings) {
        ICoreWebView2Settings_put_IsStatusBarEnabled(settings, FALSE);
        if (!getenv("ROBLOX_TEST_PAGE")) {
            ICoreWebView2Settings_put_AreDevToolsEnabled(settings, FALSE);
        }
        ICoreWebView2Settings_Release(settings);
    }
    ICoreWebView2_add_NavigationStarting(view, make_handler(page, on_navigation_starting, 0), &token);
    ICoreWebView2_add_FrameNavigationStarting(view, make_handler(page, on_navigation_starting, 1), &token);
    ICoreWebView2_add_ContentLoading(view, make_handler(page, on_content_loading, 0), &token);
    ICoreWebView2_add_NavigationCompleted(view, make_handler(page, on_navigation_completed, 0), &token);
    ICoreWebView2_add_DocumentTitleChanged(view, make_handler(page, on_state_changed, 0), &token);
    ICoreWebView2_add_HistoryChanged(view, make_handler(page, on_state_changed, 0), &token);
    ICoreWebView2_add_SourceChanged(view, make_handler(page, on_state_changed, 0), &token);
    ICoreWebView2_add_WebMessageReceived(view, make_handler(page, on_message, 0), &token);
    ICoreWebView2_add_NewWindowRequested(view, make_handler(page, on_new_window, 0), &token);
    ICoreWebView2_add_ProcessFailed(view, make_handler(page, on_process_failed, 0), &token);
    ICoreWebView2_4 *extended_view = GET_INTERFACE(ICoreWebView2_4, view);
    if (extended_view) {
        ICoreWebView2_4_add_FrameCreated(extended_view, make_handler(page, on_frame_created, 0), &token);
        ICoreWebView2_4_add_DownloadStarting(extended_view, make_handler(page, on_download_starting, 0), &token);
        ICoreWebView2_4_Release(extended_view);
    }
    if (strcmp(page->handler_names, "[]")) {
        size_t size = sizeof g_bridge_script + strlen(page->handler_names);
        char *text = malloc(size);
        snprintf(text, size, g_bridge_script, page->handler_names);
        wchar_t *cursor = to_wide(text);
        ICoreWebView2_AddScriptToExecuteOnDocumentCreated(view, cursor, NULL);
        free(cursor);
        free(text);
    }
    ICoreWebView2CookieManager *manager = page->is_private ? NULL : get_cookie_manager(page);
    if (manager) {
        if (!g_old_cookies_removed++) {
            ICoreWebView2CookieManager_DeleteCookies(manager, L".ROBLOSECURITY", L"");
        }
        for (Cookie *k = g_app_cookies; k; k = k->next) {
            put_cookie(manager, k);
        }
        ICoreWebView2CookieManager_Release(manager);
    }
    layout_page(page);
    ICoreWebView2Controller_put_IsVisible(page->controller, page->visible);
    LOG_INFO("web: page view ready");
    if (page->visible && GetFocus() == page->window) {
        ICoreWebView2Controller_MoveFocus(page->controller, COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
    }
    if (page->closing) {
        close_page_when_done(page);
    } else {
        run_waiting_commands(&page->waiting);
    }
    return S_OK;
}

static void create_controller(WebPage *page) {
    HRESULT result = E_FAIL;
    ICoreWebView2Environment10 *environment10 =
        page->is_private ? GET_INTERFACE(ICoreWebView2Environment10, g_environment) : NULL;
    if (environment10) {
        ICoreWebView2ControllerOptions *options = NULL;
        ICoreWebView2Environment10_CreateCoreWebView2ControllerOptions(environment10, &options);
        if (options) {
            ICoreWebView2ControllerOptions_put_IsInPrivateModeEnabled(options, TRUE);
            result = ICoreWebView2Environment10_CreateCoreWebView2ControllerWithOptions(
                environment10, page->window, options, make_handler(page, on_controller_ready, 0));
            ICoreWebView2ControllerOptions_Release(options);
        }
        ICoreWebView2Environment10_Release(environment10);
    } else if (!page->is_private) {
        result = ICoreWebView2Environment_CreateCoreWebView2Controller(g_environment, page->window,
                                                                       make_handler(page, on_controller_ready, 0));
    }
    if (FAILED(result)) {
        LOG_ERROR("web: cannot create a page (%#lx)", result);
    }
}

static HRESULT on_environment_ready(WebPage *page, void *status_code, void *results) {
    (void)page;
    if (FAILED(TO_RESULT(status_code)) || !results) {
        LOG_ERROR("web: Windows' browser engine did not start (%#lx)", TO_RESULT(status_code));
        g_web_unavailable = 1;
        tell_main_thread((WebEvent){.kind = E_DEADENGINE});
        run_waiting_commands(&g_waiting_commands);
        return S_OK;
    }
    g_environment = results;
    ICoreWebView2Environment_AddRef(g_environment);
    g_environment_state = 2;
    LPWSTR wide_text = NULL;
    ICoreWebView2Environment_get_BrowserVersionString(g_environment, &wide_text);
    LOG_INFO("web: Windows' browser engine %ls", wide_text ? wide_text : L"?");
    CoTaskMemFree(wide_text);
    run_waiting_commands(&g_waiting_commands);
    return S_OK;
}

static void start_environment(void) {
    g_environment_state = 1;
    wchar_t local_app_data[MAX_PATH], profile_folder[MAX_PATH + 32], library_path[MAX_PATH + 64], data[MAX_PATH + 64];
    GetEnvironmentVariableW(L"LOCALAPPDATA", local_app_data, MAX_PATH);
    swprintf(profile_folder, MAX_PATH + 32, L"%ls\\MacRoblox", local_app_data);
    CreateDirectoryW(profile_folder, NULL);
    swprintf(library_path, MAX_PATH + 64, L"%ls\\WebView2Loader.dll", profile_folder);
    swprintf(data, MAX_PATH + 64, L"%ls\\%ls", profile_folder, getenv("ROBLOX_BACKGROUND_TEST") ? L"web-test" : L"web");
    HRSRC resource = FindResourceW(NULL, MAKEINTRESOURCEW(105), (LPCWSTR)RT_RCDATA);
    DWORD length;
    if (resource) {
        HANDLE file = CreateFileW(library_path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
        if (file != INVALID_HANDLE_VALUE) {
            WriteFile(file, LockResource(LoadResource(NULL, resource)), SizeofResource(NULL, resource), &length, NULL);
            CloseHandle(file);
        }
    }
    HMODULE module =
        LoadLibraryExW(library_path, NULL, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        LOG_ERROR("web: WebView2Loader.dll did not load (%lu)", GetLastError());
    }
    typedef HRESULT(STDAPICALLTYPE * CreateEnvironmentFunction)(PCWSTR, PCWSTR, void *, void *);
    CreateEnvironmentFunction create_environment =
        module ? (CreateEnvironmentFunction)(void *)GetProcAddress(module, "CreateCoreWebView2EnvironmentWithOptions")
               : NULL;
    HRESULT result =
        create_environment ? create_environment(NULL, data, NULL, make_handler(NULL, on_environment_ready, 0)) : E_FAIL;
    if (FAILED(result)) {
        on_environment_ready(NULL, (void *)(intptr_t)result, NULL);
    }
}

static void close_page_when_done(WebPage *page) {
    if (page->cookies_out > 0 || (!page->controller && page->window && !g_web_unavailable)) {
        return;
    }
    if (page->view) {
        ICoreWebView2_Release(page->view);
        page->view = NULL;
    }
    if (page->controller) {
        ICoreWebView2Controller_Close(page->controller);
        ICoreWebView2Controller_Release(page->controller);
        page->controller = NULL;
    }
    if (page->window) {
        HWND window = page->window;
        page->window = NULL;
        SetWindowLongPtrW(window, GWLP_USERDATA, 0);
        DestroyWindow(window);
        LOG_INFO("web: page view closed");
    }
    for (int i = 0; i < 16; i++) {
        if (g_live_pages[i] == page) {
            g_live_pages[i] = NULL;
        }
    }
}

static int page_has_keyboard(WebPage *page) {
    HWND window = GetFocus();
    return window && (window == page->window || IsChild(page->window, window));
}

static void hide_page(WebPage *page) {
    int back = page_has_keyboard(page);
    ShowWindow(page->window, SW_HIDE);
    if (back) {
        SetFocus(get_game_window(NULL, NULL, NULL));
    }
}

static void place_page(WebPage *page, WebCommand *command) {
    HWND top = get_game_window(NULL, NULL, NULL);
    if (!page->window) {
        return;
    }
    int barh = command->has_bar ? MulDiv(44, GetDpiForWindow(top), 96) : 0, was_visible = page->visible;
    if (command->text && wcscmp(command->text, page->bar_title)) {
        swprintf(page->bar_title, 200, L"%.199ls", command->text);
        InvalidateRect(page->window, NULL, FALSE);
    }
    int moved = memcmp(&page->current_rect, &command->rect, sizeof(RECT)) || barh != page->bar_height;
    page->current_rect = command->rect;
    page->bar_height = barh;
    page->visible = command->shown;
    if (command->shown && !was_visible) {
        LONG value = GetWindowLongW(top, GWL_STYLE);
        if (!(value & WS_CLIPCHILDREN)) {
            SetWindowLongW(top, GWL_STYLE, value | WS_CLIPCHILDREN);
        }
    }
    if (moved) {
        SetWindowPos(page->window, HWND_TOP, page->current_rect.left, page->current_rect.top,
                     page->current_rect.right - page->current_rect.left,
                     page->current_rect.bottom - page->current_rect.top, SWP_NOACTIVATE);
        layout_page(page);
        InvalidateRect(page->window, NULL, FALSE);
    }
    if (was_visible == page->visible) {
        return;
    }
    LOG_INFO("web: page view %s at %ld,%ld %ldx%ld", page->visible ? "shown" : "hidden", page->current_rect.left,
             page->current_rect.top, page->current_rect.right - page->current_rect.left,
             page->current_rect.bottom - page->current_rect.top);
    if (page->controller) {
        ICoreWebView2Controller_put_IsVisible(page->controller, page->visible);
    }
    if (!page->visible) {
        hide_page(page);
        return;
    }
    ShowWindow(page->window, SW_SHOWNA);
    if (!getenv("ROBLOX_BACKGROUND_TEST") && GetForegroundWindow() == top) {
        SetFocus(page->window);
    }
}

static void run_web_command(WebCommand *command) {
    WebPage *page = command->page;
    if (command->op == C_COOKIE || command->op == C_DELCOOKIE) {
        run_cookie_command(command);
        return;
    }
    if (command->op == C_GETCOOKIES) {
        run_get_cookies(command);
        return;
    }
    if (!g_web_unavailable && g_environment_state != 2) {
        if (!g_environment_state) {
            start_environment();
        }
        if (!g_web_unavailable && g_environment_state != 2) {
            queue_command(&g_waiting_commands, command);
            return;
        }
    }
    if (!g_web_unavailable) {
        switch (command->op) {
            case C_OPEN:
                page->window =
                    CreateWindowExW(0, L"macload-web", L"", WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, 0, 0, 100,
                                    100, get_game_window(NULL, NULL, NULL), 0, GetModuleHandleW(0), 0);
                if (!page->window) {
                    LOG_ERROR("web: no window (%lu)", GetLastError());
                    break;
                }
                SetWindowLongPtrW(page->window, GWLP_USERDATA, (LONG_PTR)page);
                for (int i = 0; i < 16; i++) {
                    if (!g_live_pages[i]) {
                        g_live_pages[i] = page;
                        break;
                    }
                }
                create_controller(page);
                free(command);
                return;
            case C_PLACE:
                place_page(page, command);
                free(command->text);
                free(command);
                return;
            case C_FOCUS:
                if (page->visible && page->window) {
                    if (!page_has_keyboard(page)) {
                        SetFocus(page->window);
                    } else if (page->controller && GetFocus() == page->window) {
                        ICoreWebView2Controller_MoveFocus(page->controller,
                                                          COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
                    }
                }
                free(command);
                return;
            case C_CLOSE:
                page->closing = 1;
                if (page->window) {
                    if (page->visible) {
                        hide_page(page);
                    }
                    close_page_when_done(page);
                }
                free(command);
                return;
            default:
                if (!page->view && !page->closing) {
                    queue_command(&page->waiting, command);
                    return;
                }
        }
    }
    if (g_web_unavailable || !page->view) {
        if (command->op == C_JS && command->block) {
            tell_main_thread((WebEvent){.kind = E_JS, .block = command->block, .x = -1});
        }
        free(command->text);
        free(command);
        return;
    }
    switch (command->op) {
        case C_LOAD: {
            HRESULT result = ICoreWebView2_Navigate(page->view, command->text);
            if (FAILED(result)) {
                LOG_WARNING("web: cannot open this address (%#lx)", result);
                tell_main_thread((WebEvent){.kind = E_BROKEN, .page = page, .x = -1000});
            }
            break;
        }
        case C_HTML:
            ICoreWebView2_NavigateToString(page->view, command->text);
            break;
        case C_JS:
            ICoreWebView2_ExecuteScript(page->view, command->text,
                                        command->block ? make_handler(page, on_script_result, command->block) : NULL);
            break;
        case C_BACK:
            ICoreWebView2_GoBack(page->view);
            break;
        case C_FWD:
            ICoreWebView2_GoForward(page->view);
            break;
        case C_RELOAD:
            ICoreWebView2_Reload(page->view);
            break;
        case C_STOP:
            ICoreWebView2_Stop(page->view);
            break;
    }
    free(command->text);
    free(command);
}

static LRESULT CALLBACK command_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_CMD) {
        run_web_command((WebCommand *)lparam);
        return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

static DWORD WINAPI web_thread(LPVOID context) {
    (void)context;
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    HINSTANCE instance = GetModuleHandleW(0);
    WNDCLASSW window_class = {.lpfnWndProc = page_window_proc, .hInstance = instance, .lpszClassName = L"macload-web"},
              window_class_value = {
                  .lpfnWndProc = command_window_proc, .hInstance = instance, .lpszClassName = L"macload-webbox"};
    RegisterClassW(&window_class);
    RegisterClassW(&window_class_value);
    g_command_window = CreateWindowW(L"macload-webbox", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, 0, instance, 0);
    SetEvent(g_thread_ready);
    MSG message;
    while (GetMessageW(&message, 0, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return 0;
}

void start_web_thread(void) {
    if (g_thread_ready) {
        return;
    }
    g_thread_ready = CreateEventW(0, 1, 0, 0);
    HANDLE handle = CreateThread(NULL, 0, web_thread, NULL, 0, NULL);
    if (handle) {
        CloseHandle(handle);
    }
    WaitForSingleObject(g_thread_ready, 5000);
}
