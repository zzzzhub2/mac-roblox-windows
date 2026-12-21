#include "web.h"
#include "functions.h"
#include "mac_libraries.h"

typedef struct {
    double x, y, w, h;
} NSRect;

static WebPage *g_pages;
static uint64_t objc_msg_send_address, objc_msg_send_struct_address, set_associated_object_address,
    get_associated_object_address, block_copy_address, block_release_address, retain_address, release_address;
#define SEND(o, s) objc_send(o, s, 0, 0, 0, 0)
#define SEND_WITH(o, s, a) objc_send(o, s, (uint64_t)(a), 0, 0, 0)
#define SEND_BOOL(o, s) (SEND(o, s) & 0xFF)

static uint64_t make_mac_string(const char *text) {
    return SEND_WITH(objc_class("NSString"), "stringWithUTF8String:", text ? text : "");
}

static const char *read_mac_string(uint64_t mac_string) {
    const char *text = mac_string ? (const char *)SEND(mac_string, "UTF8String") : NULL;
    return text ? text : "";
}

static int responds_to(uint64_t object, const char *sel) {
    return object && (SEND_WITH(object, "respondsToSelector:", objc_selector(sel)) & 0xFF);
}

static uint64_t create_pool(void) {
    return SEND(SEND(objc_class("NSAutoreleasePool"), "alloc"), "init");
}

static NSRect convert_rect(uint64_t object, const char *sel, NSRect rect, uint64_t address) {
    return ((MAC NSRect(*)(uint64_t, uint64_t, NSRect, uint64_t))objc_msg_send_struct_address)(
        object, objc_selector(sel), rect, address);
}

static double objc_send_double(uint64_t object, const char *sel) {
    return ((MAC double (*)(uint64_t, uint64_t))objc_msg_send_address)(object, objc_selector(sel));
}

static const char *get_url_host(const char *text, char *out, size_t size) {
    const char *name = strstr(text, "//");
    name = name ? name + 2 : text;
    snprintf(out, size, "%.*s", (int)strcspn(name, name == text ? ":" : "/?#"), name);
    return out;
}

static MAC uint64_t get_attached_object(uint64_t self, uint64_t sel) {
    return ((MacFunction2)get_associated_object_address)(self, sel);
}

static MAC int64_t get_attached_int(uint64_t self, uint64_t sel) {
    uint64_t value = ((MacFunction2)get_associated_object_address)(self, sel);
    return value ? (int64_t)SEND(value, "longLongValue") : 0;
}

static uint64_t create_info(void) {
    return SEND(SEND(objc_class("MacWebInfo"), "new"), "autorelease");
}

static void attach_object(uint64_t object, const char *k, uint64_t value) {
    ((MacFunction4)set_associated_object_address)(object, objc_selector(k), value, 1);
}

static void attach_int(uint64_t object, const char *k, int64_t value) {
    attach_object(object, k, SEND_WITH(objc_class("NSNumber"), "numberWithLongLong:", value));
}

static void create_info_class(void) {
    uint64_t new_class = ((MacFunction3)find_mac_function(LIBRARY_OBJC, "_objc_allocateClassPair"))(
                 objc_class("NSObject"), (uint64_t)"MacWebInfo", 0),
             add_method = find_mac_function(LIBRARY_OBJC, "_class_addMethod");
    if (!new_class) {
        return;
    }
    static const char *const object_getters[] = {"body",           "name",     "webView",     "frameInfo",
                                                 "world",          "request",  "targetFrame", "sourceFrame",
                                                 "securityOrigin", "protocol", "host"};
    static const char *const number_getters[] = {"isMainFrame",           "port",          "navigationType",
                                                 "shouldPerformDownload", "modifierFlags", "buttonNumber"};
    for (unsigned i = 0; i < sizeof object_getters / sizeof *object_getters; i++) {
        ((MacFunction4)add_method)(new_class, objc_selector(object_getters[i]), (uint64_t)get_attached_object,
                                   (uint64_t)"@@:");
    }
    for (unsigned i = 0; i < sizeof number_getters / sizeof *number_getters; i++) {
        ((MacFunction4)add_method)(new_class, objc_selector(number_getters[i]), (uint64_t)get_attached_int,
                                   (uint64_t)"q@:");
    }
    ((MacFunction1)find_mac_function(LIBRARY_OBJC, "_objc_registerClassPair"))(new_class);
}

