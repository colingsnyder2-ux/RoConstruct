// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxView.h"
#include <atlsync.h>
#include "CRenderSettings.h"
#define RBX_PROFILING_MARK_NOINLINE // Mark 005c3f80 / ~Mark 005c42d0 are called out of line here
#include "util/Profiling.h"
#include "ViewNew/RenderBaseMesh.h"
#include "util/DxUserInput.h"
#include "RenderLib/ViewBase2008.h"
#include "RbxGraphics/Adorn2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include <OgreCamera.h>
#include <OgreRenderWindow.h>
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "LogManager.h"
#include "CWorkspace.h"
#include "util/standardout.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/UserController.h"
#include "RenderStatsItem2008/RenderStatsItem2008.h"
#include <OgreAnimation.h>
#include <OgreSceneManager.h>
#include <shlobj.h>
#include <string>

BEGIN_MESSAGE_MAP(CRobloxWnd, CWnd)
ON_WM_CREATE()
ON_WM_DESTROY()
ON_WM_ERASEBKGND()

ON_WM_PAINT(){WM_SIZE, 0, 0, 0, AfxSig_vwii,
    (AFX_PMSG)(AFX_PMSGW) static_cast<void (AFX_MSG_CALL CWnd::*)(UINT, int, int)>(
        &CRobloxWnd::OnSizeMessage)}, // 0045d7c0
    {WM_TIMER, 0, 0, 0, AfxSig_vw,
        (AFX_PMSG)(AFX_PMSGW) static_cast<void (AFX_MSG_CALL CWnd::*)(UINT_PTR)>(
            reinterpret_cast<void (AFX_MSG_CALL CRobloxWnd::*)(UINT_PTR)>(&CRobloxWnd::handle))}, // 0045cba0
    ON_WM_SETFOCUS() ON_WM_KILLFOCUS() ON_MESSAGE(0x4bb, &CRobloxWnd::OnMessage4bb) ON_WM_WINDOWPOSCHANGING()
        ON_WM_CLOSE() END_MESSAGE_MAP()

    // INFERRED: the 2008 source used a flat 7-dword keyboard input record (the bytes write wVk and wScan as whole dwords).
    struct RbxKeyInput
{
	DWORD type;
	DWORD vk;
	DWORD scan;
	DWORD flags;
	DWORD time;
	DWORD extra;
	DWORD pad;
};

void CRobloxWnd::windowCommand()
{
	ATL::CComCritSecLock<DxCriticalSection> lock(userInput->mutex);
	bool acquired = userInput->keyboardAcquired;
	if (acquired)
		userInput->setKeyboardWanted(false);

	RbxKeyInput in[4];
	in[0].type = 1;
	in[0].vk = 0x12;
	in[0].scan = MapVirtualKeyA(0x12, 0);
	in[0].flags = 0;
	in[0].time = 0;
	in[0].extra = 0;
	in[0].pad = 0;
	in[1].type = 1;
	in[1].vk = 0x2c;
	in[1].scan = MapVirtualKeyA(0x2a, 0);
	in[1].flags = 0;
	in[1].time = 0;
	in[1].extra = 0;
	in[1].pad = 0;
	in[2].type = 1;
	in[2].vk = 0x2c;
	in[2].scan = MapVirtualKeyA(0x2a, 0);
	in[2].flags = 2;
	in[2].time = 0;
	in[2].extra = 0;
	in[2].pad = 0;
	in[3].type = 1;
	in[3].vk = 0x12;
	in[3].scan = MapVirtualKeyA(0x12, 0);
	in[3].flags = 2;
	in[3].time = 0;
	in[3].extra = 0;
	in[3].pad = 0;
	SendInput(4, (LPINPUT)in, sizeof(RbxKeyInput));

	if (acquired)
		userInput->setKeyboardWanted(true);
}

// RBX::ContentProvider: only the name is needed (CRobloxView.h already sees util/ContentProvider.h).

