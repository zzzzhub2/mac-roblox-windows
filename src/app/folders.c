#include "app.h"
#include "functions.h"

int file_exists(const char *path) {
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
}

void create_folders(const char *path) {
    char folder[MAX_PATH * 2];
    snprintf(folder, sizeof folder, "%s", path);
    for (char *slash = strchr(folder, '\\'); slash; slash = strchr(slash + 1, '\\')) {
        *slash = 0;
        CreateDirectoryA(folder, NULL);
        *slash = '\\';
    }
}

void delete_folder(const char *path) {
    char pattern[MAX_PATH * 2], item[MAX_PATH * 2];
    WIN32_FIND_DATAA found;
    snprintf(pattern, sizeof pattern, "%s\\*", path);
    HANDLE search = FindFirstFileA(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        if (!strcmp(found.cFileName, ".") || !strcmp(found.cFileName, "..")) {
            continue;
        }
        snprintf(item, sizeof item, "%s\\%s", path, found.cFileName);
        int is_folder = (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        int is_link = (found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
        if (is_folder && !is_link) {
            delete_folder(item);
        } else if (is_folder) {
            RemoveDirectoryA(item);
        } else {
            SetFileAttributesA(item, FILE_ATTRIBUTE_NORMAL);
            DeleteFileA(item);
        }
    } while (FindNextFileA(search, &found));
    FindClose(search);
    RemoveDirectoryA(path);
}
