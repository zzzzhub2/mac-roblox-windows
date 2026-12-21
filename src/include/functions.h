#pragma once
#include "kernel.h"
#include "app.h"

void start_discord_status(void);

void install_graphics_hooks(void);
void install_screen_hooks(void);
void log_input_state(void);

void choose_graphics_card(void);
unsigned gpu_memory_mb(void);

void install_picture_hooks(void **functions, int (*find_function)(const char *));

void install_texture_filter(void **functions, int (*find_function)(const char *));

void install_texture_hooks(void **functions, int (*find_function)(const char *));

int fd_get_kqueue(int fd);

const char *link_target(const char *path);
void load_links(void);
void mac_path_to_host(const char *mac_path, char *out, size_t size);
const char *next_link_in_folder(const char *folder, int *position);
void resolve_links(char *path, size_t capacity, int keep_last);

int kqueue_collect_workloop(void *queue_handle, uint64_t events, int max, uint64_t data, uint64_t data_size);
int kqueue_collect_workq(int bucket, uint64_t events, int max, uint64_t data, uint64_t data_size);
int kqueue_release_workloop(void *queue_handle);
void kqueue_return_changes(void *queue_handle, uint64_t events, int count);

uint32_t mach_iokit_port(void);

void install_network_hooks(void);
int set_helper_answer(const void *data, int count);
void write_resolv_conf(const char *path);

void install_rwlock_hooks(void);

int is_mac_code(uint64_t rip);
void report_speed(double fps, double worst_ms);
void run_fault_test(int kind);

void request_event_worker(int bucket);
void request_workloop_worker(void *queue_handle, int qos);

void install_window_server_hooks(void);

uint8_t *allocate_trampoline(uint64_t near_address);
void install_objc_hooks(void);

MacImage *find_disk_library(MacImage *from, const char *path);
void fix_up_macho(MacImage *image);

const uint8_t *find_in_trie(const uint8_t *start, const uint8_t *end, const char *text);
int is_cache_syscall(uint64_t rip);
int load_cache_piece(uint64_t addr);
void record_used_cache_pages(void);

void install_audio_hooks(void);

void install_alert_hooks(void);

void install_web_hooks(void);
int refocus_web_page(void);