namespace RBX
{
	extern ContentProvider* guiContentProvider; // 00974d74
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
	if (cx > 0 && cy > 0 && cx <= 0x2000 && cy <= 0x2000)
	{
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

	if (isRadeon7500)
	{
		releaseRenderer();
		try
		{
			createRenderer(width,
			    height); // INFERRED: catch(...) swallows a failure to recreate (target has an empty catch funclet)
			G3D::GWindow* eng = adorn;
			if (g_currentWindow_0096eff4 != eng)
			{
				// INFERRED: vtable slot 0x98 of the window (0045d650 loads it directly; the G3D header's makeCurrent is not virtual)
				typedef void(__thiscall * VirtualWindowFn)(G3D::GWindow*);
				reinterpret_cast<VirtualWindowFn*>(*reinterpret_cast<void***>(eng))[0x98 / 4](eng);
				g_currentWindow_0096eff4 = eng;
			}
		}
		catch (...)
		{
		}
	}
	else
	{
		renderDevice->notifyResize(width, height);
		G3D::RenderDevice* dev = renderDevice.get();
		G3D::Rect2D r = G3D::Rect2D::xywh(0.0f, 0.0f, (float)dev->width(), (float)dev->height());
		renderDevice->setViewport(r);
	}
	f8b = true;
}

extern "C"
{
void __fastcall fn_006a0e24(void* self, int edx);
extern char g_0080e684[];
extern char g_0081a39c[];

void* __cdecl fn_00412cf0()
{
	void* p = ::operator new(0xf0);
	if (!p)
		return 0;
	fn_006a0e24(p, 0);
	*(void**)p = g_0080e684;
	return p;
}
}
#pragma comment(linker, "/alternatename:@fn_006a0e24@8=??0CMDIChildWnd@@QAE@XZ")

extern bool nativeShadowThrottle; // 00962f64 (defined in OgreRbxEntity.cpp)

// (the target returns "" for unknown names too). INFERRED: reduced behaviour, not byte-matched.
std::string CRobloxWnd::getMetric(const std::string& name) const
{
	if (name == "graphicsMode")
		return RBX::Reflection::EnumDesc<CRenderSettings::GraphicsMode>::singleton().convertToString(
		    reinterpret_cast<const CRenderSettings::GraphicsMode&>(mode_5c));
	if (name == "antiAliasing")
	{
		if (!visualEngine)
			return "N/A";
		std::string result;
		switch (visualEngine->antialiasing)
		{
		case 1:
			result = "On";
			break;
		case 2:
			result = "Off";
			break;
		}
		return result;
	}
	if (name == "videoMemory")
	{
		int memory = Ogre::getVideoMemory();
		return RBX::StringConverter<int>::convertToString(memory);
	}
	if (name == "GfxTime")
	{
		if (!visualEngine)
			return "?";
		float ms;
		if (nativeShadowThrottle)
		{
			if (visualEngine->frameHistory.getCount() == 0)
				return "??";
			ms = visualEngine->frameHistory.get(0)->time;
		}
		else
		{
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

namespace
{
	// INFERRED: scope guard that restores the re-entrancy flag at 0x89 (saved at [esp+0xc], restored on exit)
	struct FlagGuard
	{
		unsigned char* p;
		unsigned char saved;

		explicit FlagGuard(unsigned char* f) : p(f), saved(*f) { *f = true; }

		~FlagGuard() { *p = saved; }
	};
}

void CRobloxWnd::draw(int arg)
{
	if (f89)
		return;
	FlagGuard guard(&f89);

	if (!dataModelPtr.get())
	{
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(0x4100);
	}
	else if (!slot_b0.get())
	{
		if (slot_78.get())
			slot_78->runViewValid(static_cast<RBX::IRunView*>(this));
	}
	else
	{
		RBX::guiContentProvider = dataModelPtr->getContentProvider();
		if (mode_5c == 2)
			render(arg);
		else
			doRender(arg);
		RBX::guiContentProvider = 0;
	}
}

extern RBX::Reflection::BoundProp<bool, 1> prop_delaySwapBuffer;

namespace RBX
{
	namespace RenderBase
	{
		extern bool g3dVarDirty; // 009738a1

		inline void Mesh::flushVAR()
		{
			makeVAR();
			g3dVarDirty = true;
		}
	}
}

// 0045e910
bool CRobloxWnd::tryPaint()
{
	bool drawn = false;
	CPaintDC dc(this);

	if (adorn && dc.m_hDC && dataModelPtr.get() && !::IsRectEmpty(&dc.m_ps.rcPaint))
	{
		adorn->makeCurrent();
		if (renderDevice.get() == 0)
		{
			RECT rc;
			::GetClientRect(m_hWnd, &rc);
			::DrawTextA(dc.m_hDC, "Roblox can't run with your graphics driver", -1, &rc, 0x8000);
		}
		else
		{
			RBX::Profiling::Mark mark(*source_98, true);
			swapBuffers();
			renderDevice->beginFrame();
			draw(1);
			drawn = true;
			renderDevice->endFrame();
			f8a = true;
			if (f8b || !prop_delaySwapBuffer.getValue(&CRenderSettings::singleton()) || !dataModelPtr->isRunState())
			{
				swapBuffers();
				f8b = false;
			}
			if (flag_80)
			{
				flag_80 = false;
				RBX::RenderBase::Mesh::flushVAR();
			}
		}
	}
	return drawn;
}

// INFERRED: the object at this+0xb8 holds a pointer (at +0xc) to an object whose vtable slots 3 and 4 return the
// surface width and height (draft evidence: AutoRecover_0045e7a0 byte-compared 52% before this rewrite).
struct RbxSurfaceInner
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual int getWidth();
	virtual int getHeight();
};

struct RbxSurfaceHolder
{
	char pad[0xc];
	RbxSurfaceInner* inner;
};

extern bool g_skipPaintCheck_0096df64;

bool CRobloxWnd::repaintIfResized()
{
	if (!g_skipPaintCheck_0096df64)
	{
		bool needInvalidate = false;
		{
			CPaintDC dc(this);
			int left = dc.m_ps.rcPaint.left;
			int top = dc.m_ps.rcPaint.top;
			int right = dc.m_ps.rcPaint.right;
			int bottom = dc.m_ps.rcPaint.bottom;
			if (right != 0 || left != 0 || top != 0 || bottom != 0)
			{
				if ((right - left + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth() ||
				    (bottom - top + 1) < reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight())
				{
					reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getWidth();
					reinterpret_cast<RbxSurfaceHolder*>(visualEngine)->inner->getHeight();
					needInvalidate = true;
				}
			}
		}
		if (needInvalidate)
		{
			CWnd* top = this;
			CWnd* p = CWnd::FromHandle(::GetParent(top->m_hWnd));
			while (p)
			{
				top = p;
				p = CWnd::FromHandle(::GetParent(top->m_hWnd));
			}
			::InvalidateRgn(top->m_hWnd, NULL, FALSE);
			g_skipPaintCheck_0096df64 = true;
			return false;
		}
	}
	else
	{
		g_skipPaintCheck_0096df64 = false;
	}
	draw(1);
	return true;
}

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
	if (visualEngine)
	{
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
	LPCTSTR className =
	    AfxRegisterWndClass(CS_DBLCLKS | CS_OWNDC | CS_HREDRAW | CS_VREDRAW, ::LoadCursor(NULL, IDC_ARROW));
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
	switch (code)
	{
	case 0:
		swapBuffers();
		applyPendingThrottle();
		break;
	case 1:
		if (dataModelPtr && userInput.get())
		{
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
	if (f8a)
	{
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
	if (renderDevice.get())
	{
		renderDevice->cleanup();
		renderDevice.reset();
	}
	if (adorn)
	{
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
	try
	{
		createRenderer(rect.Width(), rect.Height());
		SetTimer(0, 200, NULL);
		SetTimer(1, 100, NULL);
	}
	catch (std::exception& e)
	{
		CString message;
		message.Format("Unable to run Roblox.\n\n%s", e.what());
		AfxMessageBox(message);
		return -1;
	}
	return 0;
}

void CRobloxWnd::releaseRenderer()
{
	if (mode_5c == 2)
	{
		shutdownGraphics();
		return;
	}
	if (visualEngine)
	{
		// INFERRED: +0xb4 holds the RBX::Adorn (CRobloxView.h types it void*; getMetric casts it the same way).
		// INFERRED: +0xb4 is a std::auto_ptr<RBX::Adorn> (setDataModel 0045f7b0 uses the reset shape, dtor 0045fbe0 destroys it as a member)
		slot_b4.reset();
		delete visualEngine;
	}
}

BOOL CRobloxWnd::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	bool handled;
	switch (message)
	{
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
	if (dataModelPtr)
	{
		adorn->makeCurrent();
		if (userInput.get())
			userInput->processMessage(message, wParam, lParam);
		Invalidate();
	}
	if (handled)
		return TRUE;
	return CWnd::OnWndMsg(message, wParam, lParam, pResult);
}

extern "C" int fn_00678510(); // INFERRED: available video memory in bytes

namespace RBX
{
	extern int renderMode;
} // 00942ec4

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

void CRobloxWnd::setActive(bool) {}

IMPLEMENT_DYNAMIC(CRobloxWnd, CWnd) // orig GetRuntimeClass 0045afd0, CRuntimeClass 0x819730

CRobloxWnd::CRobloxWnd(int arg)
    : flag_80(true), // INFERRED: member-initializer list in declaration order (ctor 0045c730 store order and EH states)
      f88(static_cast<unsigned char>(arg)),
      f89(0),
      f8a(0),
      f8b(1), // INFERRED: ctor 0045c730 stores byte,0,0,1 at +0x88..+0x8b

      pendingThrottle(666.0),
      source_98(new RBX::Profiling::CodeProfiler("Render")),
      flag_9c(false),
      slot_a0(0),
      adorn(0),
      flag_a8(false),
      visualEngine(0)
{
	retries_60 = 0;
	mode_5c = CRenderSettings::singleton().getLatchedGraphicsMode();
	if (mode_5c == 1)
		mode_5c = 3;
}

ATL::CCriticalSection throttleCriticalSection;

void CRobloxWnd::AdjustThrottle(double value)
{
	throttleCriticalSection.Enter();
	pendingThrottle = value;
	throttleCriticalSection.Leave();
}

void CRobloxWnd::InvalidateRunView()
{
	::InvalidateRgn(m_hWnd, NULL, FALSE);
}

CRobloxWnd::~CRobloxWnd()
{
	setDataModel(0);
}

// INFERRED: 0x006a0c68 is a thiscall helper (probably a base-class/MFC function) that is
extern "C" void __fastcall fn_006a0c68(CRobloxWnd* self);

extern "C" void __fastcall fn_0045bf80(CRobloxWnd* self, int unusedEdx)
{
	self->swapBuffers();
	fn_006a0c68(self);
}

// INFERRED: AFX_MODULE_STATE is private to MFC sources, so it is forward-declared
// here and accessed by raw offsets to match the disassembly.
class AFX_MODULE_STATE;
AFX_MODULE_STATE* __stdcall AfxGetModuleState();

// INFERRED: layout from the disassembly:
// state+4    = m_pCurrentWinApp
// app+0x20   = m_pMainWnd (CWinThread)
// wnd+0x20   = m_hWnd (CWnd)
// wnd+0xf8   = a byte flag in the derived main window class
extern "C" void fn_0045b0d0()
{
	char* state = reinterpret_cast<char*>(AfxGetModuleState());
	char* app = *reinterpret_cast<char**>(state + 4);
	char* wnd = *reinterpret_cast<char**>(app + 0x20);

	if (*reinterpret_cast<unsigned char*>(wnd + 0xf8) != 0)
	{
		HWND hWnd = *reinterpret_cast<HWND*>(wnd + 0x20);
		PostMessageA(hWnd, WM_COMMAND, 0x80f4, 0);
	}
}

// 0045d280 CRobloxWnd::initG3DRenderer (INFERRED name); member form of the fn_0045d280 draft. INFERRED: callee signatures follow the disassembly. Header types for G3D, RBX and CRenderSettings are not available here, so opaque pointers are used.
struct SettingsBlob
{
	int f[0x17];
};

extern "C" void* fn_00482b30(SettingsBlob* s, HWND h);
extern "C" int __fastcall fn_0045ba90(void* self, int unusedEdx, int a1);
extern "C" void* fn_00569620(void* out);
extern "C" void fn_005693a0(void* so, int type, const char* fmt, ...);
extern "C" void* fn_005690f0(void* out);
extern "C" void __fastcall fn_00600660(void* sp, int unusedEdx);

void CRobloxWnd::initG3DRenderer(int width, int height)
{
	SettingsBlob settings;
	::new (&settings) G3D::GWindow::Settings;
	settings.f[0] = width;
	settings.f[1] = height;
	settings.f[5] = 8;
	settings.f[6] = f88 ? 8 : 0;
	settings.f[7] = 0x18;
	settings.f[8] = 8;
	settings.f[9] = (int)CRenderSettings::aaSamples;

	CClientDC dc(this);
	RECT rc;
	::GetClientRect(m_hWnd, &rc);
	try
	{
		void* win = fn_00482b30(&settings, (HWND)dc.m_hDC);
		fn_0045ba90(this, 0, (int)win);
	}
	catch (std::exception& e)
	{
		if (retries_60 == 0 && CRenderSettings::singleton().getLatchedGraphicsMode() == CRenderSettings::AutoGraphicsMode)
		{
			++retries_60;
			char sp[8];
			void* so = *(void**)fn_00569620(sp);
			fn_005693a0(so, 2, "OpenGL-G3D failed: \"%s\". Trying RbxGfx.", e.what());
			fn_00600660(sp, 0);
			mode_5c = 3;
			try
			{
				initRbxGfxRenderer(width, height);
			}
			catch (...)
			{
				if (CRenderSettings::singleton().getLatchedGraphicsMode() == CRenderSettings::AutoGraphicsMode)
				{
					CRenderSettings::singleton().setGraphicsMode((CRenderSettings::GraphicsMode)3);
					char gs[8];
					void* g = *(void**)fn_005690f0(gs);
					((RBX::GlobalSettings*)g)->saveState();
					fn_00600660(gs, 0);
					AfxMessageBox(
					    "There has been an error in graphics initialization. ROBLOX has made changes to your settings.",
					    MB_ICONEXCLAMATION, 0);
					AfxPostQuitMessage(0);
					fn_0045b0d0();
					throw;
				}
				fn_0045b0d0();
				throw std::runtime_error(std::string("Graphics failed to initialize"));
			}
		}
		else
		{
			fn_0045b0d0();
			throw std::runtime_error(std::string("Graphics failed to initialize"));
		}
	}
}

namespace RBX
{
	ContentProvider* guiContentProvider = NULL;
}

std::string getFolderPath(int csidl)
{
	std::string result;
	LPITEMIDLIST pidl;
	char path[MAX_PATH];
	if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) && SHGetPathFromIDListA(pidl, path))
		result = path;
	return result;
}

#include <GLG3D/Texture.h>
#include <GLG3D/VARArea.h>
#include <GLG3D/DXCaps.h>

CRobloxWnd::RenderStatsItem::RenderStatsItem(RenderStats* renderStats) : renderStats(renderStats)
{
	createBoundChildItem("2D CPU Render", renderStats->render2D);
	Item* cpu = createBoundChildItem("3D CPU Total", renderStats->cpuRenderTotal);
	cpu->createBoundChildItem("CPU Shadow", renderStats->cpuShadow);
	cpu->createBoundChildItem("computeProxyArrays", renderStats->computeProxyArrays);
	cpu->createBoundChildItem("Sort", renderStats->sort);
	cpu->createBoundChildItem("Proxy count", renderStats->diffuseProxyCount);
	Item* triangles = cpu->createBoundChildItem("Total Triangles", renderStats->totalTriangles);
	triangles->createBoundChildItem("Ambient + Unshadowed", renderStats->unshadowedTriangles);
	triangles->createBoundChildItem("Mark Shadows", renderStats->markShadowsTriangles);
	triangles->createBoundChildItem("Shadowed Light", renderStats->shadowedLightTriangles);
	createBoundChildItem("SwapBuffer", renderStats->swapBuffer);

	aggregation = createChildItem("Aggregation");
	aggregation->createBoundChildItem("Total Chunks", RenderStats::chunkCount);
	aggregation->createBoundChildItem("Aggregated Chunks", RenderStats::aggregatedChunkCount);
	aggregation->createBoundChildItem("AggregateChunks", RenderStats::aggregateChunkCount);

	Item* memory = createChildItem("Memory");
	textureMemory = memory->createChildItem("Tex");
	varMemory = memory->createChildItem("VAR");
	videoMemory = memory->createChildItem("Video");

	Item* changes = createChildItem("State Changes");
	majorChanges = changes->createChildItem("Major");
	minorChanges = changes->createChildItem("Minor");
}

// 0045f570
void CRobloxWnd::RenderStatsItem::update()
{
	int chunks = RenderStats::chunkCount;
	if (chunks == 0)
	{
		aggregation->setValue(0, "n/a");
	}
	else if (RenderStats::aggregateChunkCount == 0)
	{
		aggregation->formatValue(0, "%.0f%%, %.2g", 0.0, 1.0);
	}
	else
	{
		float before = chunks;
		float after = RenderStats::aggregateChunkCount - RenderStats::aggregatedChunkCount + chunks;
		float ratio = (before - after) / (before - 1.0f);
		aggregation->formatValue(ratio, "%.0f%%, %.2g", 100.0f * ratio, before / after);
	}

	majorChanges->formatValue(
	    renderStats->majorGLStateChanges, "%d/%d", renderStats->majorGLStateChanges, renderStats->majorStateChanges);
	minorChanges->formatValue(
	    renderStats->minorGLStateChanges, "%d/%d", renderStats->minorGLStateChanges, renderStats->minorStateChanges);

	textureMemory->formatMem(G3D::Texture::sizeOfAllTexturesInMemory());
	varMemory->formatMem(G3D::VARArea::sizeOfAllVARAreasInMemory());
	videoMemory->formatMem(G3D::DXCaps::videoMemorySize());
}

// Creatable<Instance>::create<RenderStatsItem> 0045f730: in the original an implicit instance of the call in
// CRobloxWnd 0045faf8 (maintainer-owned unit), requested explicitly here.
template boost::shared_ptr<CRobloxWnd::RenderStatsItem> RBX::Creatable<RBX::Instance>::create<
    CRobloxWnd::RenderStatsItem, RenderStats*>(RenderStats*);

template class boost::_bi::list1<boost::_bi::value<G3D::Stopwatch const*> >;
template class boost::_bi::list1<boost::_bi::value<int const*> >;
template class boost::_bi::value<G3D::Stopwatch const*>;
template class boost::_bi::value<int const*>;
template class boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> >;
template class boost::function0<int, std::allocator<boost::function_base> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> >;

extern int nativeShadowMode; // 00962f68

extern "C" void fn_004d71a0(bool value);

// 0045cbf0
void CRobloxWnd::initRbxGfxRenderer(int width, int height)
{
	G3D::GWindow::Settings settings;
	settings.width = width;
	settings.height = height;
	settings.stencilBits = 8;
	settings.rgbBits = 8;
	settings.depthBits = 24;
	settings.alphaBits = f88 ? 8 : 0;
	settings.fsaaSamples = CRenderSettings::aaSamples;

	CClientDC dc(this);
	RECT rect;
	::GetClientRect(m_hWnd, &rect);

	int videoMemory = Ogre::getVideoMemory();
	visualEngine = new Ogre::VisualEngine();
	std::string gfxcard = RBX::DebugSettings::singleton().gfxcard();

	{
		// INFERRED: local names; video memory limits of the three shadow levels per card vendor
		CRenderSettings::ShadowMode shadowMode = CRenderSettings::singleton().shadowMode;
		bool shadows = false;
		int limits[3] = {100000000, 200000000, 400000000};
		int limitsATI[3] = {200000000, 400000000, 800000000};
		int limitsIntel[3] = {200000000, 800000000, 1600000000};
		int* limit = limits;
		if (Ogre::StringUtil::match(gfxcard, "*XPRESS*", false) || Ogre::StringUtil::match(gfxcard, "*Radeon*", false) ||
		    Ogre::StringUtil::match(gfxcard, "*ALL-IN-WONDER*", false))
			limit = limitsATI;
		else if (Ogre::StringUtil::match(gfxcard, "*Intel*", false))
			limit = limitsIntel;
		if (shadowMode == CRenderSettings::ShadowModeAuto)
		{
			if (videoMemory >= limit[0] && videoMemory < limit[1])
			{
				shadows = true;
				nativeShadowMode = 0;
			}
			else if (videoMemory >= limit[1] && videoMemory < limit[2])
			{
				shadows = true;
				nativeShadowMode = 1;
			}
			else if (videoMemory > limit[2])
			{
				shadows = true;
				nativeShadowMode = 2;
			}
		}
		else
			shadows = shadowMode != CRenderSettings::ShadowModeOff;
		if (shadows != RBX::shadowsEnabled)
			RBX::shadowsEnabled = shadows;
		if (RBX::shadowsEnabled)
			visualEngine->largeVertexBufferSetting = 0;
	}

	try
	{
		int antialiasing;
		switch (CRenderSettings::singleton().antialiasingMode)
		{
		case CRenderSettings::AntialiasingAuto:
			antialiasing = videoMemory >= 200000000 ? 0 : 2;
			if (Ogre::StringUtil::match(gfxcard, "*Radeon*", false) ||
			    Ogre::StringUtil::match(gfxcard, "*ALL-IN-WONDER*", false) ||
			    Ogre::StringUtil::match(gfxcard, "*Intel*", false))
				antialiasing = 2;
			break;
		case CRenderSettings::AntialiasingOn:
			antialiasing = 0;
			break;
		default:
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "Unknown antialiasing mode");
		case CRenderSettings::AntialiasingOff:
			antialiasing = 2;
			break;
		}
		visualEngine->initialize(mode_5c != CRenderSettings::Direct3D9, m_hWnd, rect.right - rect.left, rect.bottom - rect.top,
		    antialiasing, MainLogManager::getMainLogManger()->MakeLogFileName("gfx"));
	}
	catch (std::exception& e)
	{
		if (retries_60 == 0 && CRenderSettings::singleton().getLatchedGraphicsMode() == CRenderSettings::AutoGraphicsMode)
		{
			++retries_60;
			RBX::StandardOut::singleton()->print(
			    RBX::MESSAGE_WARNING, "Direct3D error: \"%s\". Trying OpenGL stable.", e.what());
			mode_5c = CRenderSettings::Direct3D11;
			createRenderer(width, height);
			return;
		}
		fn_0045b0d0();
		throw std::runtime_error("Graphics failed to initialize");
	}

	nativeShadowThrottle = CRenderSettings::singleton().frameRateManagerMode != CRenderSettings::FrameRateManagerOff;

	bool bevels;
	switch (CRenderSettings::singleton().bevelMode)
	{
	case CRenderSettings::BevelModeAuto:
		bevels = videoMemory >= 100000000 && !visualEngine->softwareVertexProcessing;
		break;
	case CRenderSettings::BevelModeOn:
		bevels = true;
		break;
	default:
		bevels = false;
		break;
	}
	fn_004d71a0(bevels);

	Ogre::Animation::setDefaultInterpolationMode(Ogre::Animation::IM_LINEAR);
	Ogre::Animation::setDefaultRotationInterpolationMode(Ogre::Animation::RIM_LINEAR);
	visualEngine->sceneManager->setAmbientLight(Ogre::ColourValue(0.5f, 0.5f, 0.5f, 1.0f));
	visualEngine->camera->setPosition(0, 50, 200);
	visualEngine->camera->lookAt(0, 50, 0);
}

// 0045aeb0
LRESULT CRobloxWnd::OnMessage4bb(WPARAM, LPARAM)
{
	SetFocus();
	return 0;
}

// 0045fd80
void CRobloxWnd::OnDestroy()
{
	swapBuffers();
	setDataModel(0);
	releaseRenderer();
	CWnd::OnDestroy();
}

// 0045bc80
void CRobloxWnd::render(bool render2d)
{
	renderDevice->pushState();
	try
	{
		RBX::DataModel::Lock lock(dataModelPtr);
		slot_b0->render(renderDevice.get());
		StopwatchScope scope(slot_b0->getRenderStats().render2D);
		dataModelPtr->renderPass3dAdorn(slot_b4.get());
		if (render2d)
		{
			renderDevice->push2D();
			dataModelPtr->renderPass2d(slot_b4.get(), this);
			renderDevice->pop2D();
		}
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
	}
	if (slot_78)
		slot_78->runViewValid(this);
	renderDevice->popState();
}

// 0045f7b0. INFERRED: the parameter is the CWorkspace document; the header keeps void*.
inline void RBX::ControllerService::setHardwareDevice(UserInputBase* device)
{
	hardwareDevice = device;
}

// 0045f7b0
void CRobloxWnd::setDataModel(void* document)
{
	IUnknown* unknown = static_cast<IUnknown*>(document);
	if (unknown != dataModel)
	{
		if (dataModelPtr)
		{
			RBX::DataModel::Lock lock(dataModelPtr);
			if (slot_64)
			{
				slot_64->setParent(NULL);
				slot_64.reset();
			}
			if (RBX::ControllerService* controller =
			        RBX::ServiceProvider::find<RBX::ControllerService>(dataModelPtr.get()))
				controller->setHardwareDevice(NULL);
			adorn->makeCurrent();
			slot_b0.reset();
			slot_78->removeRunView(this);
			userInput.reset();
			slot_78.reset();
		}
		dataModel = unknown;
		if (unknown)
			dataModelPtr = static_cast<CWorkspace*>(document)->getDataModel();
		else
			dataModelPtr.reset();
		if (dataModelPtr)
		{
			RBX::DataModel::Lock lock(dataModelPtr);
			if (!flag_9c)
				userInput.reset(new RBX::DxUserInput(this, dataModelPtr.get()));
			slot_78 = RBX::shared_from(RBX::ServiceProvider::create<RBX::RunService>(dataModelPtr.get()));
			CRenderSettings::singleton().checkProfile(false);
			if (mode_5c == 2)
				attachG3DAdorn();
			else
				attachRbxGfxAdorn();
			userInput->init(slot_b4.get());
			AdjustThrottle(0.0);
			applyPendingThrottle();
			RBX::ControllerService* controller = RBX::ServiceProvider::create<RBX::ControllerService>(dataModelPtr.get());
			controller->setHardwareDevice(userInput.get());
			RBX::Stats::StatsService* statsService =
			    RBX::ServiceProvider::create<RBX::Stats::StatsService>(dataModelPtr.get());
			slot_64 = RBX::Creatable<RBX::Instance>::create<RenderStatsItem>(&slot_b0->getRenderStats());
			slot_64->setName("Render");
			slot_64->setParent(statsService);
			static_cast<RBX::Stats::Item*>(slot_64.get())->createBoundChildItem(*source_98);
			slot_78->addRunView(this);
		}
	}
	if (m_hWnd)
		Invalidate();
}
