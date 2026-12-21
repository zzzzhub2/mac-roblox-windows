#define COBJMACROS
#include "app.h"
#include "functions.h"
#include "kernel.h"
#include <wincodec.h>
WINOLEAPI CoIncrementMTAUsage(void **cookie);
#include <GL/gl.h>
#include <GL/glext.h>
#define SIGNATURE_SIZE 16
#define SIGNATURE_BYTES (SIGNATURE_SIZE * SIGNATURE_SIZE * 4)
#define MAX_OWN_TEXTURES 1024

typedef struct {
    uint16_t width, height;
    char path[248];
    uint8_t signature[SIGNATURE_BYTES];
} Picture;

extern char g_data_folder[MAX_PATH];
static Picture *g_pictures;
static int g_picture_count;
static volatile LONG g_pictures_ready;
static IWICImagingFactory *g_image_factory;
static GLuint g_replaced_textures[1 << 16];
static GLuint g_own_textures[MAX_OWN_TEXTURES];
static volatile LONG g_own_texture_count;
static void(APIENTRY *real_bind_texture)(GLenum, GLuint), (APIENTRY * real_delete_textures)(GLsizei, const GLuint *);
static void(APIENTRY *real_tex_sub_image_2d)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum,
                                             const void *);
static void(APIENTRY *real_tex_image_2d)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *);
static void(APIENTRY *real_generate_mipmap)(GLenum);

static void picture_signature(const uint8_t *pixels, int w, int h, uint8_t *signature) {
    for (int y = 0; y < SIGNATURE_SIZE; y++) {
        for (int x = 0; x < SIGNATURE_SIZE; x++) {
            int left = x * w / SIGNATURE_SIZE, right = (x + 1) * w / SIGNATURE_SIZE, top_edge = y * h / SIGNATURE_SIZE,
                bottom_edge = (y + 1) * h / SIGNATURE_SIZE;
            unsigned sums[4] = {0}, pixel_count = (unsigned)((right - left) * (bottom_edge - top_edge));
            for (int j = top_edge; j < bottom_edge; j++) {
                for (int i = left; i < right; i++) {
                    const uint8_t *bytes = pixels + (j * w + i) * 4;
                    for (int k = 0; k < 3; k++) {
                        sums[k] += bytes[k] * bytes[3] / 255;
                    }
                    sums[3] += bytes[3];
                }
            }
            for (int k = 0; k < 4; k++) {
                signature[(y * SIGNATURE_SIZE + x) * 4 + k] = (uint8_t)(pixel_count ? sums[k] / pixel_count : 0);
            }
        }
    }
}

static uint8_t *decode_picture(Picture *picture) {
    char text[512], host_file[1024];
    wchar_t path[1024];
    snprintf(text, sizeof text, "/Applications/Roblox.app/Contents/Resources/%s", picture->path);
    mac_path_to_host(text, host_file, sizeof host_file);
    MultiByteToWideChar(CP_UTF8, 0, host_file, -1, path, 1024);
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *picture_frame = NULL;
    IWICBitmapSource *source = NULL;
    UINT w = 0, h = 0;
    uint8_t *pixels = NULL;
    if (SUCCEEDED(IWICImagingFactory_CreateDecoderFromFilename(g_image_factory, path, NULL, GENERIC_READ,
                                                               WICDecodeMetadataCacheOnDemand, &decoder)) &&
        SUCCEEDED(IWICBitmapDecoder_GetFrame(decoder, 0, &picture_frame)) &&
        SUCCEEDED(WICConvertBitmapSource(&GUID_WICPixelFormat32bppRGBA, (IWICBitmapSource *)picture_frame, &source))) {
        IWICBitmapSource_GetSize(source, &w, &h);
        if (!picture->width && (w > h ? w : h) >= 128 && (w < h ? w : h) >= 32 && w <= 4096 && h <= 4096) {
            picture->width = (uint16_t)w;
            picture->height = (uint16_t)h;
        }
        if (w == picture->width && h == picture->height) {
            pixels = malloc((size_t)w * h * 4);
            if (FAILED(IWICBitmapSource_CopyPixels(source, NULL, w * 4, w * h * 4, pixels))) {
                free(pixels);
                pixels = NULL;
            }
        }
    }
    if (source) {
        IWICBitmapSource_Release(source);
    }
    if (picture_frame) {
        IWICBitmapFrameDecode_Release(picture_frame);
    }
    if (decoder) {
        IWICBitmapDecoder_Release(decoder);
    }
    return pixels;
}

