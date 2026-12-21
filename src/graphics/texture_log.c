#include "common.h"
#include "functions.h"
#include <GL/gl.h>
#include <GL/glext.h>
static void *real_tex_storage_2d, *real_tex_image_2d, *real_compressed_tex_image_2d, *real_compressed_tex_sub_image_2d,
    *real_tex_sub_image_2d, *real_tex_parameteri, *real_tex_parameterf, *real_sampler_parameteri,
    *real_sampler_parameterf, *real_generate_mipmap;

static void APIENTRY wrap_tex_storage_2d(GLenum target, GLsizei levels, GLenum internal_format, GLsizei width,
                                         GLsizei height) {
    LOG_INFO("gltex: storage %#x levels %d fmt %#x %dx%d", target, levels, internal_format, width, height);
    ((PFNGLTEXSTORAGE2DPROC)real_tex_storage_2d)(target, levels, internal_format, width, height);
}

static void APIENTRY wrap_tex_image_2d(GLenum target, GLint level, GLint i, GLsizei width, GLsizei height, GLint border,
                                       GLenum internal_format, GLenum type, const void *data) {
    LOG_INFO("gltex: image %#x level %d fmt %#x %dx%d data %d", target, level, i, width, height, data != 0);
    ((void(APIENTRY *)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *))real_tex_image_2d)(
        target, level, i, width, height, border, internal_format, type, data);
}

static void APIENTRY wrap_compressed_tex_image_2d(GLenum target, GLint level, GLenum i, GLsizei width, GLsizei height,
                                                  GLint border, GLsizei size, const void *data) {
    LOG_INFO("gltex: compressed %#x level %d fmt %#x %dx%d", target, level, i, width, height);
    ((PFNGLCOMPRESSEDTEXIMAGE2DPROC)real_compressed_tex_image_2d)(target, level, i, width, height, border, size, data);
}

static void APIENTRY wrap_compressed_tex_sub_image_2d(GLenum target, GLint level, GLint x, GLint y, GLsizei width,
                                                      GLsizei height, GLenum internal_format, GLsizei size,
                                                      const void *data) {
    LOG_INFO("gltex: compressed sub %#x level %d fmt %#x %d,%d %dx%d", target, level, internal_format, x, y, width,
             height);
    ((PFNGLCOMPRESSEDTEXSUBIMAGE2DPROC)real_compressed_tex_sub_image_2d)(target, level, x, y, width, height,
                                                                         internal_format, size, data);
}

static int g_texture_number;

static void APIENTRY wrap_tex_sub_image_2d(GLenum target, GLint level, GLint x, GLint y, GLsizei width, GLsizei height,
                                           GLenum internal_format, GLenum type, const void *data) {
    LOG_INFO("gltex: sub %#x level %d %d,%d %dx%d", target, level, x, y, width, height);
    {
        GLint unpack_buffer = 0;
        glGetIntegerv(0x88EF, &unpack_buffer);
        GLint id = 0;
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &id);
        if (!unpack_buffer && data && internal_format == GL_RGBA && type == GL_UNSIGNED_BYTE &&
            target == GL_TEXTURE_2D && width * height >= 16) {
            char text[200];
            snprintf(text, sizeof text, "build/tex/%05d_t%d_l%d_%dx%d.rgba", ++g_texture_number, id, level, width,
                     height);
            FILE *file = fopen(text, "wb");
            if (file) {
                fwrite(data, 4, (size_t)width * height, file);
                fclose(file);
            }
        } else {
            LOG_INFO("gltex: not saved (pbo %d, fmt %#x/%#x, tex %d)", unpack_buffer, internal_format, type, id);
        }
    }
    ((void(APIENTRY *)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum,
                       const void *))real_tex_sub_image_2d)(target, level, x, y, width, height, internal_format, type,
                                                            data);
}

static void APIENTRY wrap_tex_parameteri(GLenum target, GLenum parameter, GLint value) {
    LOG_INFO("gltex: texparam %#x %#x = %#x", target, parameter, value);
    ((void(APIENTRY *)(GLenum, GLenum, GLint))real_tex_parameteri)(target, parameter, value);
}

static void APIENTRY wrap_tex_parameterf(GLenum target, GLenum parameter, GLfloat value) {
    LOG_INFO("gltex: texparamf %#x %#x = %g", target, parameter, value);
    ((void(APIENTRY *)(GLenum, GLenum, GLfloat))real_tex_parameterf)(target, parameter, value);
}

static void APIENTRY wrap_sampler_parameteri(GLuint object, GLenum parameter, GLint value) {
    LOG_INFO("gltex: sampler %u %#x = %#x", object, parameter, value);
    ((PFNGLSAMPLERPARAMETERIPROC)real_sampler_parameteri)(object, parameter, value);
}

static void APIENTRY wrap_sampler_parameterf(GLuint object, GLenum parameter, GLfloat value) {
    LOG_INFO("gltex: samplerf %u %#x = %g", object, parameter, value);
    ((PFNGLSAMPLERPARAMETERFPROC)real_sampler_parameterf)(object, parameter, value);
}

static void APIENTRY wrap_generate_mipmap(GLenum target) {
    LOG_INFO("gltex: generate mipmaps %#x", target);
    ((PFNGLGENERATEMIPMAPPROC)real_generate_mipmap)(target);
}

void install_texture_hooks(void **functions, int (*find_function)(const char *)) {
    if (!getenv("ROBLOX_LOG_TEXTURES")) {
        return;
    }
#define WRAP_GL_FUNCTION(n, w, o)                        \
    do {                                                 \
        int i = find_function(n);                        \
        if (functions[i] && functions[i] != (void *)w) { \
            o = functions[i];                            \
            functions[i] = (void *)w;                    \
        }                                                \
    } while (0)
    WRAP_GL_FUNCTION("glTexStorage2D", wrap_tex_storage_2d, real_tex_storage_2d);
    WRAP_GL_FUNCTION("glTexImage2D", wrap_tex_image_2d, real_tex_image_2d);
    WRAP_GL_FUNCTION("glCompressedTexImage2D", wrap_compressed_tex_image_2d, real_compressed_tex_image_2d);
    WRAP_GL_FUNCTION("glCompressedTexSubImage2D", wrap_compressed_tex_sub_image_2d, real_compressed_tex_sub_image_2d);
    WRAP_GL_FUNCTION("glTexSubImage2D", wrap_tex_sub_image_2d, real_tex_sub_image_2d);
    WRAP_GL_FUNCTION("glTexParameteri", wrap_tex_parameteri, real_tex_parameteri);
    WRAP_GL_FUNCTION("glTexParameterf", wrap_tex_parameterf, real_tex_parameterf);
    WRAP_GL_FUNCTION("glSamplerParameteri", wrap_sampler_parameteri, real_sampler_parameteri);
    WRAP_GL_FUNCTION("glSamplerParameterf", wrap_sampler_parameterf, real_sampler_parameterf);
    WRAP_GL_FUNCTION("glGenerateMipmap", wrap_generate_mipmap, real_generate_mipmap);
}
