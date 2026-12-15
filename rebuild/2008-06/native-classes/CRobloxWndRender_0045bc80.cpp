// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_wnd
// 0045bc80 CRobloxWnd::render(bool) EXACT (registry guess ?render@CRobloxWnd@@QAEXH@Z; arg is tested as a byte so bool); standalone copy of CRobloxWndRenderMembers.cpp render with uninitialised shared_ptr slot.
// OnMessage4bb: EXACT. OnDestroy: NOT BYTE-EXACT (101 B = target size; only the order of the [esi+0xb8] load vs the [esi+0xb4]=0 store differs).
// render(bool): NOT BYTE-EXACT (360 B vs 351 B target; ebx register allocation: target keeps bl=1 for EH state restores).
// 2008-06 CRobloxWnd members on the real CRobloxView.h declarations: render(int) 0045bc80 (351 B, ret 4),
// OnDestroy() 0045fd80 (101 B), OnMessage4bb(WPARAM, LPARAM) 0045aeb0 (10 B, ret 8).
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
