// CRobloxWnd window-message handlers (2008-06 native, inactive). Layout: native-headers/CRobloxView.h.
#include <algorithm>
#include "CRobloxView.h"
#include "util/DxUserInput.h"
#include "OgreRbx/VisualEngine2008.h"
#include <OgreCamera.h>
#include <OgreRenderTarget.h>
#include <OgreRenderWindow.h>
#include <OgreMath.h>
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"

#ifdef NATIVE_CROBLOXWND_GETMETRIC_PENDING
// getMetric (0045df10) stays guarded; blockers are listed at its body. Includes it needs:
#include <OgreSceneManager.h>
#include <OgreStringConverter.h>
#include <OgreEntity.h>
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"   // conflicts with the donor RbxGraphics/TextureProxyBase.h this unit already sees
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"
#include "util/Utilities.h"
#include <stdio.h>

extern bool nativeShadowThrottle;             // 00962f64 (defined in OgreRbxEntity.cpp)
namespace RBX { extern bool shadowsEnabled; } // 0096de64 (INFERRED name, pbb-surface-profile/RenderLib/ViewBase2008.h)
// INFERRED placeholder: 004d71b0 (`mov al, [0094065c]; ret`), the getter paired with the ViewRbxGfx setter 004d71a0
// that stores its argument into 0094065c and 009413c0; its real name/owner is not proven.
bool sub_004d71b0();
#endif

// INFERRED: a scope object of one Stopwatch pointer. 0045beb0 stores the stopwatch address in its frame, ticks it
// (G3D::Stopwatch::tick 00511cf0) and registers unwind state 0, whose funclet 007c2c00 calls this unit's out-of-line
// destructor 0045afe0 (`mov ecx, [ecx]; jmp Stopwatch::tock 00511df0`); the normal path inlines the same tock.
class StopwatchScope
{
    G3D::Stopwatch* watch;
public:
    explicit StopwatchScope(G3D::Stopwatch& watch) : watch(&watch) { watch.tick(); }
    ~StopwatchScope() { watch->tock(); }
};

// 0045b010 (INFERRED name OnSize; arguments unused by the body)
// dup5: public: void __thiscall CRobloxWnd::OnSize(unsigned int,int,int) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045b330
// dup5: public: virtual int __thiscall CRobloxWnd::PreCreateWindow(struct tagCREATESTRUCTA &) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045b5d0 (INFERRED name OnSetFocus)
// dup5: public: void __thiscall CRobloxWnd::OnSetFocus(class CWnd *) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045cba0 (registry name handle(int); the 0 and 1 cases are the only ones the body distinguishes)
// dup5: public: void __thiscall CRobloxWnd::handle(int) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045beb0 (registry placeholder; CRobloxView.h name sub_0045beb0, called by handle(0) 0045cba0): when the swap flag
// at 0x8a is set, swaps the GL buffers under RenderStats::swapBuffer (+0x58 of the view's getRenderStats(), slot 7
// [vtbl+0x1c] of the object at 0xb0; GWindow::swapGLBuffers is slot 16 [vtbl+0x40] of the adorn at 0xa4).
// dup5: public: void __thiscall CRobloxWnd::sub_0045beb0(void) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045bde0 (INFERRED name shutdownGraphics)
// dup5: public: void __thiscall CRobloxWnd::shutdownGraphics(void) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

