#pragma once
#include "kernel.h"
#include <wchar.h>

HWND get_game_window(uint64_t *nswin, int *w, int *h);
void show_web_missing_notice(void);

typedef struct WebPage {
    struct WebPage *next;
    uint64_t web_view;
    int is_private;
    char *handler_names;
    wchar_t *agent;

    char *url, *title;
    int loading, back, forward;
    double progress;
    RECT rect;
    int shown, has_bar, away;
    wchar_t wanted_bar_title[200];

    HWND window;
    struct ICoreWebView2Controller *controller;
    struct ICoreWebView2 *view;
    struct WebCommand *waiting;
    int closing, cookies_out, visible, hot_button, can_back, bar_height;
    RECT current_rect;
    wchar_t bar_title[200];
    UINT64 navigation_id;
} WebPage;

typedef struct Cookie {
    struct Cookie *next;
    wchar_t *name, *value, *domain, *path;
    double expires;
    int secure, http_only;
} Cookie;

enum {
    C_OPEN,
    C_LOAD,
    C_HTML,
    C_JS,
    C_BACK,
    C_FWD,
    C_RELOAD,
    C_STOP,
    C_PLACE,
    C_CLOSE,
    C_COOKIE,
    C_DELCOOKIE,
    C_GETCOOKIES,
    C_FOCUS
};

typedef struct WebCommand {
    struct WebCommand *next;
    int op;
    WebPage *page;
    wchar_t *text;
    uint64_t block;
    RECT rect;
    int shown, has_bar;
    Cookie *cookies;
} WebCommand;

void start_web_thread(void);
void send_web_command(WebCommand command);
extern volatile LONG g_web_unavailable;

enum { E_MSG, E_START, E_COMMIT, E_DONE, E_BROKEN, E_TITLE, E_NAV, E_JS, E_COOKIES, E_DIED, E_DEADENGINE, E_PRESS };

typedef struct PageQuestion {
    HANDLE answered;
    volatile LONG answer;
} PageQuestion;

typedef struct WebEvent {
    int kind;
    WebPage *page;
    char *text, *text2;
    int x, y;
    uint64_t block;
    PageQuestion *question;
    Cookie *cookies;
} WebEvent;

void tell_main_thread(WebEvent event);

wchar_t *to_wide(const char *text);
char *to_utf8(const wchar_t *wide_text);
void free_cookies(Cookie *k);
