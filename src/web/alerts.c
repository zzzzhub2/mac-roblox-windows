#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include "app.h"
#include "functions.h"
#include "mac_libraries.h"
#include "web.h"
#include <commctrl.h>

typedef struct {
    wchar_t *title, *text, *buttons[6];
    int button_count;
    uint64_t block;
    int result;
    HANDLE done;
} Alert;

typedef struct {
    uint64_t isa;
    int32_t flags, res;
    uint64_t invoke;
} BlockHeader;

static int show_question(Alert *alert) {
    if (getenv("ROBLOX_TEST_ALERT")) {
        return atoi(getenv("ROBLOX_TEST_ALERT")) % alert->button_count;
    }
    if (getenv("ROBLOX_BACKGROUND_TEST")) {
        return alert->button_count - 1;
    }

    wchar_t shell_path[MAX_PATH];
    GetSystemDirectoryW(shell_path, MAX_PATH - 16);
    wcscat(shell_path, L"\\shell32.dll");
    ACTCTXW activation = {.cbSize = sizeof activation,
                          .dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID,
                          .lpSource = shell_path,
                          .lpResourceName = MAKEINTRESOURCEW(124)};
    HANDLE activation_context = CreateActCtxW(&activation);
    ULONG_PTR activation_cookie = 0;
    int is_active =
            activation_context != INVALID_HANDLE_VALUE && ActivateActCtx(activation_context, &activation_cookie),
        answer = -1;
    HMODULE module = LoadLibraryW(L"comctl32.dll");
    typedef HRESULT(WINAPI * TaskDialogFunction)(const TASKDIALOGCONFIG *, int *, int *, BOOL *);
    TaskDialogFunction show_dialog =
        module ? (TaskDialogFunction)(void *)GetProcAddress(module, "TaskDialogIndirect") : NULL;
    TASKDIALOG_BUTTON buttons[6];
    for (int i = 0; i < alert->button_count; i++) {
        buttons[i] = (TASKDIALOG_BUTTON){100 + i, alert->buttons[i]};
    }
    TASKDIALOGCONFIG config = {.cbSize = sizeof config,
                               .hwndParent = get_game_window(NULL, NULL, NULL),
                               .dwFlags = (get_game_window(NULL, NULL, NULL) ? TDF_POSITION_RELATIVE_TO_WINDOW : 0) |
                                          (alert->button_count > 1 ? TDF_ALLOW_DIALOG_CANCELLATION : 0),
                               .pszWindowTitle = L"Roblox",
                               .pszMainInstruction = alert->title,
                               .pszContent = alert->text,
                               .cButtons = alert->button_count,
                               .pButtons = buttons,
                               .nDefaultButton = 100};
    if (!show_dialog || FAILED(show_dialog(&config, &answer, NULL, NULL))) {
        size_t size = wcslen(alert->title) + wcslen(alert->text) + 3;
        wchar_t *wide_text = malloc(size * 2);
        swprintf(wide_text, size, L"%ls\n\n%ls", alert->title, alert->text);
        answer = MessageBoxW(config.hwndParent, wide_text, L"Roblox",
                             (alert->button_count > 1 ? MB_OKCANCEL : MB_OK) | MB_ICONQUESTION) == IDOK
                     ? 100
                     : 100 + alert->button_count - 1;
        free(wide_text);
    }
    if (is_active) {
        DeactivateActCtx(0, activation_cookie);
    }
    if (activation_context != INVALID_HANDLE_VALUE) {
        ReleaseActCtx(activation_context);
    }
    return answer >= 100 && answer < 100 + alert->button_count ? answer - 100 : alert->button_count - 1;
}

int ask_player(const wchar_t *title, const wchar_t *text, int button_count, const wchar_t *const *buttons) {
    Alert alert = {.title = (wchar_t *)title, .text = (wchar_t *)text, .button_count = button_count};
    for (int i = 0; i < button_count; i++) {
        alert.buttons[i] = (wchar_t *)buttons[i];
    }
    return show_question(&alert);
}

