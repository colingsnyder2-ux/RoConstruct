// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native CRobloxWnd::setDataModel 0045f7b0. Detaches the old data model's services under its lock, swaps the
// workspace COM pointer (+0x6c) and the data model shared_ptr (+0x70), then attaches the new one: DxUserInput,
// RunService (+0x78), the render adorn (mode dependent), the controller hardware device and the render stats item (+0x64).
#include "CRobloxView.h"
#include "CWorkspace.h"
#include "CRenderSettings.h"
#include "util/DxUserInput.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"
#include "RbxGraphics/Adorn.h"
#include "util/Profiling.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Stats.h"

extern G3D::GWindow* g_currentWindow_0096eff4;   // 0x96eff4 (last made-current window)

// INFERRED: callees whose real declarations are not recovered, as plain thiscall shims at the addresses given.
struct SharedPtrResetShim { void reset(); };                 // 00456e80 (out-of-line shared_ptr<T>::reset, ICF-folded)
struct StatsItemShim { void setProfiler(void* profiler); };  // 005ca240 (Stats::Item, argument source_98)
struct ViewStatsShim { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
                       virtual void v5(); virtual void v6(); virtual RBX::Instance* getStatsItem(); };   // slot 7 (+0x1c)
boost::shared_ptr<RBX::RunService> sub_00618a40(RBX::RunService* raw);   // shared_from (cdecl, hidden return)
boost::shared_ptr<RBX::Instance> sub_0045f730(RBX::Instance* raw);   // shared_from for the stats item (cdecl, hidden return)

// INFERRED: the target stores the hardware device directly (mov [eax+0x130], x) in both places, so the setter is inline here.
// PARKED at 84.9% (1062 vs 1068 B): the whole body, call sequence, EH states and callees match; the remaining diff is register
// assignment (target keeps &dataModelPtr in ebp / &slot_64 in edi, mine swaps them) and `lea ecx,[eax+0x28]` vs add+mov in the
// userInput reset. Rejected: .get() conditions (78%), local reference aliases for the three shared_ptrs (82%), inline setter (fixed, kept).
// Callee identities: 0045dce0 find<ControllerService>, 0045de20/00458610 create<ControllerService/StatsService>, 00411b40 DataModel::Lock,
// 0046a940 CWorkspace::getDataModel, 0044ae00 CRobloxApp::apply.
inline void RBX::ControllerService::setHardwareDevice(RBX::UserInputBase* device) { hardwareDevice = device; }

// setDataModel body removed: exact copy provided by CRobloxWndFix2008.obj (server src/2008-06/0045f7b0.cpp)
