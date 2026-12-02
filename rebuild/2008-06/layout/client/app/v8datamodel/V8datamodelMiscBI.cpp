// =============================================================================
// V8datamodelMiscBI.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscBI.cpp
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

// 004b3750: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Backpack.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sBackpack>();

// INFERRED: no headers were provided, so the types below are minimal local declarations.
// The Mark ctor/dtor and Camera::onHeartbeat link to the mangled names in the disassembly comments.
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);
            ~Mark();
        private:
            // INFERRED: the object occupies at most 0x20 bytes on the stack.
            char storage[28];
        };
    }
    class Camera {
    public:
        void onHeartbeat();
    };
}

// INFERRED: the object embedded at +0x288 has a vtable whose slot 1 returns the Camera.
struct CameraHolder {
    virtual void* slot0();
    virtual RBX::Camera* getCamera();
};

extern "C" int __fastcall fn_00578ca0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_005fbd80(void* self, int unusedEdx);

extern "C" void __fastcall fn_00578e50(void* self, int unusedEdx, float arg)
{
    char* p = (char*)self;
    if (*(p + 0x259) != 0) {
        char* inner = *(char**)(p + 0x204);
        RBX::Profiling::CodeProfiler* prof = *(RBX::Profiling::CodeProfiler**)(inner + 0x428);
        RBX::Profiling::Mark mark(*prof, true);

        fn_00578ca0(self, 0, arg);

        char* inner2 = *(char**)(p + 0x204);
        CameraHolder* holder = (CameraHolder*)(inner2 + 0x288);
        holder->getCamera()->onHeartbeat();

        fn_005fbd80(*(void**)(p + 0x1fc), 0);
    }
}
