// =============================================================================
// CRobloxWndDoRender.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CRobloxWndDoRender.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// (callees use their recovered names instead of fn_ stand-ins). INFERRED name doRender, see CRobloxView.h.
#include "CRobloxView.h"
#include "OgreRbx/VisualEngine2008.h"
#include "CRenderSettings.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/UserController.h"
#include "network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include <OgreTimer.h>
#include <OgreRenderTarget.h>
#include "util/UserInputBase.h"
#include <string>

namespace RBX { void setCharacterRenderImportance(Instance*); }   // 0045c600
std::string getFolderPath(int);                                   // 0045af20 (INFERRED name; AutoRecover_0045af20.cpp)
namespace RBX { extern bool shadowsEnabled; }                     // 0096de64 (CRobloxWndRenderSettings.cpp)
extern bool nativeShadowThrottle;                                 // 00962f64 (OgreRbxEntity.cpp)

// INFERRED: scope object of one Stopwatch pointer (see CRobloxWndWindow.cpp / 0045afe0): ctor ticks, dtor tocks.
class StopwatchScope {
    G3D::Stopwatch* watch;
public:
    explicit StopwatchScope(G3D::Stopwatch& w) : watch(&w) { w.tick(); }
    ~StopwatchScope() { watch->tock(); }
};

namespace {
// INFERRED: slot_b0 vtable (same shape as AutoRecover_0045bc80's RunRenderer_b0): +4 takes the VisualEngine,
// +0x1c returns an object whose G3D::Stopwatch sits at +0x108.
struct RenderStats_b0 {
    virtual void v0();
    virtual void v1(Ogre::VisualEngine*);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual char* v7();
};
// INFERRED: slot_b4 vtable: +8 and +0xc are the begin/end frame calls around the 3d pass.
struct Frame_b4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
}

void CRobloxWnd::doRender(int)
{
    if (CRenderSettings::singleton().getShadowMode() == CRenderSettings::ShadowModeOff)
        RBX::shadowsEnabled = false;

    Ogre::Timer timer;
    float ms;
    {
        StopwatchScope scope(*(G3D::Stopwatch*)(((RenderStats_b0*)slot_b0.get())->v7() + 0x108));
        timer.reset();
        {
            RBX::DataModel::Lock lock(dataModelPtr);
            RBX::ModelInstance* character = RBX::Network::Players::findLocalCharacter(dataModelPtr.get());
            if (!character) {
                nativeShadowThrottle = false;
            } else {
                nativeShadowThrottle = CRenderSettings::singleton().frameRateManagerMode != CRenderSettings::FrameRateManagerOff;
                character->for_eachChild(RBX::setCharacterRenderImportance);
            }

            dataModelPtr->renderPass2d((RBX::Adorn*)slot_b4.get(), static_cast<RBX::IMetric*>(this));
            dataModelPtr->renderPass3dAdorn((RBX::Adorn*)slot_b4.get());
            ((Frame_b4*)slot_b4.get())->v2();
            ((RenderStats_b0*)slot_b0.get())->v1(visualEngine);
            ((Frame_b4*)slot_b4.get())->v3();
            ms = (float)timer.getMilliseconds();
        }
    }

    if (nativeShadowThrottle && visualEngine->frameHistory.getCount())
        visualEngine->frameHistory.get(0)->time = ms;

    StopwatchScope scope2(*(G3D::Stopwatch*)((RenderStats_b0*)slot_b0.get())->v7());
    if (slot_78.get())
        slot_78->runViewValid(static_cast<RBX::IRunView*>(this));

    if (dataModelPtr.get()) {
        RBX::ControllerService* cs = dataModelPtr->find<RBX::ControllerService>();
        if (cs) {
            RBX::UserInputBase* input = cs->getHardwareDevice();
            if (input && input->keyDown((SDLKey)0x67) && input->ctrlKeyDown() && visualEngine) {
                std::string path = getFolderPath(0) + "\\Roblox.jpg";
                visualEngine->renderTarget->writeContentsToFile(path);
            }
        }
    }
}