static uint64_t make_url(const char *url) {
    return SEND_WITH(objc_class("NSURL"), "URLWithString:", make_mac_string(url));
}

static uint64_t make_request(const char *url) {
    uint64_t url_object = make_url(url);
    return url_object ? SEND_WITH(objc_class("NSURLRequest"), "requestWithURL:", url_object) : 0;
}

static uint64_t make_frame_info(WebPage *page, const char *url, int top) {
    uint64_t frame_info = create_info(), security_origin = create_info(), url_object = make_url(url),
             security_origin_value;
    attach_object(security_origin, "protocol",
                  url_object && (security_origin_value = SEND(url_object, "scheme")) ? security_origin_value
                                                                                     : make_mac_string(""));
    attach_object(security_origin, "host",
                  url_object && (security_origin_value = SEND(url_object, "host")) ? security_origin_value
                                                                                   : make_mac_string(""));
    attach_int(security_origin, "port",
               url_object && (security_origin_value = SEND(url_object, "port"))
                   ? (int64_t)SEND(security_origin_value, "longLongValue")
                   : 0);
    attach_int(frame_info, "isMainFrame", top);
    attach_object(frame_info, "request", make_request(url));
    attach_object(frame_info, "securityOrigin", security_origin);
    attach_object(frame_info, "webView", page->web_view);
    return frame_info;
}

typedef struct {
    uint64_t isa;
    int32_t flags, res;
    uint64_t invoke, desc;
    PageQuestion *ask;
} DecisionBlock;

static MAC void on_app_decision(DecisionBlock *block, int64_t policy) {
    InterlockedExchange(&block->ask->answer, (LONG)policy);
    SetEvent(block->ask->answered);
}

static void answer_question(PageQuestion *question, int is_allowed) {
    InterlockedExchange(&question->answer, is_allowed);
    SetEvent(question->answered);
}

static uint64_t make_decision_block(PageQuestion *question) {
    static struct {
        uint64_t res, size;
    } block_descriptor = {0, sizeof(DecisionBlock)};

    DecisionBlock *block = calloc(1, sizeof *block);
    block->isa = find_mac_function(LIBRARY_BLOCKS, "__NSConcreteGlobalBlock");
    block->flags = 1 << 28;
    block->invoke = (uint64_t)on_app_decision;
    block->desc = (uint64_t)&block_descriptor;
    block->ask = question;
    return (uint64_t)block;
}

static uint64_t copy_block(uint64_t block) {
    return block ? ((MacFunction1)block_copy_address)(block) : 0;
}

static void call_block(uint64_t block, uint64_t x, uint64_t y) {
    if (block) {
        ((MacFunction3)(((DecisionBlock *)block)->invoke))(block, x, y);
        ((MacFunction1)block_release_address)(block);
    }
}

static struct HandlerRegistration {
    struct HandlerRegistration *next;
    uint64_t controller, handler;
    char name[100];
} *g_registrations;

static uint64_t find_message_handler(uint64_t web_view, const char *name) {
    uint64_t controller_object = SEND(SEND(web_view, "configuration"), "userContentController");
    for (struct HandlerRegistration *registration = g_registrations; registration; registration = registration->next) {
        if (registration->controller == controller_object && !strcmp(registration->name, name)) {
            return registration->handler;
        }
    }
    return 0;
}

static uint64_t parse_json(const char *j) {
    uint64_t json_data = objc_send(objc_class("NSData"), "dataWithBytes:length:", (uint64_t)j, strlen(j), 0, 0);
    return objc_send(objc_class("NSJSONSerialization"), "JSONObjectWithData:options:error:", json_data, 4, 0, 0);
}

static uint64_t make_error(int code) {
    return objc_send(objc_class("NSError"), "errorWithDomain:code:userInfo:", make_mac_string("NSURLErrorDomain"),
                     (uint64_t)(int64_t)code, 0, 0);
}

static void dictionary_set(uint64_t dictionary, const char *k, uint64_t value) {
    objc_send(dictionary, "setObject:forKey:", value, make_mac_string(k), 0, 0);
}

