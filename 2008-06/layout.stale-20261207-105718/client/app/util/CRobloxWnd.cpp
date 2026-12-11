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
void CRobloxWnd::OnSize(UINT, int, int)
{
    if (visualEngine) {
        RECT rect;
        ::GetClientRect(m_hWnd, &rect);
        Ogre::Camera* camera = visualEngine->camera;
        Ogre::RenderTarget* target = visualEngine->renderTarget;
        // INFERRED: slot 0xc4 of the target's vtable is a RenderWindow virtual (not RenderTarget::update at 0x18).
        static_cast<Ogre::RenderWindow*>(target)->windowMovedOrResized();
        if (rect.bottom - rect.top && camera)
            camera->setAspectRatio((float)target->getWidth() / (float)target->getHeight());
        camera->yaw(Ogre::Radian(0.0f));
    }
}

// 0045b330
BOOL CRobloxWnd::PreCreateWindow(CREATESTRUCT& cs)
{
    LPCTSTR className = AfxRegisterWndClass(CS_DBLCLKS | CS_OWNDC | CS_HREDRAW | CS_VREDRAW, ::LoadCursor(NULL, IDC_ARROW));
    cs.style |= WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    cs.lpszClass = className;
    cs.cx = std::max(cs.cx, 100);
    cs.cy = std::max(cs.cy, 100);
    return CWnd::PreCreateWindow(cs);
}

// 0045b5d0 (INFERRED name OnSetFocus)
void CRobloxWnd::OnSetFocus(CWnd* oldWnd)
{
    CWnd::OnSetFocus(oldWnd);
    if (userInput.get())
        userInput->setKeyboardWanted(true);
}

// 0045cba0 (registry name handle(int); the 0 and 1 cases are the only ones the body distinguishes)
void CRobloxWnd::handle(int code)
{
    switch (code) {
    case 0:
        sub_0045beb0();
        sub_0045c890();
        break;
    case 1:
        if (dataModelPtr && userInput.get()) {
            userInput->updateMouse();
            Default();
            return;
        }
        break;
    }
    Default();
}

// 0045beb0 (registry placeholder; CRobloxView.h name sub_0045beb0, called by handle(0) 0045cba0): when the swap flag
// at 0x8a is set, swaps the GL buffers under RenderStats::swapBuffer (+0x58 of the view's getRenderStats(), slot 7
// [vtbl+0x1c] of the object at 0xb0; GWindow::swapGLBuffers is slot 16 [vtbl+0x40] of the adorn at 0xa4).
void CRobloxWnd::sub_0045beb0()
{
    if (flags_88_8b[2]) {
        // INFERRED: 0xb0 holds the RBX::ViewBase (CRobloxView.h types it void*; proposal for its owner).
        StopwatchScope scope(slot_b0->getRenderStats().swapBuffer);
        adorn->swapGLBuffers();
        flags_88_8b[2] = false;
    }
}

// 0045bde0 (INFERRED name shutdownGraphics)
void CRobloxWnd::shutdownGraphics()
{
    if (adorn)
        adorn->makeCurrent();
    if (renderDevice.get()) {
        renderDevice->cleanup();
        renderDevice.reset();
    }
    if (adorn) {
        delete adorn;
        adorn = NULL;
    }
}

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
int CRobloxWnd::OnCreate(LPCREATESTRUCT cs)
{
    if (CWnd::OnCreate(cs) == -1)
        return -1;
    // INFERRED: +0xa0 holds the window thread id (CRobloxView.h: void* slot_a0).
    slot_a0 = reinterpret_cast<void*>(::GetCurrentThreadId());
    CRect rect;
    GetClientRect(&rect);
    try {
        createRenderer(rect.Width(), rect.Height());
        SetTimer(0, 200, NULL);
        SetTimer(1, 100, NULL);
    } catch (std::exception& e) {
        CString message;
        message.Format("Unable to run Roblox.\n\n%s", e.what());
        AfxMessageBox(message);
        return -1;
    }
    return 0;
}