#ifdef NATIVE_CROBLOXWND_GETMETRIC_PENDING
// 0045df10 (IMetric::getMetric override; IMetric vtable 008199dc): render metrics by name for the stats display.
// PENDING (batch 23). Measured with a scratch-only access shim (not landed): 1254 candidate bytes vs 1244 target, same
// control flow, strings, calls and EH states. Remaining differences: `add eax,0x18; mov ecx,eax` vs `lea ecx,[eax+0x18]`
// before both FrameHistory::getCount calls; an extra `add ecx,0x8ac4` beside the shadow-caster size(); the GfxTime fps
// keeps an extra x87 copy (`fld st(0)` / `fstp`); the Particles dynamic_cast source register (esi in the target) and a
// 0x1e0 vs 0x1dc frame. Blockers (owners of read-only headers):
//   * Ogre::SceneManager::mShadowCasterList (+0x8acc, read as +0x8ad0/+0x8ad4) is protected: RbxSceneManager2008.h /
//     Ogre owner would need `friend class ::CRobloxWnd;` (as it already befriends ViewRbxGfx) or an accessor.
//   * RBX::AdornRbxGfx::particleCount (+0x44) is private: AdornRbxGfx2008.h owner (friend or accessor).
//   * AdornRbxGfx2008.h's TextureProxyBase2008.h redefines the donor TextureProxyBase this unit sees via DxUserInput.h.
//   * 004d71b0 has no proven name (placeholder above); CRobloxView.h types mode_5c as int (CRenderSettings::GraphicsMode).
// Verified pieces: the FRM entity count does not null-check the RbxEntity dynamic_cast; constants are float
// (100.0f, 1000.0f); GfxTime keeps 1000.0f when ms < 1.
std::string CRobloxWnd::getMetric(const std::string& name) const
{
    if (name == "graphicsMode")
        return RBX::Reflection::EnumDesc<CRenderSettings::GraphicsMode>::singleton().convertToString(
            reinterpret_cast<const CRenderSettings::GraphicsMode&>(mode_5c));
    if (name == "FRM") {
        if (!visualEngine)
            return "N/A";
        if (!nativeShadowThrottle)
            return "Off";
        if (visualEngine->frameHistory.getCount() < 30)
            return "Pending";
        std::string unused1, unused2, unused3; // three locals the target constructs and destroys unused
        Ogre::FrameHistory::Frame* frame = visualEngine->frameHistory.get(0);
        int visible = (int)frame->values[0];
        int rendered = (int)frame->values[1];
        int reduction = visible > 0 ? (int)((1.0f - (float)rendered / visible) * 100.0f) : 0;
        int subEntities = 0;
        Ogre::SceneNode* root = visualEngine->sceneManager->getRootSceneNode();
        for (int i = 0; i < root->numChildren(); ++i) {
            if (Ogre::RbxSceneNode* node = dynamic_cast<Ogre::RbxSceneNode*>(root->getChild(i)))
                subEntities += dynamic_cast<Ogre::RbxEntity*>(node->getAttachedObject(0))->getNumSubEntities();
        }
        char buffer[128];
        sprintf(buffer, "On  %2d%% r=%d v=%d w=%d", reduction, rendered, visible, subEntities);
        return buffer;
    }
    if (name == "Shadows") {
        if (!visualEngine)
            return "?";
        if (!RBX::shadowsEnabled)
            return "Off";
        return "On  #casters=" + Ogre::StringConverter::toString((int)visualEngine->sceneManager->mShadowCasterList.size());
    }
    if (name == "antiAliasing") {
        if (!visualEngine)
            return "N/A";
        std::string result;
        switch (visualEngine->antialiasing) {
        case 1: result = "On"; break;
        case 2: result = "Off"; break;
        }
        return result;
    }
    if (name == "bevels") {
        if (!visualEngine)
            return "N/A";
        return sub_004d71b0() ? "On" : "Off";
    }
    if (name == "videoMemory") {
        int memory = Ogre::getVideoMemory();
        return RBX::StringConverter<int>::convertToString(memory);
    }
    if (name == "GfxTime") {
        if (!visualEngine)
            return "?";
        float ms;
        if (nativeShadowThrottle) {
            if (visualEngine->frameHistory.getCount() == 0)
                return "??";
            ms = visualEngine->frameHistory.get(0)->time;
        } else {
            ms = (float)slot_b0->getRenderStats().cpuRenderTotal.elapsedTime() * 1000.0f;
        }
        float fps = 1000.0f;
        if (ms >= 1.0f)
            fps /= ms;
        char buffer[256];
        sprintf(buffer, "%.1fms (%.1ffps)", ms, fps);
        return buffer;
    }
    if (name == "Particles") {
        if (!visualEngine)
            return "N/A";
        RBX::AdornRbxGfx* adorn = dynamic_cast<RBX::AdornRbxGfx*>(slot_b4.get());
        if (!adorn)
            return "N/A";
        return Ogre::StringConverter::toString(adorn->particleCount);
    }
    return "";
}
#endif

// (was NATIVE_CROBLOXWND_MEMBER_DECLS_PENDING: CRobloxView.h now declares these members)
#include <memory>
#include "RbxGraphics/Adorn.h"   // complete RBX::Adorn for the virtual delete in releaseRenderer