static void dictionary_set_wide(uint64_t dictionary, const char *k, const wchar_t *wide_text) {
    char *text = to_utf8(wide_text);
    dictionary_set(dictionary, k, make_mac_string(text));
    SecureZeroMemory(text, strlen(text));
    free(text);
}

static uint64_t make_cookies(Cookie *cookie) {
    uint64_t address = SEND(objc_class("NSMutableArray"), "array");
    for (Cookie *list = cookie, *other_cookie; list; list = other_cookie) {
        other_cookie = list->next;
        uint64_t properties = SEND(objc_class("NSMutableDictionary"), "dictionary");
        dictionary_set_wide(properties, "Name", list->name);
        dictionary_set_wide(properties, "Value", list->value);
        dictionary_set_wide(properties, "Domain", list->domain);
        dictionary_set_wide(properties, "Path", list->path);
        if (list->secure) {
            dictionary_set(properties, "Secure", make_mac_string("TRUE"));
        }
        if (list->http_only) {
            dictionary_set(properties, "HttpOnly", make_mac_string("TRUE"));
        }
        if (list->expires > 0) {
            dictionary_set(properties, "Expires",
                           ((MAC uint64_t (*)(uint64_t, uint64_t, double))objc_msg_send_address)(
                               objc_class("NSDate"), objc_selector("dateWithTimeIntervalSince1970:"), list->expires));
        }
        uint64_t k = SEND_WITH(objc_class("NSHTTPCookie"), "cookieWithProperties:", properties);
        if (k) {
            SEND_WITH(address, "addObject:", k);
        }
        free_cookies(list);
    }
    return address;
}

static uint64_t make_navigation(void) {
    return SEND(SEND(objc_class("NSObject"), "new"), "autorelease");
}

static void tell_navigation_delegate(WebPage *page, const char *sel, uint64_t err) {
    uint64_t delegate = SEND(page->web_view, "navigationDelegate");
    if (responds_to(delegate, sel)) {
        objc_send(delegate, sel, page->web_view, make_navigation(), err, 0);
    }
}

static void ask_app_about_page(WebEvent *event) {
    WebPage *page = event->page;
    uint64_t delegate = SEND(page->web_view, "navigationDelegate"), request = make_request(event->text);
    const char *sel = "webView:decidePolicyForNavigationAction:decisionHandler:";
    if (!responds_to(delegate, sel) || !request) {
        answer_question(event->question, 1);
        return;
    }
    uint64_t action = create_info();
    attach_object(action, "request", request);
    attach_object(action, "sourceFrame", make_frame_info(page, event->text2 ? event->text2 : "", event->x != 1));
    if (event->x != 2) {
        attach_object(action, "targetFrame", make_frame_info(page, event->text, event->x == 0));
    }
    attach_int(action, "navigationType", event->y);
    objc_send(delegate, sel, page->web_view, action, make_decision_block(event->question), 0);
}

static void deliver_page_message(WebPage *page, WebEvent *event) {
    char name[128], text[200];
    snprintf(name, sizeof name, "%.*s", (int)strcspn(event->text2, "\n"), event->text2);
    const char *source = strchr(event->text2, '\n');
    source = source ? source + 1 : "";
    uint64_t handler = find_message_handler(page->web_view, name);
    if (!handler) {
        LOG_WARNING("web: no receiver for a page message");
        return;
    }
    uint64_t message = create_info();
    attach_object(message, "body", parse_json(event->text));
    attach_object(message, "name", make_mac_string(name));
    attach_object(message, "webView", page->web_view);
    attach_object(message, "frameInfo", make_frame_info(page, source, event->x));
    attach_object(message, "world", SEND(objc_class("WKContentWorld"), "pageWorld"));
    uint64_t body = parse_json(event->text),
             controller = body && (SEND_WITH(body, "isKindOfClass:", objc_class("NSDictionary")) & 0xFF)
                              ? SEND_WITH(body, "objectForKey:", make_mac_string("command"))
                              : 0;
    const char *script_text = controller && (SEND_WITH(controller, "isKindOfClass:", objc_class("NSString")) & 0xFF)
                                  ? read_mac_string(controller)
                                  : "",
               *module_name = strstr(script_text, "\"moduleID\":\""),
               *function_name = strstr(script_text, "\"functionName\":\"");
    module_name = module_name ? module_name + 12 : "";
    function_name = function_name ? function_name + 16 : "";
    LOG_INFO("web: page message for %s from %s: %.*s.%.*s", name, get_url_host(source, text, sizeof text),
             (int)strcspn(module_name, "\""), module_name, (int)strcspn(function_name, "\""), function_name);
    objc_send(handler, "userContentController:didReceiveScriptMessage:",
              SEND(SEND(page->web_view, "configuration"), "userContentController"), message, 0, 0);
}

