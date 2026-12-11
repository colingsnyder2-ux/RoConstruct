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

// setDataModel body removed: exact copy provided by CRobloxWndFix2008.obj (server src/2008-06/0045f7b0.cpp)
