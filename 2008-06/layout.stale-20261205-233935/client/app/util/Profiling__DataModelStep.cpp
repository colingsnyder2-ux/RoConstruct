// =============================================================================
// Profiling__DataModelStep.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Profiling__DataModelStep.cpp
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

// 2008-06 DataModel::step(float) 00578e50 (155 B, ret 4) and the sub-step it calls, 00578ca0 (428 B, ret 4, INFERRED name doStep).
#define RBX_PROFILING_MARK_NOINLINE   // 2008 calls Mark::Mark 005c3f80 / ~Mark 005c42d0 out of line here
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/Profiling.h"
#include "util/RunStateOwner.h"

extern "C" int __cdecl fn_00574fe0(void* self);                 // run mode 0..4
extern "C" void __cdecl fn_00507d20(void* p);                   // G3D::System::alignedFree
extern bool g_flag_00974e61;                                    // INFERRED: debug global
struct Fn00578ca0Array {   // INFERRED: G3D::Array<Vector4> copy; copy constructor is 00496ef0, destructor frees the data
    void* data; char rest[8];
    Fn00578ca0Array(const Fn00578ca0Array& src);   // 00496ef0
    ~Fn00578ca0Array() { fn_00507d20(data); }
};
struct Fn00578ca0State {   // INFERRED: copy of the shared state (array + two flags), copy constructor inline in 00578ca0
    Fn00578ca0Array array; bool flagA; bool flagB;
    Fn00578ca0State(const Fn00578ca0State& s) : array(s.array), flagA(s.flagA), flagB(s.flagB) {}
};
extern "C" Fn00578ca0State* __cdecl fn_00577690();   // INFERRED: function-local static (00577690)
struct Fn00578ca0Collector { void collect(Fn00578ca0State* out); };                 // 00578c20
struct Fn00578ca0WsStep { double stepWith(float dt, Fn00578ca0State* s); };          // 005a2580 (INFERRED signature)
struct Fn00578e50Backpack { void onHeartbeat(); };                                  // 005fbd80 (LocalBackpack.h does not compile standalone)
struct Fn00578ca0Run { void stepped(float dt); void heartbeat(float dt); };          // 005571b0 / 00557150 (INFERRED names)

namespace RBX
{
void DataModel::step(float dt)
{
    if (renderEnabled) {
        Profiling::Mark mark(*workspace->profileWorkspaceStep, true);
        doStep(dt);
        workspace->getCamera()->onHeartbeat();
        ((Fn00578e50Backpack*)localBackpack.get())->onHeartbeat();
    }
}

void DataModel::doStep(float dt)
{
    int mode = fn_00574fe0(this);
    bool simulate = false;
    switch (mode) {
    case 0: case 3: case 4:
        simulate = runService->getRunState() == RS_RUNNING;
        break;
    case 1: case 2:
        simulate = g_flag_00974e61;
        break;
    }
    Fn00578ca0State state(*fn_00577690());
    if (g_flag_00974e61)
        ((Fn00578ca0Collector*)this)->collect(&state);
    if (simulate) {
        {
            Profiling::Mark mark(*workspace->profileWorkspaceStepInner, true);
            ((Fn00578ca0WsStep*)workspace.get())->stepWith(dt, &state);
        }
        {
            Profiling::Mark mark(*workspace->profileRunServiceStepped, true);
            ((Fn00578ca0Run*)runService.get())->stepped(dt);
        }
    } else {
        Profiling::Mark mark(*workspace->profileWorkspaceAssemble, true);
        workspace->sub_005a0e30();
    }
    {
        Profiling::Mark mark(*workspace->profileRunServiceHeartbeat, true);
        ((Fn00578ca0Run*)runService.get())->heartbeat(dt);
    }
}
}
