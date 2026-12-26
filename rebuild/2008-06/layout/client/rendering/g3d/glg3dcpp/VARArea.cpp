// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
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


// ---- merged from VARAreaRef.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: no project headers are available, so every type here is a local
// stand-in and every callee is an fn_<address> extern.

extern "C" __declspec(dllimport) unsigned int __stdcall glGetError(void);

extern "C" int __fastcall fn_00442cd0(void* self, int unusedEdx, int a1);            // List<RegisteredCommand>::Size
extern "C" void __cdecl fn_004763d0(void* out, unsigned int size, int hint);         // VARArea::create
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);                   // zeroPointer
extern "C" void* __fastcall fn_00502ab0(void* self, int unusedEdx, const void* src); // VAR::operator=

// INFERRED: ReferenceCountedPointer<VARArea> stand-in, one pointer wide.
struct RefPtr
{
	void* p;
};

extern "C" RefPtr* __fastcall fn_004f0820(RefPtr* self, int unusedEdx, const RefPtr* src);        // copy ctor
extern "C" void* __fastcall fn_00502910(void* self, int unusedEdx, const void* arr, RefPtr area); // VAR ctor from Array
extern "C" int __fastcall fn_00551400(void* self, int unusedEdx, int a1, RefPtr a2);

struct AreaRef
{
	RefPtr r;

	AreaRef() { r.p = 0; }

	AreaRef(const AreaRef& o) { fn_004f0820(&r, 0, &o.r); }

	~AreaRef() { fn_00502a70(&r, 0); }
};

// INFERRED: by-value RefPtr arguments are copy-constructed via fn_004f0820 at the call site.
struct RefPtrArg : RefPtr
{
	RefPtrArg(const AreaRef& a) { fn_004f0820(this, 0, &a.r); }
};

// INFERRED: temporary VAR, at most 0x28 bytes (the stack slots are 0x28 apart).
struct VarTmp
{
	char b[0x28];

	~VarTmp() { fn_00502a70(this, 0); }
};

// INFERRED: global names and types are guesses; addresses are in the comments.
extern unsigned char g_renderBatchDirty; // 0x9738a1
extern char g_batchVerts[];              // 0x9738f0
extern char g_batchArrayB[];             // 0x9738fc
extern char g_batchArrayC[];             // 0x973934
extern char g_batchArrayD[];             // 0x973928
extern char g_varA[];                    // 0x9738d0
extern char g_varB[];                    // 0x973940
extern char g_varC[];                    // 0x973960
extern char g_varD[];                    // 0x973908

extern "C" void fn_00548cb0()
{
	if (!g_renderBatchDirty)
	{
		return;
	}

	// Drain the GL error queue.
	unsigned int err = glGetError();
	while (err != 0)
	{
		err = glGetError();
	}

	AreaRef area;
	{
		int n = fn_00442cd0(g_batchVerts, 0, 0);
		fn_004763d0(&area.r, (unsigned int)(n * 0x2c + 0x400), 0);
	}

	{
		VarTmp t;
		fn_00502ab0(g_varA, 0, fn_00502910(&t, 0, g_batchVerts, RefPtrArg(area)));
	}
	{
		VarTmp t;
		fn_00502ab0(g_varB, 0, fn_00502910(&t, 0, g_batchArrayB, RefPtrArg(area)));
	}
	{
		VarTmp t;
		fn_00502ab0(g_varC, 0, (void*)fn_00551400(&t, 0, (int)g_batchArrayC, RefPtrArg(area)));
	}
	{
		VarTmp t;
		fn_00502ab0(g_varD, 0, fn_00502910(&t, 0, g_batchArrayD, RefPtrArg(area)));
	}

	g_renderBatchDirty = 0;
}

// INFERRED: global byte flag at 0x009738a1, name invented
extern "C" unsigned char g_flag_009738a1;

extern "C" void fn_00549030(G3D::RenderDevice* device)
{
	if (g_flag_009738a1 == 0)
	{
		device->endIndexedPrimitives();
	}
}

