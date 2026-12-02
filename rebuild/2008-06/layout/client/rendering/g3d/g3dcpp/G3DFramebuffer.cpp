// =============================================================================
// G3DFramebuffer.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/G3DFramebuffer.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// 2008-06 native G3DFramebuffer (inactive): upstream tools/libs/g3d-6.09/source/GLG3Dcpp/Framebuffer.cpp, verbatim.
#line 1 ".\\glg3dcpp\\Framebuffer.cpp"
/**
@file Framebuffer.cpp

@maintainer Daniel Hilferty, djhilferty@users.sourceforge.net

Notes:
<UL>
<LI>http://oss.sgi.com/projects/ogl-sample/registry/EXT/framebuffer_object.txt
</UL>

@created 2006-01-07
@edited  2006-01-20
*/

#include "GLG3D/Framebuffer.h"
#include "GLG3D/glcalls.h"
#include "GLG3D/GLCaps.h"

namespace G3D {

Framebuffer::Framebuffer(
    const std::string&  _name, 
    GLuint              _framebufferID) : 
    m_name(_name),
    framebufferID(_framebufferID),
    m_height(0),
    m_width(0),
    numAttachments(0) {
}


Framebuffer::~Framebuffer () {
    if (framebufferID != 0) {
        glDeleteFramebuffersEXT(1, &framebufferID);
        framebufferID = 0;
    }
}


FramebufferRef Framebuffer::fromGLFramebuffer(const std::string& _name, GLuint _framebufferID) {
    alwaysAssertM(_framebufferID == 0 || GLCaps::supports_GL_EXT_framebuffer_object(), 
        "Framebuffer Object not supported!");

	// TODO: If there are existing attachments, find their size
    return new Framebuffer(_name, _framebufferID);
}


FramebufferRef Framebuffer::create(const std::string& _name) {
    GLuint _framebufferID;
    
    // Generate Framebuffer
    glGenFramebuffersEXT(1, &_framebufferID);
    debugAssertGLOk();

    return new Framebuffer(_name, _framebufferID);
}


void Framebuffer::set(AttachmentPoint ap, const void* n) {
    debugAssert(n == NULL);

    // Get current framebuffer
    GLint origFB = glGetInteger(GL_FRAMEBUFFER_BINDING_EXT);
    debugAssertGLOk();

    // If we aren't already bound, bind us now
    if (origFB != openGLID()) {
        // Bind this framebuffer
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, openGLID());
        debugAssertGLOk();
    }

    if (attachmentTable.containsKey(ap)) { 
        // Detach
        if (attachmentTable[ap].type == Attachment::TEXTURE) {

            glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, ap, GL_TEXTURE_2D, 0, 0);
			debugAssertGLOk();

			if (attachmentTable[ap].hadAutoMipMap) {
				attachmentTable[ap].texture->setAutoMipMap(true);
			}
        } else {
            glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, ap, GL_RENDERBUFFER_EXT, 0);
			debugAssertGLOk();
        }

        --numAttachments;

    } else {
        // Wipe our record for that slot
        attachmentTable.remove(ap);
    }

    // If we were already bound, don't bother restoring
    if (origFB != openGLID()) {
        // Bind original framebuffer
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, origFB);
        debugAssertGLOk();
    }
}


void Framebuffer::set(AttachmentPoint ap, const TextureRef& texture) {
    if (texture.isNull()) {
        // We're in the wrong overload
        set(ap, (void*)NULL);
        return;
    }

    // Get current framebuffer
    GLint origFB = glGetInteger(GL_FRAMEBUFFER_BINDING_EXT);

    // If we aren't already bound, bind us now
    if (origFB != openGLID()) {
        // Bind this framebuffer
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, openGLID());
        debugAssertGLOk();
    }

    // Check for completeness
    if (numAttachments == 0) {
        // This is the first attachment.
        // Set texture height/width
        m_width  = texture->texelWidth();
        m_height = texture->texelHeight();
    } else {
        // Verify same dimensions
        debugAssertM((texture->texelWidth() != width()) || 
                      (texture->texelHeight() != height()), 
           "All attachments bound to a Framebuffer must have identical dimensions!");
    }
    
    if (! attachmentTable.containsKey(ap)) {
        attachmentTable.set(ap, Attachment(texture));
    }

    // Bind texture to framebuffer
    glFramebufferTexture2DEXT(
        GL_FRAMEBUFFER_EXT, 
        ap, 
        texture->getOpenGLTextureTarget(), 
        texture->openGLID(), 0);
    debugAssertGLOk();

    // If we were already bound, don't bother restoring
    if (origFB != openGLID()) {
        // Bind original framebuffer
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, origFB);
    }

    debugAssertGLOk();
}



void Framebuffer::set(                      
    AttachmentPoint ap,
    const RenderbufferRef& renderbuffer) {

    if (renderbuffer.isNull()) {
        // We're in the wrong overload
        set(ap, (void*)NULL);
        return;
    }

    // Get current framebuffer
    GLint origFB = glGetInteger(GL_FRAMEBUFFER_BINDING_EXT);

    // If we aren't already bound, bind us now
    if (origFB != openGLID()) {
        // Bind this framebuffer
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, openGLID());
        debugAssertGLOk();
    }

    // Check for completeness
    if (numAttachments == 0) {
        // This is the first attachment.
        // Set texture height/width
        m_width  = renderbuffer->width();
        m_height = renderbuffer->height();
    } else {
        // Verify same dimensions
        debugAssertM((renderbuffer->width()  != width()) || 
                     (renderbuffer->height() != height()), 
           "All attachments bound to a Framebuffer must have identical dimensions!");
    }
    
    glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, ap, GL_RENDERBUFFER_EXT, renderbuffer->openGLID());

    if (!attachmentTable.containsKey(ap)) {
        attachmentTable.set(ap, Attachment(renderbuffer));
    }

    // If we were already bound, don't bother restoring
    if (origFB != openGLID()) {
        // Bind original framebuffer
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, origFB);
    }

    debugAssertGLOk();
}

} // G3D

unsigned int hashCode(const G3D::Framebuffer::AttachmentPoint& a) {
    return (int)a;
}