static void handle_page_event(WebPage *page, WebEvent *event) {
    char text[200];
    uint64_t delegate;
    switch (event->kind) {
        case E_MSG:
            deliver_page_message(page, event);
            break;
        case E_START:
            page->loading = 1;
            page->progress = .1;
            free(page->url);
            page->url = event->text;
            event->text = NULL;
            LOG_INFO("web: opening a page of %s", get_url_host(page->url, text, sizeof text));
            tell_navigation_delegate(page, "webView:didStartProvisionalNavigation:", 0);
            break;
        case E_COMMIT:
            page->progress = .5;
            tell_navigation_delegate(page, "webView:didCommitNavigation:", 0);
            break;
        case E_TITLE:
            free(page->title);
            page->title = event->text;
            free(page->url);
            page->url = event->text2;
            event->text = event->text2 = NULL;
            page->back = event->x;
            page->forward = event->y;
            break;
        case E_DONE:
            page->loading = 0;
            page->progress = 1;
            LOG_INFO("web: page loaded (%d)", event->x);
            tell_navigation_delegate(page, "webView:didFinishNavigation:", 0);
            break;
        case E_BROKEN:
            page->loading = 0;
            LOG_INFO("web: page failed (%d)", event->x);
            tell_navigation_delegate(page, "webView:didFailProvisionalNavigation:withError:", make_error(event->x));
            break;
        case E_NAV:
            ask_app_about_page(event);
            break;
        case E_DIED:
            LOG_WARNING("web: the browser process ended (%d)", event->x);
            delegate = SEND(page->web_view, "navigationDelegate");
            if (responds_to(delegate, "webViewWebContentProcessDidTerminate:")) {
                SEND_WITH(delegate, "webViewWebContentProcessDidTerminate:", page->web_view);
            }
            break;
        case E_PRESS: {
            const char *name = event->x ? "goBackButtonAction:" : "closeButtonAction:";
            LOG_INFO("web: %s pressed", event->x ? "back" : "close");
            delegate = SEND(page->web_view, "navigationDelegate");
            if (responds_to(delegate, name)) {
                SEND_WITH(delegate, name, 0);
            }
            break;
        }
    }
}

static MAC void handle_web_event(void *data) {
    WebEvent *event = data;
    WebPage *page = event->page;
    uint64_t pool = create_pool();
    if (event->kind == E_JS) {
        uint64_t value = event->text ? parse_json(event->text) : 0;
        if (value == SEND(objc_class("NSNull"), "null")) {
            value = 0;
        }
        call_block(event->block, value, event->x ? make_error(event->x) : 0);
    } else if (event->kind == E_COOKIES) {
        call_block(event->block, make_cookies(event->cookies), 0);
    } else if (event->kind == E_DEADENGINE) {
        show_web_missing_notice();
    } else if (page->web_view) {
        uint64_t keep = ((MacFunction1)retain_address)(page->web_view);
        handle_page_event(page, event);
        ((MacFunction1)release_address)(keep);
    } else if (event->question) {
        answer_question(event->question, 0);
    }
    free(event->text);
    free(event->text2);
    free(event);
    SEND(pool, "drain");
}

void tell_main_thread(WebEvent event) {
    WebEvent *copy = malloc(sizeof event);
    *copy = event;
    run_on_main_queue(0, handle_web_event, copy);
}

static WebPage *find_page(uint64_t web_view) {
    for (WebPage *page = g_pages; page; page = page->next) {
        if (page->web_view == web_view) {
            return page;
        }
    }
    return NULL;
}