// PENDING (batch 29): CRobloxWnd members the maintainer-owned native-headers/CRobloxView.h does not declare yet.
// Proposal for its owner, inside CRobloxWnd (names INFERRED from the bodies; measured against a scratch header copy
// with exactly these lines added):
//     afx_msg int OnCreate(LPCREATESTRUCT);   // 0045d550
//     void createRenderer(int width, int height);  // 0045d4c0 (mode 2: 0045d280, otherwise 0045cbf0)
//     void releaseRenderer();                 // 0045be60
//     virtual BOOL OnWndMsg(UINT, WPARAM, LPARAM, LRESULT*);   // 0045b4a0 (CWnd virtual override)
// Also for that owner: the real WM_SIZE handler is 0045d7c0 (bounds 1..0x2000, CWnd::OnSize = Default, then 0045d650
// in mode 2 or 0045b010 otherwise), so the header's OnSize name for 0045b010 is a resize helper, not the afx_msg.

// 0045d550 (registry placeholder; WM_CREATE handler): CWnd::OnCreate (Default), then in a try block records the
// creating thread (+0xa0), creates the renderer for the client size and starts timers 0 (200 ms) and 1 (100 ms).
// A std::exception shows "Unable to run Roblox.\n\n%s" (00819cec) and fails the creation. Byte-identical (relocs
// masked) in the scratch build; AfxMessageBox's CString conversion goes through mfc90 #910 as in the target, hence
// the mfc-noinline-pcxstr include on line 1 (the unit's other bodies are unchanged by it). The try starts after the
// thread id / client rect (EH state 0 is stored just before createRenderer in the target).
// dup5: public: int __thiscall CRobloxWnd::OnCreate(struct tagCREATESTRUCTA *) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045be60 (registry placeholder): in G3D mode (2) tail-calls shutdownGraphics 0045bde0; otherwise, when a visual
// engine exists, deletes the adorn at +0xb4 (cleared) and the visual engine at +0xb8 (left as is) through their
// virtual destructors. Open (72 = 72 B): this form loads +0xb8 before clearing +0xb4. Byte-identical when +0xb4 is a
// std::auto_ptr<RBX::Adorn> and the body reads `adorn.reset(); delete visualEngine;` (measured through a scratch
// cast). Layout evidence for that type (proposal for the CRobloxView.h owner): setDataModel 0045f7b0 assigns +0xb0
// and +0xb4 with the auto_ptr::reset shape (`if (p != old) delete old; member = p`) and the destructor 0045fbe0
// destroys them as members (EH states 8 / 7) while +0xb8 is never destroyed there.
// dup5: public: void __thiscall CRobloxWnd::releaseRenderer(void) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here
// 0045b4a0 (registry placeholder; CWnd::OnWndMsg override in vtable 008199f4): focus, keyboard and mouse messages are
// forwarded to the DxUserInput (processMessage 00468b90) with the window's GWindow made current and the view
// invalidated; mouse moves, the wheel and button-downs (which also take the focus) are consumed (*pResult = 0,
// TRUE), the rest continue to CWnd::OnWndMsg. Jump table 0045b5b0 / index bytes 0045b5c4 for 0x201..0x20a:
// down -> SetFocus + consumed, up / double-click -> *pResult = 0 but not consumed, middle button -> default.
// PARKED (302 = 302 B, measured in the scratch header build): same control flow, calls and jump table; the target
// keeps the message in edi and this in esi (this build swaps them) and gives the keyboard cases their own
// `xor bl,bl` block. Rejected: `handled = true` before `*pResult = 0`, `bool handled = false` initialised at the top
// (334 B, flag spilled to the frame), the unit flags without /Oi /Ot (no change).
// dup5: public: virtual int __thiscall CRobloxWnd::OnWndMsg(unsigned int,unsigned int,long,long *) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045d4c0: creates the renderer for the given client size (mode 2: G3D 0045d280, otherwise RbxGfx 0045cbf0), sets the
// render-mode global 00942ec4 (1 in G3D mode) and halves the 009326f8 scale (0.5f from 00819bac) when 00678510 reports
// less than 0x1ab3f00 (28 MB) of video memory.
extern "C" int fn_00678510();   // INFERRED: available video memory in bytes
namespace RBX { extern int renderMode; }   // 00942ec4
extern "C" float g_009326f8;   // INFERRED: unnamed float global, data-initialized to 1.0f
// dup5: public: void __thiscall CRobloxWnd::createRenderer(int,int) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045bf60 (WM_WINDOWPOSCHANGING; identity registry ICF-folds this with CXTPSyntaxEditColorSampleText::OnEnable)
// dup5: public: void __thiscall CRobloxWnd::OnWindowPosChanging(struct tagWINDOWPOS *) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045bf80 (WM_CLOSE)
// dup5: public: void __thiscall CRobloxWnd::OnClose(void) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045bf30 (WM_KILLFOCUS)
// dup5: public: void __thiscall CRobloxWnd::OnKillFocus(class CWnd *) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// 0045aff0 (WM_ERASEBKGND)
// dup5: public: int __thiscall CRobloxWnd::OnEraseBkgnd(class CDC *) defined in native-classes/CRobloxWndWindow.cpp (obj CRobloxWndWindow.obj); definition dropped here

