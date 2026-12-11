// =============================================================================
// DataModel__DataModelRenderPasses.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DataModel__DataModelRenderPasses.cpp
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

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/JointsService.h"
#include "v8datamodel/MouseCommand.h"

extern "C" void __cdecl fn_00507d20(void* p);                                  // G3D::System::alignedFree
struct Fn0057a6c0Collector { void collect(void* out); };                      // 00578c20 DataModel render-state collector
extern bool g_flag_00974e61;   // INFERRED: debug globals tested by 0057a6c0
extern bool g_flag_00974e62;

struct Fn0057a6c0Array {   // INFERRED: store order in 0057a6c0 is +4,+8,+0,+0xc,+0xd (G3D::Array<Vector4> + two flags)
    void* data; int size; int alloc; bool b0; bool b1;
    Fn0057a6c0Array() { size = 0; alloc = 0; data = 0; b0 = false; b1 = true; }
    ~Fn0057a6c0Array() { fn_00507d20(data); }
    void consume(RBX::Adorn* a);   // 00608890
};

namespace RBX
{
void DataModel::renderPass3dAdorn(Adorn* adorn)
{
    if (renderEnabled) {
        ++drawId;
        if (adorn) {
            workspace->render3dAdorn(adorn);
            if (JointsService* joints = find<JointsService>())
                joints->render3dAdornItems(adorn);
            if (!forceArrowCursor)
                workspace->peekMouseCommand()->render3dAdorn(adorn);
            if (g_flag_00974e61 && g_flag_00974e62) {
                Fn0057a6c0Array arr;
                ((Fn0057a6c0Collector*)this)->collect(&arr);
                arr.consume(adorn);
            }
        }
    }
}
}