// 0045be60 (registry placeholder): in G3D mode (2) tail-calls shutdownGraphics 0045bde0; otherwise, when a visual
// engine exists, deletes the adorn at +0xb4 (cleared) and the visual engine at +0xb8 (left as is) through their
// virtual destructors. Open (72 = 72 B): this form loads +0xb8 before clearing +0xb4. Byte-identical when +0xb4 is a
// std::auto_ptr<RBX::Adorn> and the body reads `adorn.reset(); delete visualEngine;` (measured through a scratch
// cast). Layout evidence for that type (proposal for the CRobloxView.h owner): setDataModel 0045f7b0 assigns +0xb0
// and +0xb4 with the auto_ptr::reset shape (`if (p != old) delete old; member = p`) and the destructor 0045fbe0
// destroys them as members (EH states 8 / 7) while +0xb8 is never destroyed there.
void CRobloxWnd::releaseRenderer()
{
    if (mode_5c == 2) {
        shutdownGraphics();
        return;
    }
    if (visualEngine) {
        // INFERRED: +0xb4 holds the RBX::Adorn (CRobloxView.h types it void*; getMetric casts it the same way).
        // INFERRED: +0xb4 is a std::auto_ptr<RBX::Adorn> (setDataModel 0045f7b0 uses the reset shape, dtor 0045fbe0 destroys it as a member)
        slot_b4.reset();
        delete visualEngine;
    }
}
// 0045b4a0 (registry placeholder; CWnd::OnWndMsg override in vtable 008199f4): focus, keyboard and mouse messages are
// forwarded to the DxUserInput (processMessage 00468b90) with the window's GWindow made current and the view
// invalidated; mouse moves, the wheel and button-downs (which also take the focus) are consumed (*pResult = 0,
// TRUE), the rest continue to CWnd::OnWndMsg. Jump table 0045b5b0 / index bytes 0045b5c4 for 0x201..0x20a:
// down -> SetFocus + consumed, up / double-click -> *pResult = 0 but not consumed, middle button -> default.
// PARKED (302 = 302 B, measured in the scratch header build): same control flow, calls and jump table; the target
// keeps the message in edi and this in esi (this build swaps them) and gives the keyboard cases their own
// `xor bl,bl` block. Rejected: `handled = true` before `*pResult = 0`, `bool handled = false` initialised at the top
// (334 B, flag spilled to the frame), the unit flags without /Oi /Ot (no change).
BOOL CRobloxWnd::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
    bool handled;
    switch (message) {
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
    case WM_MOUSEACTIVATE:
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_CHAR:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
    case WM_SYSCHAR:
        handled = false;
        break;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
        SetFocus();
        // fall through
    case WM_MOUSEMOVE:
    case WM_MOUSEWHEEL:
        *pResult = 0;
        handled = true;
        break;
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
        *pResult = 0;
        handled = false;
        break;
    case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDBLCLK:
        *pResult = 0;
        handled = false;
        break;
    default:
        return CWnd::OnWndMsg(message, wParam, lParam, pResult);
    }
    if (dataModelPtr) {
        adorn->makeCurrent();
        if (userInput.get())
            userInput->processMessage(message, wParam, lParam);
        Invalidate();
    }
    if (handled)
        return TRUE;
    return CWnd::OnWndMsg(message, wParam, lParam, pResult);
}

// 0045d4c0: creates the renderer for the given client size (mode 2: G3D 0045d280, otherwise RbxGfx 0045cbf0), sets the
// render-mode global 00942ec4 (1 in G3D mode) and halves the 009326f8 scale (0.5f from 00819bac) when 00678510 reports
// less than 0x1ab3f00 (28 MB) of video memory.
extern "C" int fn_00678510();   // INFERRED: available video memory in bytes
namespace RBX { extern int renderMode; }   // 00942ec4
// INFERRED: writable float global at original VA 0x009326f8; pinned .data is 1.0f and createRenderer lowers it to 0.5f.
extern "C" float g_009326f8 = 1.0f;
void CRobloxWnd::createRenderer(int width, int height)
{
    if (mode_5c == 2)
        initG3DRenderer(width, height);
    else
        initRbxGfxRenderer(width, height);
    RBX::renderMode = (mode_5c == 2);
    if (fn_00678510() < 0x1ab3f00)
        g_009326f8 = 0.5f;
}