static void follow_mac_view(WebPage *page) {
    uint64_t mac_window, game_window = SEND(page->web_view, "window"),
                         view_delegate = SEND(page->web_view, "navigationDelegate"), area = page->web_view;
    int client_width, client_height;
    HWND top = get_game_window(&mac_window, &client_width, &client_height);
    if (!top || !mac_window) {
        return;
    }
    int is_visible = game_window && SEND_BOOL(game_window, "isVisible") &&
                     !SEND_BOOL(page->web_view, "isHiddenOrHasHiddenAncestor"),
        has_bar = 0;
    RECT rect = page->rect;
    wchar_t *wide_text = NULL;
    if (responds_to(view_delegate, "closeButtonAction:") && responds_to(view_delegate, "window")) {
        area = view_delegate;
        if (responds_to(view_delegate, "isVisible")) {
            is_visible = is_visible && SEND_BOOL(view_delegate, "isVisible");
        }
        if (objc_send_double(view_delegate, "alphaValue") < .3) {
            is_visible = 0;
        }
        uint64_t title_object = responds_to(view_delegate, "titleBarBox") ? SEND(view_delegate, "titleBarBox") : 0;
        has_bar = title_object && !SEND_BOOL(title_object, "isHidden");
    }
    if (is_visible) {
        NSRect frame = {0},
               bounds = convert_rect(
                   game_window, "convertRectToScreen:",
                   convert_rect(area, "convertRect:toView:", convert_rect(area, "bounds", frame, 0), 0), 0),
               content_frame = convert_rect(mac_window, "frame", frame, 0);
        double left = bounds.x - content_frame.x, upper = client_height - (bounds.y - content_frame.y) - bounds.h;
        rect =
            (RECT){(LONG)(left + .5), (LONG)(upper + .5), (LONG)(left + bounds.w + .5), (LONG)(upper + bounds.h + .5)};
        if (rect.left < 0) {
            rect.left = 0;
        }
        if (rect.top < 0) {
            rect.top = 0;
        }
        if (rect.right > client_width) {
            rect.right = client_width;
        }
        if (rect.bottom > client_height) {
            rect.bottom = client_height;
        }
        if (rect.right - rect.left < 8 || rect.bottom - rect.top < 8) {
            is_visible = 0;
            rect = page->rect;
        }
    }
    if (has_bar && is_visible) {
        char text[160];
        const char *name = responds_to(view_delegate, "title") ? read_mac_string(SEND(view_delegate, "title")) : "";
        int is_top = !*name ||
                     (responds_to(view_delegate, "showDomainAsTitle") && SEND_BOOL(view_delegate, "showDomainAsTitle"));
        wide_text = to_wide(is_top && page->url ? get_url_host(page->url, text, sizeof text) : name);
        if (wcslen(wide_text) > 198) {
            wide_text[198] = 0;
        }
    }
    if (is_visible == page->shown && has_bar == page->has_bar && !memcmp(&rect, &page->rect, sizeof rect) &&
        (!wide_text || !wcscmp(wide_text, page->wanted_bar_title))) {
        free(wide_text);
        return;
    }
    page->shown = is_visible;
    page->has_bar = has_bar;
    page->rect = rect;
    if (wide_text) {
        wcscpy(page->wanted_bar_title, wide_text);
    }
    send_web_command((WebCommand){
        .op = C_PLACE, .page = page, .rect = rect, .shown = is_visible, .has_bar = has_bar, .text = wide_text});
}

static void release_page(WebPage *page) {
    page->web_view = 0;
    page->shown = 0;
    send_web_command((WebCommand){.op = C_CLOSE, .page = page});
}

static int g_is_following;

static MAC void follow_views(void *data) {
    (void)data;
    uint64_t pool = create_pool();
    int any = 0;
    for (WebPage *page = g_pages; page; page = page->next) {
        if (page->web_view) {
            any = 1;
            follow_mac_view(page);
            page->away = SEND(page->web_view, "window") ? 0 : page->away + 1;
            if (page->away > 100) {
                release_page(page);
            }
        }
    }
    SEND(pool, "drain");
    if (any) {
        run_on_main_queue(50, follow_views, NULL);
    } else {
        g_is_following = 0;
    }
}

int refocus_web_page(void) {
    WebPage *page = g_pages;
    for (; page; page = page->next) {
        if (page->shown) {
            send_web_command((WebCommand){.op = C_FOCUS, .page = page});
            return 1;
        }
    }
    return 0;
}

