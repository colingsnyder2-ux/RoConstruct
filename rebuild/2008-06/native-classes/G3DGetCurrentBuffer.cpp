// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/g3d-6.09/source/include
// G3D::getCurrentBuffer(bool) 00473600: external in the 2008 exe (static in the 6.09 Texture.cpp source it follows, which
// the Texture::copyFromScreen caller 004739f0 reaches by name). Body: donor tools/libs/g3d-6.09 GLG3Dcpp/Texture.cpp:1247.
#include <GL/gl.h>
#include <GLG3D/glcalls.h>

namespace G3D {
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
