// =============================================================================
// ReferenceCount__G3DRenderbuffer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/ReferenceCount__G3DRenderbuffer.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#line 1 ".\\glg3dcpp\\Renderbuffer.cpp"
/**
@file Renderbuffer.cpp

@maintainer Daniel Hilferty, djhilferty@users.sourceforge.net

@cite http://oss.sgi.com/projects/ogl-sample/registry/EXT/framebuffer_object.txt

@created 2006-01-07
@edited  2006-02-14
*/

#include "GLG3D/Renderbuffer.h"
#include "GLG3D/glcalls.h"
#include "GLG3D/TextureFormat.h"

namespace G3D
{

/////////////////////////////////////////////////////////////////////////////

Renderbuffer::Renderbuffer (
    const std::string&			_name,
    const GLuint				_imageID,
    const G3D::TextureFormat*	_format,
    const int					_width,
    const int					_height) :
    mName(_name),
    mImageID(_imageID),
    mFormat(_format),
    mWidth(_width),
    mHeight(_height) {

    // Intentionally empty
}

Renderbuffer::~Renderbuffer () {
    glDeleteRenderbuffersEXT(1, &mImageID);
}

RenderbufferRef Renderbuffer::fromGLRenderbuffer(
    const std::string&			_name,
    const GLuint				_imageID,
    const G3D::TextureFormat	*_format) {

    GLint w, h;

    // Extract the width and height
    glGetRenderbufferParameterivEXT (GL_RENDERBUFFER_EXT, GL_RENDERBUFFER_WIDTH_EXT, &w);
    glGetRenderbufferParameterivEXT (GL_RENDERBUFFER_EXT, GL_RENDERBUFFER_WIDTH_EXT, &h);
    debugAssertGLOk();

    // Create new renderbuffer
    return new Renderbuffer(_name, _imageID, _format, w, h);
}

RenderbufferRef Renderbuffer::createEmpty(
    const std::string&			_name,
    const G3D::TextureFormat*   _format,
    const int					_width,
    const int					_height) {
    // New Renderbuffer ID
    GLuint _imageID;

    // Save old renderbuffer state
    GLint origBuffer;
    glGetIntegerv(GL_RENDERBUFFER_BINDING_EXT, &origBuffer);

    // Generate buffer
    glGenRenderbuffersEXT (1, &_imageID);
    debugAssertGLOk();

    // Bind the buffer
    glBindRenderbufferEXT (GL_RENDERBUFFER_EXT, _imageID);
    debugAssertGLOk();

    // Allocate storage for it
    glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, _format->OpenGLFormat, _width, _height);

    // Check for successful generation (ie, no INVALID_OPERATION)
    debugAssertGLOk();

    // Restore renderbuffer state
    glBindRenderbufferEXT (GL_RENDERBUFFER_EXT, origBuffer);
    debugAssertGLOk();

    // Create new renderbuffer
    return new Renderbuffer(_name, _imageID, _format, _width, _height);
}

} // End Namespace G3D