static void free_alert(Alert *alert) {
    free(alert->title);
    free(alert->text);
    for (int i = 0; i < alert->button_count; i++) {
        free(alert->buttons[i]);
    }
    free(alert);
}

static MAC void send_answer(void *data) {
    Alert *alert = data;
    LOG_INFO("alert: answered %d of %d", alert->result + 1, alert->button_count);
    if (alert->block) {
        ((MacFunction2)((BlockHeader *)alert->block)->invoke)(alert->block, 1000 + alert->result);
        ((MacFunction1)find_mac_function(LIBRARY_BLOCKS, "__Block_release"))(alert->block);
    }
    free_alert(alert);
}

static DWORD WINAPI alert_thread(LPVOID context) {
    Alert *alert = context;
    alert->result = show_question(alert);
    if (alert->done) {
        SetEvent(alert->done);
    } else {
        run_on_main_queue(0, send_answer, alert);
    }
    return 0;
}

static wchar_t *read_alert_text(uint64_t object, const char *sel) {
    uint64_t mac_string = objc_send(object, sel, 0, 0, 0, 0);
    return to_wide(mac_string ? (const char *)objc_send(mac_string, "UTF8String", 0, 0, 0, 0) : "");
}

static Alert *read_alert(uint64_t self) {
    Alert *alert = calloc(1, sizeof *alert);
    alert->title = read_alert_text(self, "messageText");
    alert->text = read_alert_text(self, "informativeText");
    uint64_t button_list = objc_send(self, "buttons", 0, 0, 0, 0),
             size = button_list ? objc_send(button_list, "count", 0, 0, 0, 0) : 0;
    if (size > 6) {
        size = 6;
    }
    for (uint64_t i = 0; i < size; i++) {
        alert->buttons[alert->button_count++] =
            read_alert_text(objc_send(button_list, "objectAtIndex:", i, 0, 0, 0), "title");
    }
    if (!alert->button_count) {
        alert->buttons[alert->button_count++] = to_wide("OK");
    }
    LOG_INFO("alert: '%ls' with %d buttons", alert->title, alert->button_count);
    return alert;
}

static int show_alert(Alert *alert) {
    HANDLE handle = CreateThread(NULL, 0, alert_thread, alert, 0, NULL);
    if (handle) {
        CloseHandle(handle);
    }
    return handle != NULL;
}

static MAC int64_t hook_run_modal(uint64_t self, uint64_t sel) {
    (void)sel;
    Alert *alert = read_alert(self);
    alert->done = CreateEventW(0, 1, 0, 0);
    if (show_alert(alert)) {
        WaitForSingleObject(alert->done, INFINITE);
    }
    CloseHandle(alert->done);
    int result = alert->result;
    LOG_INFO("alert: answered %d of %d", result + 1, alert->button_count);
    free_alert(alert);
    return 1000 + result;
}

static MAC void hook_begin_sheet(uint64_t self, uint64_t sel, uint64_t parent_window, uint64_t block) {
    (void)sel;
    (void)parent_window;
    Alert *alert = read_alert(self);
    alert->block = block ? ((MacFunction1)find_mac_function(LIBRARY_BLOCKS, "__Block_copy"))(block) : 0;
    show_alert(alert);
}

void install_alert_hooks(void) {
    uint64_t alert_class = objc_class("NSAlert"),
             replace_method = find_mac_function("/usr/lib/libobjc.A.dylib", "_class_replaceMethod");
    ((MacFunction4)replace_method)(alert_class, objc_selector("runModal"), (uint64_t)hook_run_modal, (uint64_t)"q@:");
    ((MacFunction4)replace_method)(alert_class, objc_selector("beginSheetModalForWindow:completionHandler:"),
                                   (uint64_t)hook_begin_sheet, (uint64_t)"v@:@@?");
}
