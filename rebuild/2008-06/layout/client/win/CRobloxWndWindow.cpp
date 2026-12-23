// =============================================================================
// CRobloxWndWindow.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CRobloxWndWindow.cpp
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
#include <memory>
#include "RbxGraphics/Adorn2008.h"   // complete RBX::Adorn for the virtual delete in releaseRenderer
#include "CRenderSettings.h"
#include "util/Profiling.h"

// INFERRED: a scope object of one Stopwatch pointer. 0045beb0 stores the stopwatch address in its frame, ticks it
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

void CRobloxWnd::handle(int code)
{
	switch (code) {
		case 0:
		swapBuffers();
		applyPendingThrottle();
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

void CRobloxWnd::swapBuffers()
{
	if (f8a) {
		// INFERRED: 0xb0 holds the RBX::ViewBase (CRobloxView.h types it void*; proposal for its owner).
		StopwatchScope scope(slot_b0->getRenderStats().swapBuffer);
		adorn->swapGLBuffers();
		f8a = false;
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

// (was NATIVE_CROBLOXWND_MEMBER_DECLS_PENDING: CRobloxView.h now declares these members)
// Proposal for its owner, inside CRobloxWnd (names INFERRED from the bodies; measured against a scratch header copy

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

void CRobloxWnd::OnWindowPosChanging(WINDOWPOS* lpwndpos)
{
	CWnd::OnWindowPosChanging(lpwndpos);
	swapBuffers();
}

void CRobloxWnd::OnClose()
{
	swapBuffers();
	CWnd::OnClose();
}

void CRobloxWnd::OnKillFocus(CWnd* newWnd)
{
	if (userInput.get())
		userInput->setKeyboardWanted(false);
	swapBuffers();
	CWnd::OnKillFocus(newWnd);
}

BOOL CRobloxWnd::OnEraseBkgnd(CDC* pDC)
{
	if (flag_a8)
		return CWnd::OnEraseBkgnd(pDC);
	return TRUE;
}

void CRobloxWnd::setActive(bool)
{
}

IMPLEMENT_DYNAMIC(CRobloxWnd, CWnd)   // orig GetRuntimeClass 0045afd0, CRuntimeClass 0x819730

extern int nativeStartupMode;   // 0096d358

// PARKED at 94.8% (308 = 308 B, EH states 5/6/0xa and every other store now match): only the order of the byte-flag stores against
// the pendingThrottle fstp / state-5 store differs (target: fstp 0x90, push 0xc048, state 5, flags, new; here flags come first).
// Rejected: /Oi /Ot /fp:fast flags (no change), flags assigned in the body (extra zero store of 0x98 etc.), per-member flags.
CRobloxWnd::CRobloxWnd(int arg)
	: flag_80(true), // INFERRED: member-initializer list in declaration order (ctor 0045c730 store order and EH states)
	f88(static_cast<unsigned char>(arg)), f89(0), f8a(0), f8b(1), // INFERRED: ctor 0045c730 stores byte,0,0,1 at +0x88..+0x8b

	pendingThrottle(666.0),
	source_98(new RBX::Profiling::CodeProfiler("Render")),
	flag_9c(false),
	slot_a0(0),
	adorn(0),
	flag_a8(false),
	visualEngine(0)
{
	retries_60 = 0;
	CRenderSettings& settings = CRenderSettings::singleton();
	if (!nativeStartupMode)
		nativeStartupMode = settings.graphicsMode;
	mode_5c = nativeStartupMode;
	if (mode_5c == 1)
		mode_5c = 3;
}
