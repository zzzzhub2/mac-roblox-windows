#include "common.h"
#include "functions.h"
#include <GL/gl.h>
#include <GL/glext.h>
static void(APIENTRY *real_tex_parameteri)(GLenum, GLenum, GLint);
static void(APIENTRY *real_tex_parameterf)(GLenum, GLenum, GLfloat);

static void APIENTRY wrap_tex_parameteri(GLenum target, GLenum parameter, GLint value) {
    static float most;
    real_tex_parameteri(target, parameter, value);
    if (parameter != GL_TEXTURE_MIN_FILTER || (value != GL_LINEAR_MIPMAP_LINEAR && value != GL_LINEAR_MIPMAP_NEAREST)) {
        return;
    }
    if (!most) {
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &most);
        if (most > 16) {
            most = 16;
        }
        if (most < 1) {
            most = 1;
        }
        LOG_INFO("gl: %.0fx anisotropic filtering", most);
    }
    if (most > 1) {
        real_tex_parameterf(target, GL_TEXTURE_MAX_ANISOTROPY_EXT, most);
    }
}

void install_texture_filter(void **functions, int (*find_function)(const char *)) {
    int i = find_function("glTexParameteri");
    real_tex_parameterf = (void *)functions[find_function("glTexParameterf")];
    real_tex_parameteri = (void *)functions[i];
    if (!getenv("ROBLOX_NO_TEXTURE_FILTER")) {
        functions[i] = (void *)wrap_tex_parameteri;
    }
}