static Cookie *read_mac_cookie(uint64_t k) {
    Cookie *cookie = calloc(1, sizeof *cookie);
    cookie->name = to_wide(read_mac_string(SEND(k, "name")));
    cookie->value = to_wide(read_mac_string(SEND(k, "value")));
    cookie->domain = to_wide(read_mac_string(SEND(k, "domain")));
    cookie->path = to_wide(read_mac_string(SEND(k, "path")));
    cookie->secure = SEND_BOOL(k, "isSecure");
    cookie->http_only = SEND_BOOL(k, "isHTTPOnly");
    uint64_t expiry_date = SEND(k, "expiresDate");
    if (expiry_date) {
        cookie->expires = objc_send_double(expiry_date, "timeIntervalSince1970");
    }
    return cookie;
}

static void send_cookie_command(int operation, uint64_t k, uint64_t block) {
    start_web_thread();
    send_web_command(
        (WebCommand){.op = operation, .cookies = k ? read_mac_cookie(k) : NULL, .block = copy_block(block)});
}

static MAC void hook_set_cookie(uint64_t self, uint64_t sel, uint64_t k, uint64_t block) {
    (void)self;
    (void)sel;
    if (k) {
        send_cookie_command(C_COOKIE, k, block);
    }
}

static MAC void hook_delete_cookie(uint64_t self, uint64_t sel, uint64_t k, uint64_t block) {
    (void)self;
    (void)sel;
    if (k) {
        send_cookie_command(C_DELCOOKIE, k, block);
    }
}

static MAC void hook_get_all_cookies(uint64_t self, uint64_t sel, uint64_t block) {
    (void)self;
    (void)sel;
    if (block) {
        send_cookie_command(C_GETCOOKIES, 0, block);
    }
}

static void remove_old_sign_in(void) {
    uint64_t cookie_list = SEND_WITH(SEND(objc_class("NSHTTPCookieStorage"), "sharedHTTPCookieStorage"),
                                     "cookiesForURL:", make_url("https://www.roblox.com/")),
             size = cookie_list ? SEND(cookie_list, "count") : 0;
    for (uint64_t i = 0; i < size; i++) {
        if (!strcmp(read_mac_string(SEND(SEND_WITH(cookie_list, "objectAtIndex:", i), "name")), ".ROBLOSECURITY")) {
            return;
        }
    }
    Cookie *cookie = calloc(1, sizeof *cookie);
    cookie->name = to_wide(".ROBLOSECURITY");
    cookie->value = to_wide("");
    cookie->domain = to_wide("");
    cookie->path = to_wide("");
    send_web_command((WebCommand){.op = C_DELCOOKIE, .cookies = cookie});
}

static void remove_registration(uint64_t controller, const char *name) {
    for (struct HandlerRegistration **link = &g_registrations; *link;) {
        struct HandlerRegistration *registration = *link;
        if (registration->controller == controller && (!name || !strcmp(registration->name, name))) {
            *link = registration->next;
            ((MacFunction1)release_address)(registration->handler);
            free(registration);
        } else {
            link = &registration->next;
        }
    }
}

static MAC void hook_add_message_handler(uint64_t self, uint64_t sel, uint64_t h, uint64_t name) {
    (void)sel;
    struct HandlerRegistration *registration = calloc(1, sizeof *registration);
    registration->controller = self;
    registration->handler = ((MacFunction1)retain_address)(h);
    snprintf(registration->name, sizeof registration->name, "%s", read_mac_string(name));
    remove_registration(self, registration->name);
    registration->next = g_registrations;
    g_registrations = registration;
    LOG_INFO("web: the app listens for '%s'", registration->name);
}

static MAC void hook_remove_message_handler(uint64_t self, uint64_t sel, uint64_t name) {
    (void)sel;
    char text[100];
    snprintf(text, sizeof text, "%s", read_mac_string(name));
    remove_registration(self, text);
}

static uint64_t real_controller_dealloc, real_web_view_dealloc;

static MAC void hook_controller_dealloc(uint64_t self, uint64_t sel) {
    remove_registration(self, NULL);
    ((MacFunction2)real_controller_dealloc)(self, sel);
}