#define PICTURES_FOLDER "/Applications/Roblox.app/Contents/Resources"

static int is_picture_name(const char *name) {
    const char *ending = strrchr(name, '.');
    return ending && (!_stricmp(ending, ".png") || !_stricmp(ending, ".jpg"));
}

static void add_picture(const char *relative_path, Picture **pictures, int *count, int *capacity) {
    Picture picture = {0};
    if (strlen(relative_path) >= sizeof picture.path) {
        return;
    }
    strcpy(picture.path, relative_path);
    uint8_t *pixels = decode_picture(&picture);
    if (!pixels) {
        return;
    }
    picture_signature(pixels, picture.width, picture.height, picture.signature);
    free(pixels);
    for (int i = 0; i < *count; i++) {
        const Picture *other = &(*pictures)[i];
        if (other->width == picture.width && other->height == picture.height &&
            !memcmp(other->signature, picture.signature, SIGNATURE_BYTES)) {
            return;
        }
    }
    if (*count == *capacity) {
        *capacity = *capacity ? *capacity * 2 : 512;
        *pictures = realloc(*pictures, *capacity * sizeof(Picture));
    }
    (*pictures)[(*count)++] = picture;
}

static void add_pictures_in_folder(const char *relative_folder, Picture **pictures, int *count, int *capacity) {
    char mac_path[1024], host_path[1024], relative_path[1024];
    snprintf(mac_path, sizeof mac_path, PICTURES_FOLDER "%s%s", relative_folder[0] ? "/" : "", relative_folder);
    mac_path_to_host(mac_path, host_path, sizeof host_path - 2);
    strcat(host_path, "\\*");
    WIN32_FIND_DATAA found;
    HANDLE search = FindFirstFileA(host_path, &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        if (found.cFileName[0] == '.') {
            continue;
        }
        snprintf(relative_path, sizeof relative_path, "%s%s%s", relative_folder, relative_folder[0] ? "/" : "",
                 found.cFileName);
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            add_pictures_in_folder(relative_path, pictures, count, capacity);
        } else if (is_picture_name(found.cFileName)) {
            add_picture(relative_path, pictures, count, capacity);
        }
    } while (FindNextFileA(search, &found));
    FindClose(search);
}

static void delete_old_lists(void) {
    char pattern[MAX_PATH * 2], path[MAX_PATH * 3];
    WIN32_FIND_DATAA found;
    snprintf(pattern, sizeof pattern, "%s\\pictures-*.bin", g_data_folder);
    HANDLE search = FindFirstFileA(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        snprintf(path, sizeof path, "%s\\%s", g_data_folder, found.cFileName);
        DeleteFileA(path);
    } while (FindNextFileA(search, &found));
    FindClose(search);
}

static void make_picture_list(const char *list_path) {
    int capacity = 0;
    ULONGLONG started = GetTickCount64();
    add_pictures_in_folder("", &g_pictures, &g_picture_count, &capacity);
    delete_old_lists();
    FILE *file = fopen(list_path, "wb");
    if (file) {
        fwrite(g_pictures, sizeof(Picture), g_picture_count, file);
        fclose(file);
    }
    LOG_INFO("pictures: made the list for this version of Roblox in %llu ms", GetTickCount64() - started);
}

static int read_picture_list(const char *list_path) {
    FILE *file = fopen(list_path, "rb");
    if (!file) {
        return 0;
    }
    fseek(file, 0, SEEK_END);
    long count = ftell(file) / (long)sizeof(Picture);
    fseek(file, 0, SEEK_SET);
    g_pictures = malloc(count * sizeof(Picture) + 1);
    g_picture_count = (int)fread(g_pictures, sizeof(Picture), count, file);
    fclose(file);
    return 1;
}