// 0045bf60 (WM_WINDOWPOSCHANGING; identity registry ICF-folds this with CXTPSyntaxEditColorSampleText::OnEnable)
void CRobloxWnd::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
    CWnd::OnWindowPosChanging(lpwndpos);
    sub_0045beb0();
}

// 0045bf80 (WM_CLOSE)
void CRobloxWnd::OnClose()
{
    sub_0045beb0();
    CWnd::OnClose();
}

// 0045bf30 (WM_KILLFOCUS)
void CRobloxWnd::OnKillFocus(CWnd* newWnd)
{
    if (userInput.get())
        userInput->setKeyboardWanted(false);
    sub_0045beb0();
    CWnd::OnKillFocus(newWnd);
}

// 0045aff0 (WM_ERASEBKGND)
BOOL CRobloxWnd::OnEraseBkgnd(CDC* pDC)
{
    if (flag_a8)
        return CWnd::OnEraseBkgnd(pDC);
    return TRUE;
}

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

#include "v8datamodel/DataModel.h"
#include <GL/gl.h>

// 00974d74: global ContentProvider pointer (defined in GuiContentProviderState.cpp), set for the duration of draw
namespace RBX { extern ContentProvider* guiContentProvider; }

namespace {
// INFERRED: scope guard that restores the re-entrancy flag at 0x89 (saved at [esp+0xc], restored on exit)
struct FlagGuard {
    unsigned char* p;
    unsigned char saved;
    explicit FlagGuard(unsigned char* f) : p(f), saved(*f) { *f = true; }
    ~FlagGuard() { *p = saved; }
};
}

// 0045e6c0
void CRobloxWnd::draw(int arg)
{
    if (flags_88_8b[1])
        return;
    FlagGuard guard(&flags_88_8b[1]);

    if (!dataModelPtr.get()) {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(0x4100);
    } else if (!slot_b0.get()) {
        if (slot_78.get())
            slot_78->runViewValid(static_cast<RBX::IRunView*>(this));
    } else {
        RBX::guiContentProvider = dataModelPtr->getContentProvider();
        if (mode_5c == 2)
            render(arg);
        else
            doRender(arg);
        RBX::guiContentProvider = 0;
    }
}

// INFERRED: minimal member-call shims for callees whose real classes are not recovered; each is a plain thiscall at the address given.
struct RbxGWindowOps { void makeCurrent(); };            // 0045ad50
struct RbxRenderDeviceOps { void beginFrame(); void endFrame(); };   // 0047ce40 / 0047cea0
struct RbxDataModelOps { bool unknown575820(); };        // 00575820
struct ProfilerMark {                                     // 005c3f80 ctor, 005c42d0 dtor (24-byte stack object)
    char data[24]; // INFERRED: 24 bytes from the frame layout (rc RECT overlays it in the other branch)
    ProfilerMark(void* profiler, bool enable);
    ~ProfilerMark();
};
void fn_00548cb0();                                       // RenderBaseMesh::makeVAR
char* fn_00412d50();                                      // GlobalSettingsItem<CRenderSettings>::singleton
// INFERRED: unknown global object with a vtable; slot 2 takes one pointer and returns bool.
struct UnkIface {
    virtual void slot0();
    virtual void slot1();
    virtual char slot2(void* arg);
};
extern UnkIface* g_0096d510;
extern char g_009738a1;