static WebPage *get_or_create_page(uint64_t web_view) {
    WebPage *page = find_page(web_view);
    if (page) {
        return page;
    }
    start_web_thread();
    page = calloc(1, sizeof *page);
    page->web_view = web_view;
    uint64_t configuration = SEND(web_view, "configuration"), data_store = SEND(configuration, "websiteDataStore"),
             controller = SEND(configuration, "userContentController");
    page->is_private = data_store && !SEND_BOOL(data_store, "isPersistent");
    page->agent = to_wide(read_mac_string(SEND(configuration, "applicationNameForUserAgent")));
    char *text = malloc(4096);
    int k = snprintf(text, 4096, "[");
    for (struct HandlerRegistration *registration = g_registrations; registration; registration = registration->next) {
        if (registration->controller == controller && !strpbrk(registration->name, "\"\\\n") && k < 3900) {
            k += snprintf(text + k, 4096 - k, "%s\"%s\"", k > 1 ? "," : "", registration->name);
        }
    }
    snprintf(text + k, 4096 - k, "]");
    page->handler_names = text;
    page->next = g_pages;
    g_pages = page;
    if (!page->is_private) {
        remove_old_sign_in();
    }
    send_web_command((WebCommand){.op = C_OPEN, .page = page});
    if (!g_is_following) {
        g_is_following = 1;
        run_on_main_queue(0, follow_views, NULL);
    }
    return page;
}

static MAC uint64_t hook_load_request(uint64_t self, uint64_t sel, uint64_t request) {
    (void)sel;
    uint64_t url_object = request ? SEND(request, "URL") : 0;
    if (!url_object) {
        return 0;
    }
    if (g_web_unavailable) {
        show_web_missing_notice();
        return 0;
    }
    WebPage *page = get_or_create_page(self);
    const char *text = read_mac_string(SEND(url_object, "absoluteString"));
    free(page->url);
    page->url = _strdup(text);
    page->loading = 1;
    send_web_command((WebCommand){.op = C_LOAD, .page = page, .text = to_wide(text)});
    return make_navigation();
}

static MAC uint64_t hook_load_html(uint64_t self, uint64_t sel, uint64_t html, uint64_t base) {
    (void)sel;
    (void)base;
    if (g_web_unavailable) {
        return 0;
    }
    WebPage *page = get_or_create_page(self);
    send_web_command((WebCommand){.op = C_HTML, .page = page, .text = to_wide(read_mac_string(html))});
    return make_navigation();
}

static MAC void hook_evaluate_script(uint64_t self, uint64_t sel, uint64_t script, uint64_t block) {
    (void)sel;
    WebPage *page = find_page(self);
    LOG_INFO("web: the app runs a script in the page (%d characters)", (int)strlen(read_mac_string(script)));
    if (page) {
        send_web_command((WebCommand){
            .op = C_JS, .page = page, .text = to_wide(read_mac_string(script)), .block = copy_block(block)});
    } else if (block) {
        tell_main_thread((WebEvent){.kind = E_JS, .block = copy_block(block), .x = -1});
    }
}

#define MAKE_PAGE_HOOK(fn, OP)                                   \
    static MAC uint64_t fn(uint64_t self, uint64_t sel) {        \
        (void)sel;                                               \
        WebPage *w = find_page(self);                            \
        if (w)                                                   \
            send_web_command((WebCommand){.op = OP, .page = w}); \
        return make_navigation();                                \
    }

MAKE_PAGE_HOOK(hook_go_back, C_BACK)

MAKE_PAGE_HOOK(hook_go_forward, C_FWD)

MAKE_PAGE_HOOK(hook_reload, C_RELOAD)

MAKE_PAGE_HOOK(hook_stop_loading, C_STOP) static MAC int hook_can_go_back(uint64_t self, uint64_t sel) {
    (void)sel;
    WebPage *page = find_page(self);
    return page && page->back;
}

static MAC int hook_can_go_forward(uint64_t self, uint64_t sel) {
    (void)sel;
    WebPage *page = find_page(self);
    return page && page->forward;
}

static MAC int hook_is_loading(uint64_t self, uint64_t sel) {
    (void)sel;
    WebPage *page = find_page(self);
    return page && page->loading;
}

static MAC double hook_estimated_progress(uint64_t self, uint64_t sel) {
    (void)sel;
    WebPage *page = find_page(self);
    return page ? page->progress : 0;
}