static DWORD WINAPI load_pictures_thread(LPVOID context) {
    (void)context;
    {
        static void *com_cookie;
        CoIncrementMTAUsage(&com_cookie);
    }
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (FAILED(CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory,
                                (void **)&g_image_factory))) {
        return 0;
    }
    char version[64] = "unknown", list_path[MAX_PATH * 2];
    read_roblox_version(version, sizeof version);
    snprintf(list_path, sizeof list_path, "%s\\pictures-%s.bin", g_data_folder, version);
    if (!read_picture_list(list_path)) {
        make_picture_list(list_path);
    }
    InterlockedExchange(&g_pictures_ready, 1);
    LOG_INFO("pictures: %d of the app's own indexed", g_picture_count);
    return 0;
}

static int is_replaced_texture(GLuint texture) {
    for (LONG i = 0; i < g_own_texture_count; i++) {
        if (g_own_textures[i] == texture) {
            return 1;
        }
    }
    return 0;
}

static void APIENTRY wrap_bind_texture(GLenum target, GLuint id) {
    if (target == GL_TEXTURE_2D && id < (1 << 16) && g_replaced_textures[id]) {
        id = g_replaced_textures[id];
    }
    real_bind_texture(target, id);
}

static void APIENTRY wrap_delete_textures(GLsizei size, const GLuint *textures) {
    if (g_own_texture_count) {
        for (GLsizei i = 0; i < size; i++) {
            if (textures[i] < (1 << 16) && g_replaced_textures[textures[i]]) {
                GLuint replacement = g_replaced_textures[textures[i]];
                g_replaced_textures[textures[i]] = 0;
                for (LONG k = 0; k < g_own_texture_count; k++) {
                    if (g_own_textures[k] == replacement) {
                        g_own_textures[k] = g_own_textures[g_own_texture_count - 1];
                        g_own_texture_count--;
                        break;
                    }
                }
                real_delete_textures(1, &replacement);
            }
        }
    }
    real_delete_textures(size, textures);
}

