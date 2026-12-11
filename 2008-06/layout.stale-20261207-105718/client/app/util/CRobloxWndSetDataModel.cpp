// =============================================================================
// CRobloxWndSetDataModel.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/CRobloxWndSetDataModel.cpp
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
inline void RBX::ControllerService::setHardwareDevice(RBX::UserInputBase* device) { hardwareDevice = device; }

void CRobloxWnd::setDataModel(void* arg)
{
    IUnknown* dm = static_cast<IUnknown*>(arg);
    if (dm == dataModel)
        return;

    if (dataModelPtr) {
        {
            RBX::DataModel::Lock lock(dataModelPtr);
            if (slot_64.get()) {
                slot_64->setParent(0);
                reinterpret_cast<SharedPtrResetShim*>(&slot_64)->reset();
            }
            RBX::ControllerService* controllers = RBX::ServiceProvider::find<RBX::ControllerService>(dataModelPtr.get());
            if (controllers)
                controllers->setHardwareDevice(0);
            G3D::GWindow* window = adorn;
            if (g_currentWindow_0096eff4 != window) {
                typedef void (__thiscall *VirtualWindowFn)(G3D::GWindow*);
                reinterpret_cast<VirtualWindowFn*>(*reinterpret_cast<void***>(window))[0x98 / 4](window);
                g_currentWindow_0096eff4 = window;
            }
            slot_b0.reset();
            slot_78->removeRunView(static_cast<RBX::IRunView*>(this));
            userInput.reset();
            reinterpret_cast<SharedPtrResetShim*>(&slot_78)->reset();
        }
    }

    dataModel = dm;

    if (dm) {
        dataModelPtr = reinterpret_cast<CWorkspace*>(dm)->getDataModel();
    } else {
        reinterpret_cast<SharedPtrResetShim*>(&dataModelPtr)->reset();
    }

    if (dataModelPtr) {
        RBX::DataModel::Lock lock(dataModelPtr);
        if (!flag_9c) {
            userInput.reset(new RBX::DxUserInput(this, dataModelPtr.get()));
        }
        slot_78 = sub_00618a40(RBX::ServiceProvider::create<RBX::RunService>(dataModelPtr.get()));
        CRenderSettings::singleton().checkProfile(false);
        if (mode_5c == 2)
            attachG3DAdorn();
        else
            attachRbxGfxAdorn();
        userInput->init(slot_b4.get());
        static_cast<RBX::IRunView*>(this)->AdjustThrottle(0.0);
        sub_0045c890();
        RBX::ControllerService* controllers = RBX::ServiceProvider::create<RBX::ControllerService>(dataModelPtr.get());
        controllers->setHardwareDevice(userInput.get());
        RBX::Stats::StatsService* stats = RBX::ServiceProvider::create<RBX::Stats::StatsService>(dataModelPtr.get());
        slot_64 = sub_0045f730(reinterpret_cast<ViewStatsShim*>(slot_b0.get())->getStatsItem());
        slot_64->setName(std::string("Render"));   // INFERRED: literal at 0x818750 not read; name from the renderer stats item
        slot_64->setParent(stats);
        reinterpret_cast<StatsItemShim*>(slot_64.get())->setProfiler(source_98.get());
        slot_78->addRunView(static_cast<RBX::IRunView*>(this));
    }
    if (m_hWnd)
        ::InvalidateRect(m_hWnd, 0, TRUE);
}
