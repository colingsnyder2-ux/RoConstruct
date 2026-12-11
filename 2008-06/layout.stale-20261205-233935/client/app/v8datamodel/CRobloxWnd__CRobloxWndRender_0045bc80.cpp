// =============================================================================
// CRobloxWnd__CRobloxWndRender_0045bc80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CRobloxWnd__CRobloxWndRender_0045bc80.cpp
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

#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "GLG3D/RenderDevice.h"
#include <G3D/Stopwatch.h>

struct RunServiceOpaque { void runViewValid(RBX::IRunView*); };   // 005555e0 INFERRED
struct StandardOutOpaque { void print(int type, const std::exception& e); };   // 00416e10 INFERRED
boost::shared_ptr<StandardOutOpaque> __cdecl getStandardOut();   // 00569620: hidden return slot, caller cleans (cdecl)
struct RunRenderer_b0 {   // INFERRED: slot_b0 vtable +4 takes the RenderDevice and +0x1c returns the Stopwatch
    virtual void v0(); virtual void v1(G3D::RenderDevice*); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual G3D::Stopwatch* getStopwatch0(); virtual G3D::Stopwatch* getStopwatch();
};
class StopwatchScope {   // INFERRED: scope object of one Stopwatch pointer: ctor ticks, dtor tocks (EH state 2 in 0045bc80)
    G3D::Stopwatch* watch;
public:
    explicit StopwatchScope(G3D::Stopwatch* w) : watch(w) { w->tick(); }
    ~StopwatchScope() { watch->tock(); }
};
void CRobloxWnd::render(bool render2d)   // scratch CRobloxView.h declares render(bool): 0045bc80 tests the argument as a byte
{
    renderDevice->pushState();
    try {
        RBX::DataModel::Lock lock(dataModelPtr);
        reinterpret_cast<RunRenderer_b0*>(slot_b0.get())->v1(renderDevice.get());
        StopwatchScope sw(reinterpret_cast<RunRenderer_b0*>(slot_b0.get())->getStopwatch());
        dataModelPtr->renderPass3dAdorn(slot_b4.get());
        if (render2d) {
            renderDevice->push2D();
            dataModelPtr->renderPass2d(slot_b4.get(), static_cast<RBX::IMetric*>(this));
            renderDevice->popState();
        }
    } catch (std::exception& e) {
        getStandardOut()->print(3, e);
    }
    if (slot_78)
        reinterpret_cast<RunServiceOpaque*>(slot_78.get())->runViewValid(static_cast<RBX::IRunView*>(this));
    renderDevice->popState();
}