static void APIENTRY wrap_tex_sub_image_2d(GLenum target, GLint level, GLint x, GLint y, GLsizei width, GLsizei height,
                                           GLenum internal_format, GLenum type, const void *data) {
    GLint current = 0;
    if (target == GL_TEXTURE_2D && g_own_texture_count) {
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &current);
        if (is_replaced_texture((GLuint)current)) {
            GLuint original = 0;
            for (GLuint i = 1; i < (1 << 16); i++) {
                if (g_replaced_textures[i] == (GLuint)current) {
                    original = i;
                    break;
                }
            }
            real_bind_texture(target, original);
            real_tex_sub_image_2d(target, level, x, y, width, height, internal_format, type, data);
            real_bind_texture(target, (GLuint)current);
            return;
        }
    }
    real_tex_sub_image_2d(target, level, x, y, width, height, internal_format, type, data);
    if (target != GL_TEXTURE_2D || level || x || y || width < 16 || height < 8 || width > 1024 || height > 1024 ||
        internal_format != GL_RGBA || type != GL_UNSIGNED_BYTE || !data || !g_pictures_ready ||
        g_own_texture_count >= MAX_OWN_TEXTURES) {
        return;
    }
    int best_index = -1, cand = 0;
    unsigned best = ~0u, next = ~0u, mass = 0;
    uint8_t signature[SIGNATURE_BYTES];
    for (int i = 0; i < g_picture_count; i++) {
        int k = 1;
        while (k < 6 && (g_pictures[i].width >> k) > width) {
            k++;
        }
        if (g_pictures[i].width >> k != width || g_pictures[i].height >> k != height) {
            continue;
        }
        if (!cand++) {
            GLint unpack_buffer = 0;
            glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &unpack_buffer);
            if (unpack_buffer) {
                return;
            }
            picture_signature(data, width, height, signature);
            for (int pixel = 0; pixel < SIGNATURE_BYTES; pixel++) {
                mass += signature[pixel];
            }
        }
        unsigned difference = 0;
        for (int pixel = 0; pixel < SIGNATURE_BYTES; pixel++) {
            difference += (unsigned)abs(signature[pixel] - g_pictures[i].signature[pixel]);
        }
        if (difference < best) {
            next = best;
            best = difference;
            best_index = i;
        } else if (difference < next) {
            next = difference;
        }
    }
    if (best_index < 0 || mass < 4000 || best > mass / 6 || (cand > 1 && next < best * 3 + mass / 50)) {
        return;
    }
    current = 0;
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &current);
    if (current <= 0 || current >= (1 << 16) || g_replaced_textures[current]) {
        return;
    }
    Picture *picture = &g_pictures[best_index];
    int WRAP_GL_FUNCTION = picture->width, full_height = picture->height;
    uint8_t *full = decode_picture(picture);
    if (!full) {
        return;
    }
    for (int j = 0; j < full_height; j++) {
        for (int i = 0; i < WRAP_GL_FUNCTION; i++) {
            uint8_t *pixel = full + (j * WRAP_GL_FUNCTION + i) * 4;
            if (!pixel[3]) {
                memcpy(pixel,
                       (const uint8_t *)data + ((j * height / full_height) * width + i * width / WRAP_GL_FUNCTION) * 4,
                       3);
            }
        }
    }
    static const GLenum parameter_names[] = {GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER, GL_TEXTURE_WRAP_S,
                                             GL_TEXTURE_WRAP_T};
    GLint parameter_values[4];
    for (int i = 0; i < 4; i++) {
        glGetTexParameteriv(target, parameter_names[i], &parameter_values[i]);
    }
    GLint alignment, row_length, skipped_rows, skipped_pixels;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &alignment);
    glGetIntegerv(GL_UNPACK_ROW_LENGTH, &row_length);
    glGetIntegerv(GL_UNPACK_SKIP_ROWS, &skipped_rows);
    glGetIntegerv(GL_UNPACK_SKIP_PIXELS, &skipped_pixels);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
    GLuint new_texture;
    glGenTextures(1, &new_texture);
    real_bind_texture(target, new_texture);
    real_tex_image_2d(target, 0, GL_RGBA8, WRAP_GL_FUNCTION, full_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, full);
    real_generate_mipmap(target);
    for (int i = 0; i < 4; i++) {
        glTexParameteri(target, parameter_names[i], parameter_values[i]);
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, alignment);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, row_length);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, skipped_rows);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, skipped_pixels);
    free(full);
    g_own_textures[g_own_texture_count++] = new_texture;
    g_replaced_textures[current] = new_texture;
    const char *file_name = strrchr(picture->path, '/');
    LOG_INFO("pictures: %s uploaded at %dx%d, drawing it at %dx%d (%.2f%% off)",
             file_name ? file_name + 1 : picture->path, width, height, WRAP_GL_FUNCTION, full_height,
             best * 100.0 / mass);
}

void install_picture_hooks(void **functions, int (*find_function)(const char *)) {
    if (getenv("ROBLOX_NO_SHARP_PICTURES")) {
        return;
    }
#define WRAP_GL_FUNCTION(n, w, o)                \
    do {                                         \
        int i = find_function(n);                \
        o = (void *)functions[i];                \
        if (w)                                   \
            functions[i] = (void *)(uintptr_t)w; \
    } while (0)
    WRAP_GL_FUNCTION("glTexImage2D", 0, real_tex_image_2d);
    WRAP_GL_FUNCTION("glGenerateMipmap", 0, real_generate_mipmap);
    WRAP_GL_FUNCTION("glBindTexture", wrap_bind_texture, real_bind_texture);
    WRAP_GL_FUNCTION("glDeleteTextures", wrap_delete_textures, real_delete_textures);
    WRAP_GL_FUNCTION("glTexSubImage2D", wrap_tex_sub_image_2d, real_tex_sub_image_2d);
    CloseHandle(CreateThread(NULL, 0, load_pictures_thread, NULL, 0, NULL));
}