// 0045e910
bool CRobloxWnd::tryPaint()
{
    bool drawn = false;
    CPaintDC dc(this);

    if (adorn && dc.m_hDC && dataModelPtr.get() && !::IsRectEmpty(&dc.m_ps.rcPaint))
    {
        reinterpret_cast<RbxGWindowOps*>(adorn)->makeCurrent();
        if (renderDevice.get() == 0) {
            RECT rc;
            ::GetClientRect(m_hWnd, &rc);
            ::DrawTextA(dc.m_hDC, "Roblox can't run with your graphics driver", -1, &rc, 0x8000);
        } else {
            void* prof = source_98.get(); ProfilerMark mark(prof, true);
            sub_0045beb0();
            reinterpret_cast<RbxRenderDeviceOps*>(renderDevice.get())->beginFrame();
            draw(1);
            drawn = true;
            reinterpret_cast<RbxRenderDeviceOps*>(renderDevice.get())->endFrame();
            flags_88_8b[2] = true;
            if (flags_88_8b[3] == 0) {
                char* s = fn_00412d50();
                void* arg = s ? s + 0x14 : 0;
                // STOPGAP: guard g_0096d510 (OneBuildDataZero=0) against WM_PAINT 0xC000041D null deref
                if (!g_0096d510 || !g_0096d510->slot2(arg) || !reinterpret_cast<RbxDataModelOps*>(dataModelPtr.get())->unknown575820()) {
                    sub_0045beb0();
                    flags_88_8b[3] = false;
                }
            } else {
                sub_0045beb0();
                flags_88_8b[3] = false;
            }
            if (flag_80) {
                flag_80 = false;
                fn_00548cb0();
                g_009738a1 = 1;
            }
        }
    }
    return drawn;
}

// INFERRED: the object at this+0xb8 holds a pointer (at +0xc) to an object whose vtable slots 3 and 4 return the
// surface width and height (draft evidence: AutoRecover_0045e7a0 byte-compared 52% before this rewrite).
struct RbxSurfaceInner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int getWidth();
    virtual int getHeight();
};
struct RbxSurfaceHolder {
    char pad[0xc];
    RbxSurfaceInner* inner;
};
extern bool g_skipPaintCheck_0096df64;

// 0045e7a0 PARKED: best 77% (frame 0x5c vs 0x68, push order ebp/esi/edi; 3 hypotheses rejected: hoisted holder, per-use reload (best), CRect copy)
bool CRobloxWnd::repaintIfResized()
{
    if (!g_skipPaintCheck_0096df64) {
        bool needInvalidate = false;
        {
            CPaintDC dc(this);
            int left = dc.m_ps.rcPaint.left;
            int top = dc.m_ps.rcPaint.top;
            int right = dc.m_ps.rcPaint.right;
            int bottom = dc.m_ps.rcPaint.bottom;
            if (right != 0 || left != 0 || top != 0 || bottom != 0) {
                if ((right - left + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth() ||
                    (bottom - top + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight())
                {
                    reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth();
                    reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight();
                    needInvalidate = true;
                }
            }
        }
        if (needInvalidate) {
            CWnd* top = this;
            CWnd* p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            while (p) {
                top = p;
                p = CWnd::FromHandle(::GetParent(top->m_hWnd));
            }
            ::InvalidateRgn(top->m_hWnd, NULL, FALSE);
            g_skipPaintCheck_0096df64 = true;
            return false;
        }
    } else {
        g_skipPaintCheck_0096df64 = false;
    }
    draw(1);
    return true;
}

// 0045eaa0 WM_PAINT: mode 2 paints through tryPaint (0045e910), otherwise repaintIfResized (0045e7a0); when nothing was
// drawn the run service is told the view is valid again (005555e0).
void CRobloxWnd::OnPaint()
{
    bool handled;
    if (mode_5c == 2)
        handled = tryPaint();
    else
        handled = repaintIfResized();

    if (!handled && slot_78.get())
        slot_78->runViewValid(static_cast<RBX::IRunView*>(this));
}
