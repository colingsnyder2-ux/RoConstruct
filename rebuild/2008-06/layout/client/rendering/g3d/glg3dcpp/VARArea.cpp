// =============================================================================
// VARArea.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/VARArea.cpp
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
// 2008-06 native G3DVARArea (inactive): upstream tools/libs/g3d-6.09/source/GLG3Dcpp/VARArea.cpp, verbatim.
#line 1 ".\\glg3dcpp\\VARArea.cpp"
/**
 @file VARArea.cpp
 
 Implementation of the vertex array system used by RenderDevice.

 @maintainer Morgan McGuire, morgan@graphics3d.com
 
 @created 2003-01-08
 @edited  2006-01-06
 */

#include "G3D/Log.h"
#include "GLG3D/RenderDevice.h"
#include "GLG3D/glheaders.h"
#include "GLG3D/getOpenGLState.h"
#include "GLG3D/VAR.h"
#include "GLG3D/VARArea.h"
#include "GLG3D/GLCaps.h"

namespace G3D {

Array<VARAreaRef>    VARArea::allVARAreas;

VARArea::Mode VARArea::mode = VARArea::UNINITIALIZED;

size_t VARArea::_sizeOfAllVARAreasInMemory = 0;

VARAreaRef VARArea::create(size_t s, UsageHint h) {
    cleanCache();
    VARAreaRef x = new VARArea(s, h);
    allVARAreas.push(x);
    return x;
}


VARArea::VARArea(size_t _size, UsageHint hint) : size(_size) {
    renderDevice = NULL;

    // See if we've determined the mode yet.
    if (mode == UNINITIALIZED) {
        if (GLCaps::supports_GL_ARB_vertex_buffer_object() &&
            (glGenBuffersARB != NULL) && 
            (glBufferDataARB != NULL) &&
            (glDeleteBuffersARB != NULL) &&			
			! GLCaps::hasBug_slowVBO()) {
			mode = VBO_MEMORY;
        } else {
            mode = MAIN_MEMORY;
        }
    }

    _sizeOfAllVARAreasInMemory += size;

    switch (mode) {
    case VBO_MEMORY:
        {
            //glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
                glGenBuffersARB(1, &glbuffer);
                glBindBufferARB(GL_ARRAY_BUFFER_ARB, glbuffer);

                GLenum usage;

                switch (hint) {
                case WRITE_EVERY_FRAME:
                    usage = GL_STREAM_DRAW_ARB;
                    break;

                case WRITE_ONCE:
                    usage = GL_STATIC_DRAW_ARB;
                    break;

                case WRITE_EVERY_FEW_FRAMES:
                    usage = GL_DYNAMIC_DRAW_ARB;
                    break;

                default:
                    usage = GL_STREAM_DRAW_ARB;
                    debugAssertM(false, "Fell through switch");
                }

                // Load some (undefined) data to initialize the buffer
                glBufferDataARB(GL_ARRAY_BUFFER_ARB, size, NULL, usage);
                debugAssertGLOk();    

                // The basePointer is always NULL for a VBO
                basePointer = NULL;

                glBindBufferARB(GL_ARRAY_BUFFER_ARB, 0);
            //glPopClientAttrib();
            debugAssertGLOk();
        }
        break;

    case MAIN_MEMORY:
        // Use the base pointer
        glbuffer = 0;
        basePointer = malloc(size);
        debugAssert(basePointer);
        break;

    default:
        alwaysAssertM(false, "Fell through switch.");
        glbuffer = 0;
        basePointer = NULL;
    }

    milestone     = NULL;
    allocated     = 0;
	generation    = 1;
	peakAllocated = 0;
}


VARArea::~VARArea() {
    _sizeOfAllVARAreasInMemory -= size;

    if (size == 0) {
        // Already freed
        return;
    }

    switch (mode) {
    case VBO_MEMORY:
        // Delete the vertex buffer
        glDeleteBuffersARB(1, &glbuffer);
        glbuffer = 0;
        break;

    case MAIN_MEMORY:
        // Free the buffer
        free(basePointer);
        basePointer = NULL;
        break;

    default:
        alwaysAssertM(false, "Fell through switch.");
    }

    size = 0;
}


void VARArea::finish() {
    if (milestone.notNull()) {
        renderDevice->waitForMilestone(milestone);
        milestone = NULL;
    }
}


void VARArea::reset() {
    finish();
	++generation;
	allocated = 0;
}


void VARArea::cleanCache() {
    int i = 0;
    while (i < allVARAreas.size()) {
        if (allVARAreas[i].isLastReference()) {
            allVARAreas.fastRemove(i);
        } else {
            ++i;
        }
    }
}


void VARArea::cleanupAllVARAreas() {
    // Intentionally empty
    for (int i = 0; i < allVARAreas.size(); ++i) {
        debugAssert((void*)allVARAreas[i]->renderDevice != (void*)0xcdcdcdcd);

        allVARAreas[i]->reset();

        // Invoke the destructor, freeing the resources even if there are
        // more pointers (but not actually deleting the object)
        allVARAreas[i]->~VARArea();
    }
    allVARAreas.clear();
}

} // namespace