// Message map 0081a398: entries 0081a3a8 in this order in the target (11 entries). Handlers without native bodies are
// declared in CRobloxView.h with their addresses; the link binds them to the converted exact functions.
BEGIN_MESSAGE_MAP(CRobloxWnd, CWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_ERASEBKGND()
    ON_WM_PAINT()
    { WM_SIZE, 0, 0, 0, AfxSig_vwii, (AFX_PMSG)(AFX_PMSGW)static_cast<void (AFX_MSG_CALL CWnd::*)(UINT, int, int)>(&CRobloxWnd::OnSizeMessage) },   // 0045d7c0
    { WM_TIMER, 0, 0, 0, AfxSig_vw, (AFX_PMSG)(AFX_PMSGW)static_cast<void (AFX_MSG_CALL CWnd::*)(UINT_PTR)>(reinterpret_cast<void (AFX_MSG_CALL CRobloxWnd::*)(UINT_PTR)>(&CRobloxWnd::handle)) },   // 0045cba0
    ON_WM_SETFOCUS()
    ON_WM_KILLFOCUS()
    ON_MESSAGE(0x4bb, &CRobloxWnd::OnMessage4bb)
    ON_WM_WINDOWPOSCHANGING()
    ON_WM_CLOSE()
END_MESSAGE_MAP()

// 2008-06 subchat_2 recoveries (inactive). 0045bf90: CRobloxWnd::windowCommand. With the input lock held and keyboard
// acquisition suspended, it sends Alt down, PrintScreen down/up, Alt up through SendInput (the scan codes come from
// MapVirtualKeyA; the 2008 source looked up 0x2a for the PrintScreen scan code, which the bytes show).
#include <afxwin.h>

// INFERRED: the 2008 source used a flat 7-dword keyboard input record (the bytes write wVk and wScan as whole dwords).
struct RbxKeyInput { DWORD type; DWORD vk; DWORD scan; DWORD flags; DWORD time; DWORD extra; DWORD pad; };

void CRobloxWnd::windowCommand()
{
    ATL::CComCritSecLock<DxCriticalSection> lock(userInput->mutex);
    bool acquired = userInput->keyboardAcquired;
    if (acquired)
        userInput->setKeyboardWanted(false);

    RbxKeyInput in[4];
    in[0].type = 1; in[0].vk = 0x12;
    in[0].scan = MapVirtualKeyA(0x12, 0);
    in[0].flags = 0; in[0].time = 0; in[0].extra = 0; in[0].pad = 0;
    in[1].type = 1; in[1].vk = 0x2c;
    in[1].scan = MapVirtualKeyA(0x2a, 0);
    in[1].flags = 0; in[1].time = 0; in[1].extra = 0; in[1].pad = 0;
    in[2].type = 1; in[2].vk = 0x2c;
    in[2].scan = MapVirtualKeyA(0x2a, 0);
    in[2].flags = 2; in[2].time = 0; in[2].extra = 0; in[2].pad = 0;
    in[3].type = 1; in[3].vk = 0x12;
    in[3].scan = MapVirtualKeyA(0x12, 0);
    in[3].flags = 2; in[3].time = 0; in[3].extra = 0; in[3].pad = 0;
    SendInput(4, (LPINPUT)in, sizeof(RbxKeyInput));

    if (acquired)
        userInput->setKeyboardWanted(true);
}