static MAC uint64_t hook_url(uint64_t self, uint64_t sel) {
    (void)sel;
    WebPage *page = find_page(self);
    return page && page->url ? make_url(page->url) : 0;
}

static MAC uint64_t hook_title(uint64_t self, uint64_t sel) {
    (void)sel;
    WebPage *page = find_page(self);
    return make_mac_string(page && page->title ? page->title : "");
}

static MAC void hook_web_view_dealloc(uint64_t self, uint64_t sel) {
    WebPage *page = find_page(self);
    if (page) {
        release_page(page);
    }
    ((MacFunction2)real_web_view_dealloc)(self, sel);
}

void install_web_hooks(void) {
    uint64_t web_view_class = objc_class("WKWebView"), controller_class = objc_class("WKUserContentController"),
             color_space = objc_class("WKHTTPCookieStore"),
             replace_method = find_mac_function(LIBRARY_OBJC, "_class_replaceMethod");
    if (!web_view_class) {
        return;
    }
    objc_msg_send_address = find_mac_function(LIBRARY_OBJC, "_objc_msgSend");
    objc_msg_send_struct_address = find_mac_function(LIBRARY_OBJC, "_objc_msgSend_stret");
    set_associated_object_address = find_mac_function(LIBRARY_OBJC, "_objc_setAssociatedObject");
    get_associated_object_address = find_mac_function(LIBRARY_OBJC, "_objc_getAssociatedObject");
    retain_address = find_mac_function(LIBRARY_OBJC, "_objc_retain");
    release_address = find_mac_function(LIBRARY_OBJC, "_objc_release");
    block_copy_address = find_mac_function(LIBRARY_BLOCKS, "__Block_copy");
    block_release_address = find_mac_function(LIBRARY_BLOCKS, "__Block_release");
    create_info_class();
#define REPLACE_METHOD(c, s, f, t) ((MacFunction4)replace_method)(c, objc_selector(s), (uint64_t)f, (uint64_t)t)
    REPLACE_METHOD(web_view_class, "loadRequest:", hook_load_request, "@@:@");
    REPLACE_METHOD(web_view_class, "loadHTMLString:baseURL:", hook_load_html, "@@:@@");
    REPLACE_METHOD(web_view_class, "evaluateJavaScript:completionHandler:", hook_evaluate_script, "v@:@@?");
    REPLACE_METHOD(web_view_class, "goBack", hook_go_back, "@@:");
    REPLACE_METHOD(web_view_class, "goForward", hook_go_forward, "@@:");
    REPLACE_METHOD(web_view_class, "reload", hook_reload, "@@:");
    REPLACE_METHOD(web_view_class, "reloadFromOrigin", hook_reload, "@@:");
    REPLACE_METHOD(web_view_class, "stopLoading", hook_stop_loading, "v@:");
    REPLACE_METHOD(web_view_class, "canGoBack", hook_can_go_back, "c@:");
    REPLACE_METHOD(web_view_class, "canGoForward", hook_can_go_forward, "c@:");
    REPLACE_METHOD(web_view_class, "isLoading", hook_is_loading, "c@:");
    REPLACE_METHOD(web_view_class, "estimatedProgress", hook_estimated_progress, "d@:");
    REPLACE_METHOD(web_view_class, "URL", hook_url, "@@:");
    REPLACE_METHOD(web_view_class, "title", hook_title, "@@:");
    real_web_view_dealloc = REPLACE_METHOD(web_view_class, "dealloc", hook_web_view_dealloc, "v@:");
    real_controller_dealloc = REPLACE_METHOD(controller_class, "dealloc", hook_controller_dealloc, "v@:");
    REPLACE_METHOD(controller_class, "addScriptMessageHandler:name:", hook_add_message_handler, "v@:@@");
    REPLACE_METHOD(controller_class, "removeScriptMessageHandlerForName:", hook_remove_message_handler, "v@:@");
    REPLACE_METHOD(color_space, "setCookie:completionHandler:", hook_set_cookie, "v@:@@?");
    REPLACE_METHOD(color_space, "deleteCookie:completionHandler:", hook_delete_cookie, "v@:@@?");
    REPLACE_METHOD(color_space, "getAllCookies:", hook_get_all_cookies, "v@:@?");
}
