#pragma once
#include "common.h"

#define CREDIT_TEXT L"made by pibbly (@credential_ on discord)"

extern char g_files_dir[MAX_PATH];
extern char g_mac_root[MAX_PATH];
extern int g_is_packed;

int find_mac_files(void);
int open_packed_files(char *folder, size_t size);
int decompress_chunk(const void *source, size_t size, void *destination, size_t length);

void start_launcher(void);
void show_launcher(int visible);
void set_status(const wchar_t *text, int progress);
void signal_launcher(int closing);
int is_background_test(void);
void add_credit_label(HWND window);
void show_file_name(HWND label, const wchar_t *before, const wchar_t *path);

void create_loading_status(const char *run_id);
void read_loading_file(wchar_t *text, size_t size);
void report_loading_file(const char *path);
void stop_loading_reports(void);

void start_graphics_check(void);
int prepare_graphics(void);
int is_software_graphics(void);
void load_software_graphics(void);

void update_roblox(void);
int undo_roblox_update(void);
void keep_roblox_update(void);
int read_roblox_version(char *version, size_t size);

int file_exists(const char *path);
void create_folders(const char *path);
void delete_folder(const char *path);

int ask_player(const wchar_t *title, const wchar_t *text, int button_count, const wchar_t *const *buttons);
