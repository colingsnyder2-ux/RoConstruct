// =============================================================================
// CRobloxWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/CRobloxWnd.cpp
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
#include <afxwin.h>
#include "v8datamodel/DataModel.h"
#include "GLG3D/glcalls.h"
#include <new>
#include "RenderLib/ViewNew2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "CRenderSettings.h"
#include "reflection/enumconverter.h"
#include "util/Utilities.h"
#include <stdio.h>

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

// CRobloxWnd::finishAttach (0045ead0) - native 2008-06.
// Identities (work/2008-06/identity-registry.json): 0096eff4 = G3D::GWindow::m_current, so the first block is the
// inline gWindow->makeCurrent() (vtable +0x98 reallyMakeCurrent); 0041eea0 = ServiceProvider::create<ContentProvider>()
// const (the null test before the call is the inline static create(const ServiceProvider*) of v8tree/Service.h);
// 00974d74 = RBX::guiContentProvider (GuiContentProviderState.cpp); 005756e0 = DataModel::buildGui(Adorn*) on +0x70
// with the +0xb4 word. Caller: CRobloxView::OnInitialUpdate 0045a4a0.
// the explicit if/else (else branch `xor eax, eax`, one store after the join) is byte-exact. Rejected:
// the inline static ServiceProvider::create<ContentProvider>(dataModelPtr.get()) (87 B, zero CSE'd into edi),
// the same with /Oi /Ot /fp:fast (87 B), and `provider = NULL; if (...) provider = ...` (83 B, xor hoisted).

// RBX::ContentProvider: only the name is needed (CRobloxView.h already sees util/ContentProvider.h).

namespace RBX
{
	extern ContentProvider* guiContentProvider;   // 00974d74
	class Adorn;
	class ContentProvider;
}

// 0045ead0
void CRobloxWnd::finishAttach()
{
	adorn->makeCurrent();
	RBX::ContentProvider* provider;
	if (dataModelPtr)
		provider = dataModelPtr->create<RBX::ContentProvider>();
	else
		provider = NULL;
	RBX::guiContentProvider = provider;
	// INFERRED: +0xb4 (CRobloxView.h slot_b4) is the Adorn* that 005756e0 DataModel::buildGui takes.
	dataModelPtr->buildGui(slot_b4.get());
	RBX::guiContentProvider = NULL;
}

// 0045d7c0 (WM_SIZE, AfxSig_vwii): sane sizes only (1..0x2000), CWnd::OnSize through Default, then the mode-specific resize.
void CRobloxWnd::OnSizeMessage(UINT type, int cx, int cy)
{
    if (cx > 0 && cy > 0 && cx <= 0x2000 && cy <= 0x2000) {
        Default();
        if (mode_5c == 2)
            resizeG3D(type, cx, cy);
        else
            OnSize(type, cx, cy);
    }
}

// INFERRED: global holding the currently activated GWindow (0x96eff4)
extern G3D::GWindow* g_currentWindow_0096eff4;

// 0045d650 PARKED at 96.3% (354 = 354 B): only instruction scheduling differs (notifyResize arg regs, `mov ecx,[esi+0xac]` before `add esp,0x14`). Rejected: cached dev for notifyResize (83%), temp Rect2D (push eax), float locals.
void CRobloxWnd::resizeG3D(UINT, int width, int height)
{
    if (adorn == 0 || renderDevice.get() == 0)
        return;

    std::string renderer(G3D::GLCaps::renderer());
    bool isRadeon7500;
    {
        std::string pattern("MOBILITY RADEON 7500");
        isRadeon7500 = G3D::beginsWith(renderer, pattern);
    }

    if (isRadeon7500) {
        releaseRenderer();
        try {
            createRenderer(width, height); // INFERRED: catch(...) swallows a failure to recreate (target has an empty catch funclet)
            G3D::GWindow* eng = adorn;
            if (g_currentWindow_0096eff4 != eng) {
                // INFERRED: vtable slot 0x98 of the window (0045d650 loads it directly; the G3D header's makeCurrent is not virtual)
                typedef void (__thiscall *VirtualWindowFn)(G3D::GWindow*);
                reinterpret_cast<VirtualWindowFn*>(*reinterpret_cast<void***>(eng))[0x98 / 4](eng);
                g_currentWindow_0096eff4 = eng;
            }
        } catch (...) {
        }
    } else {
        renderDevice->notifyResize(width, height);
        G3D::RenderDevice* dev = renderDevice.get();
        G3D::Rect2D r = G3D::Rect2D::xywh(0.0f, 0.0f, (float)dev->width(), (float)dev->height());
        renderDevice->setViewport(r);
    }
    f8b = true;
}

// ---- merged from CRobloxWnd_GetMessageMap.cpp ----
extern "C" {
	void __fastcall fn_006a0e24(void* self, int edx);
	extern char g_0080e684[];
	extern char g_0081a39c[];
	void* __cdecl fn_00412cf0() {
		void* p = ::operator new(0xf0);
		if (!p) return 0;
		fn_006a0e24(p, 0);
		*(void**)p = g_0080e684;
		return p;
	}
	void* __cdecl fn_0045fe10() { return g_0081a39c; }
}
#pragma comment(linker, "/alternatename:@fn_006a0e24@8=??0CMDIChildWnd@@QAE@XZ")

// ---- merged from CRobloxWnd_setupLegacy.cpp ----
extern "C" void __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx)
{
    RBX::ViewBase* view = new RBX::ViewNew::ViewRbxGfx(self->dataModelPtr);
    self->slot_b0.reset(view);   // INFERRED: slot_b0/slot_b4 are std::auto_ptr in CRobloxView.h; reset() is the compare/delete/store sequence

    RBX::AdornRbxGfx* adorn = new RBX::AdornRbxGfx(self->visualEngine);
    self->slot_b4.reset(adorn);
}

// ---- merged from CRobloxWnd_getMetric.cpp ----
extern bool nativeShadowThrottle;             // 00962f64 (defined in OgreRbxEntity.cpp)

// (the target returns "" for unknown names too). INFERRED: reduced behaviour, not byte-matched.
std::string CRobloxWnd::getMetric(const std::string& name) const
{
    if (name == "graphicsMode")
        return RBX::Reflection::EnumDesc<CRenderSettings::GraphicsMode>::singleton().convertToString(
            reinterpret_cast<const CRenderSettings::GraphicsMode&>(mode_5c));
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
    return "";
}
