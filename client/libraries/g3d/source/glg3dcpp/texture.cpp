// texture.cpp
// Part of the G3D graphics library.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#include <GL/gl.h>
#include <GLG3D/glcalls.h>

namespace G3D
{
GLenum getCurrentBuffer(bool useBack)
{
    GLenum draw = glGetInteger(GL_DRAW_BUFFER);
    if (useBack) {
        switch (draw) {
        case GL_FRONT_LEFT:
        case GL_BACK_LEFT:
            return GL_BACK_LEFT;
        case GL_FRONT_RIGHT:
        case GL_BACK_RIGHT:
            return GL_BACK_RIGHT;
        default:
            return draw;
        }
    } else {
        switch (draw) {
        case GL_FRONT_LEFT:
        case GL_BACK_LEFT:
            return GL_FRONT_LEFT;
        case GL_FRONT_RIGHT:
        case GL_BACK_RIGHT:
            return GL_FRONT_RIGHT;
        default:
            return draw;
        }
    }
}
}
