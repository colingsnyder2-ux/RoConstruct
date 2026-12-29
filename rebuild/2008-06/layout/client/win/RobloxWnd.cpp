// RobloxWnd.cpp
// Game render window: renderer setup, drawing, input forwarding and quality throttling.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include <atlsync.h>
#include "RobloxResource.h"
#include "CRenderSettings.h"
#include "util/Profiling.h"
#include "util/DxUserInput.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/RbxSceneManager.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSceneNode.h"
#include <OgreRenderWindow.h>
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew.h"
#include "RbxGraphics/AdornRbxGfx.h"
#include "LogManager.h"
#include "Network/CrashReporter.h"
#include "CWorkspace.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/UserController.h"
#include "CRobloxView.h"
#include "v8datamodel/Stats.h"
#include "RenderLib/RenderStats.h"

class CRobloxWnd::RenderStatsItem : public RBX::Stats::Item
{
	Item* aggregation;
	Item* textureMemory;
	Item* varMemory;
	Item* videoMemory;
	Item* majorChanges;
	Item* minorChanges;
	RenderStats* renderStats;
public:
	RenderStatsItem(RenderStats* renderStats);
protected:
	virtual void update();
};
#include <OgreAnimation.h>
#include <OgreStringConverter.h>
#include <G3D/Log.h>
#include "RenderLib/RenderSpecData.h"
#include <GLG3D/Win32Window.h>
#include <GLG3D/DXCaps.h>
#include "rbxview/ViewG3D.h"
#include "AppDraw/AdornG3D.h"
#include "Network/Players.h"
#include "v8datamodel/Workspace.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include "v8tree/ServiceFind.h"
#include "v8datamodel/PartInstance.h"

#include <algorithm>
#include "util/Rect.h"
#include "util/scopedassign.h"
#include "v8datamodel/ToolsPart.h"
#include "util/FileSystem.h"
#include <GLG3D/Texture.h>
#include <GLG3D/VARArea.h>
#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif
#include <XTToolkitPro.h>

// Inactive layout recovery. CRuntimeClass 0092ecc8 (writable: IMPLEMENT_SERIAL) gives size 0x1e0,
// schema 0x80000020, CreateObject 0042fd50 and base getter 0042eb20 (jmp 006a6ab0, the
// CXTPControlComboBox class getter). CreateObject calls operator new(0x1e0), then
// CXTPControlComboBox::CXTPControlComboBox(NULL) (006a7960) and stores vptrs 00810914 (+0) and
// 008108b4 (+0x20, CXTPAccessible per RTTI); the deleting destructor 0042fdb0 calls only
// CXTPControlComboBox::~CXTPControlComboBox (006a6ac0). sizeof(CXTPControlComboBox) is 0x1e0,
// so the class adds no data members and only overrides Compare (vtable slot 34).
class CPatchedControlComboBox : public CXTPControlComboBox {
    DECLARE_XTP_CONTROL(CPatchedControlComboBox)
protected:
    virtual BOOL Compare(CXTPControl* pOther);
public:
	CPatchedControlComboBox(void);
};
#include "CRobloxControlColorSelector.h"
#include "CSelectionTreeCtrl.h"

// Explorer pane view (docking pane 0xc2). CRuntimeClass 008107e0 = {"CWrapperView", 0x188, 0xffff,
// CreateObject 00430010, base getter -> CView}. Constructor 0042eb40: CView() (mfc90 #588),
// vptr 00810a9c, CSelectionTreeCtrl (00425c90, 0x130 bytes) at +0x58 = sizeof(CView).
// Implemented in the original CMainFrame translation unit (RUNTIME_CLASS is inlined there).
class CWrapperView : public CView {
    DECLARE_DYNCREATE(CWrapperView)
protected:
    CWrapperView();                 // 0042eb40
    virtual void OnDraw(CDC*);
public:
    virtual BOOL OnCmdMsg(UINT, int, void*, AFX_CMDHANDLERINFO*);    // 0042ebc0 (slot 5)
    virtual BOOL PreCreateWindow(CREATESTRUCT&);                     // 0042eb90 (slot 27)
protected:
    virtual BOOL OnWndMsg(UINT, WPARAM, LPARAM, LRESULT*);           // 0042ec10 (slot 71)
public:
    CSelectionTreeCtrl tree;        // +0x58
};
#include "COutputView.h"
#include "CWebToolbox.h"
#include "LoginRenewer.h"
#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif
// Original runtime class 008107c4; remaining virtual overrides unverified.
class MyXTPCommandBars : public CXTPCommandBars {
    DECLARE_DYNCREATE(MyXTPCommandBars)
protected:
    virtual CXTPToolBar* AddCustomBar(LPCTSTR, UINT, BOOL);
};
#include "v8datamodel/Accoutrement.h"
#include "DHTMLWindow.h"
#include "CRobloxApp.h"
#include "CRobloxReportSubViews.h"
#include "RBXImage.h"
#include <G3D/GImage.h>
#include "v8tree/Verb.h"
#include "v8datamodel/HistoryRecord.h"
#include "VersionInfo.h"
#include "util/standardout.h"
#include <direct.h>
#include <afxdisp.h>
#include <atlcom.h>
#include "util/Guid.h"
#include <G3D/debugAssert.h>
#include <boost/thread/tss.hpp>
#include "LogReports.h"
#include <boost/iostreams/copy.hpp>
#include "CRobloxDoc.h"
#include "script/ScriptContext.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "StandardVerbs.h"
#include "util/Log.h"
#include "CRobloxDHtmlDialog.h"
#include "util/LDrawParser.h"
#include "ActiveDocView.h"
#include "ActiveDocument.h"
#include "ApplicationBaseUrl.h"
#include "NativeCameraCommands.h"
#include "ClipboardVerbs.h"
#include "InsertDecal.h"
#include "InsertObject.h"
#include "CBrowserFrameWnd.h"
#include "CBrowserDoc.h"
BEGIN_MESSAGE_MAP(CRobloxWnd, CWnd)
ON_WM_CREATE()
ON_WM_DESTROY()
ON_WM_ERASEBKGND()

ON_WM_PAINT()
{WM_SIZE, 0, 0, 0, AfxSig_vwii,
    (AFX_PMSG)(AFX_PMSGW) static_cast<void (AFX_MSG_CALL CWnd::*)(UINT, int, int)>(&CRobloxWnd::OnSizeMessage)},
{WM_TIMER, 0, 0, 0, AfxSig_vw,
    (AFX_PMSG)(AFX_PMSGW) static_cast<void (AFX_MSG_CALL CWnd::*)(UINT_PTR)>(
        reinterpret_cast<void (AFX_MSG_CALL CRobloxWnd::*)(UINT_PTR)>(&CRobloxWnd::handle))},
ON_WM_SETFOCUS()
ON_WM_KILLFOCUS()
ON_MESSAGE(0x4bb, &CRobloxWnd::OnMessage4bb)
ON_WM_WINDOWPOSCHANGING()
ON_WM_CLOSE()
END_MESSAGE_MAP()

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

// Sends a synthetic Alt+PrintScreen with keyboard capture briefly released.
void CRobloxWnd::windowCommand()
{
	ATL::CComCritSecLock<DxCriticalSection> lock(userInput->mutex);
	bool acquired = userInput->keyboardAcquired;
	if (acquired)
		userInput->setKeyboardWanted(false);

	RbxKeyInput in[4];
	in[0].type = INPUT_KEYBOARD;
	in[0].vk = VK_MENU;
	in[0].scan = MapVirtualKeyA(VK_MENU, 0);
	in[0].flags = 0;
	in[0].time = 0;
	in[0].extra = 0;
	in[0].pad = 0;
	in[1].type = INPUT_KEYBOARD;
	in[1].vk = VK_SNAPSHOT;
	in[1].scan = MapVirtualKeyA(VK_PRINT, 0);
	in[1].flags = 0;
	in[1].time = 0;
	in[1].extra = 0;
	in[1].pad = 0;
	in[2].type = INPUT_KEYBOARD;
	in[2].vk = VK_SNAPSHOT;
	in[2].scan = MapVirtualKeyA(VK_PRINT, 0);
	in[2].flags = KEYEVENTF_KEYUP;
	in[2].time = 0;
	in[2].extra = 0;
	in[2].pad = 0;
	in[3].type = INPUT_KEYBOARD;
	in[3].vk = VK_MENU;
	in[3].scan = MapVirtualKeyA(VK_MENU, 0);
	in[3].flags = KEYEVENTF_KEYUP;
	in[3].time = 0;
	in[3].extra = 0;
	in[3].pad = 0;
	SendInput(4, (LPINPUT)in, sizeof(RbxKeyInput));

	if (acquired)
		userInput->setKeyboardWanted(true);
}

namespace RBX
{
	extern ContentProvider* guiContentProvider;
}

// Builds the game GUI once the renderer and data model are both available.
void CRobloxWnd::finishAttach()
{
	adorn->makeCurrent();
	RBX::ContentProvider* provider;
	if (dataModelPtr)
		provider = dataModelPtr->create<RBX::ContentProvider>();
	else
		provider = NULL;
	RBX::guiContentProvider = provider;
	dataModelPtr->buildGui(adornRbx.get());
	RBX::guiContentProvider = NULL;
}

// WM_SIZE: sane sizes only (1..0x2000), CWnd::OnSize through Default, then the mode-specific resize.
void CRobloxWnd::OnSizeMessage(UINT type, int cx, int cy)
{
	if (cx > 0 && cy > 0 && cx <= 0x2000 && cy <= 0x2000)
	{
		Default();
		if (graphicsMode == CRenderSettings::OpenGLStable)
			resizeG3D(type, cx, cy);
		else
			OnSize(type, cx, cy);
	}
}

// Resizes the G3D render device, with special handling for the Radeon 7500.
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
			// INFERRED: a failure to recreate is swallowed.
			createRenderer(width,
			    height);
			adorn->makeCurrent();
		}
		catch (...)
		{
		}
	}
	else
	{
		renderDevice->notifyResize(width, height);
		G3D::RenderDevice* dev = renderDevice.get();
		G3D::Rect2D r = G3D::Rect2D::xywh(0.0f, 0.0f, static_cast<float>(dev->width()), static_cast<float>(dev->height()));
		renderDevice->setViewport(r);
	}
	forceSwap = true;
}

extern bool nativeShadowThrottle;

namespace RBX
{
	namespace ViewNew
	{
		void setUseBevels(bool value);
		bool getUseBevels();
	}
}

// Returns a named render metric, or "" for unknown names.
std::string CRobloxWnd::getMetric(const std::string& name) const
{
	if (name == "graphicsMode")
	{
		return RBX::Reflection::EnumDesc<CRenderSettings::GraphicsMode>::singleton().convertToString(
		    reinterpret_cast<const CRenderSettings::GraphicsMode&>(graphicsMode));
	}
	else if (name == "FRM")
	{
		if (!visualEngine)
			return "N/A";
		if (!nativeShadowThrottle)
			return "Off";
		if (visualEngine->getFrameHistory().getCount() < 30)
			return "Pending";

		std::string unused1, unused2, unused3; // INFERRED: three strings are built and destroyed here
		const Ogre::FrameHistory::Frame& frame = *visualEngine->getFrameHistory().get(0);
		int potential = static_cast<int>(frame.values[0]);
		int visible = static_cast<int>(frame.values[1]);
		int percent =
		    potential > 0 ? static_cast<int>((1.0f - static_cast<float>(visible) / static_cast<float>(potential)) * 100.0f) : 0;

		int subEntities = 0;
		Ogre::SceneNode* root = visualEngine->getSceneManager()->getRootSceneNode();
		for (int i = 0; i < root->numChildren(); ++i)
		{
			if (Ogre::RbxSceneNode* node = dynamic_cast<Ogre::RbxSceneNode*>(root->getChild(i)))
			{
				Ogre::RbxEntity* entity = dynamic_cast<Ogre::RbxEntity*>(node->getAttachedObject(0));
				subEntities += entity->getNumSubEntities();
			}
		}

		char buffer[128];
		sprintf(buffer, "On  %2d%% r=%d v=%d w=%d", percent, visible, potential, subEntities);
		return buffer;
	}
	else if (name == "Shadows")
	{
		if (!visualEngine)
			return "?";
		if (!RBX::shadowsEnabled)
			return "Off";
		return "On  #casters=" + Ogre::StringConverter::toString(
		                             static_cast<Ogre::RbxSceneManager*>(visualEngine->getSceneManager())->getNumShadowCasters());
	}
	else if (name == "antiAliasing")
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
	else if (name == "bevels")
	{
		if (!visualEngine)
			return "N/A";
		return RBX::ViewNew::getUseBevels() ? "On" : "Off";
	}
	else if (name == "videoMemory")
	{
		int memory = Ogre::getVideoMemory();
		return RBX::StringConverter<int>::convertToString(memory);
	}
	else if (name == "GfxTime")
	{
		if (!visualEngine)
			return "?";
		float ms;
		if (nativeShadowThrottle)
		{
			if (!visualEngine->getFrameHistory().getCount())
				return "??";
			ms = visualEngine->getFrameHistory().get(0)->time;
		}
		else
		{
			ms = static_cast<float>(viewBase->getRenderStats().cpuRenderTotal.elapsedTime()) * 1000.0f;
		}
		float fps = ms >= 1.0f ? 1000.0f / ms : 1000.0f;
		char buffer[256];
		sprintf(buffer, "%.1fms (%.1ffps)", ms, fps);
		return buffer;
	}
	else if (name == "Particles")
	{
		if (!visualEngine)
			return "N/A";
		RBX::AdornRbxGfx* ogreAdorn = dynamic_cast<RBX::AdornRbxGfx*>(adornRbx.get());
		if (!ogreAdorn)
			return "N/A";
		return Ogre::StringConverter::toString(ogreAdorn->getParticleCount());
	}
	return "";
}

namespace
{
	// scope guard that restores the re-entrancy flag
	struct FlagGuard
	{
		unsigned char* p;
		unsigned char saved;

		explicit FlagGuard(unsigned char* f) : p(f), saved(*f)
		{
			*f = true;
		}

		~FlagGuard()
		{
			*p = saved;
		}
	};
}

// Draws one frame, guarding against reentry.
void CRobloxWnd::draw(bool arg)
{
	if (drawing)
		return;
	FlagGuard guard(&drawing);

	if (!dataModelPtr.get())
	{
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}
	else if (!viewBase.get())
	{
		if (runService.get())
			runService->runViewValid(static_cast<RBX::IRunView*>(this));
	}
	else
	{
		RBX::guiContentProvider = dataModelPtr->create<RBX::ContentProvider>();
		if (graphicsMode == CRenderSettings::OpenGLStable)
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
		extern bool g3dVarDirty;

		inline void Mesh::flushVAR()
		{
			makeVAR();
			g3dVarDirty = true;
		}
	}
}

// Paints the 3D view, creating the renderer first if needed.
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
			::DrawTextA(dc.m_hDC, "Roblox can't run with your graphics driver", -1, &rc, DT_END_ELLIPSIS);
		}
		else
		{
			RBX::Profiling::Mark mark(*renderProfiler, true);
			swapBuffers();
			renderDevice->beginFrame();
			draw(true);
			drawn = true;
			renderDevice->endFrame();
			swapPending = true;
			if (forceSwap || !prop_delaySwapBuffer.getValue(&CRenderSettings::singleton()) || !dataModelPtr->isRunState())
			{
				swapBuffers();
				forceSwap = false;
			}
			if (meshFlushPending)
			{
				meshFlushPending = false;
				RBX::RenderBase::Mesh::flushVAR();
			}
		}
	}
	return drawn;
}

static bool parentInvalidated = false;

// Redraws, or invalidates the top window first after a partial paint request.
bool CRobloxWnd::repaintIfResized()
{
	if (!parentInvalidated)
	{
		bool needInvalidate = false;
		{
			CPaintDC dc(this);
			RECT rc = dc.m_ps.rcPaint;
			if (rc.right != 0 || rc.left != 0 || rc.top != 0 || rc.bottom != 0)
			{
				if ((rc.right - rc.left + 1) < static_cast<int>(visualEngine->renderTarget->getWidth()) ||
				    (rc.bottom - rc.top + 1) < static_cast<int>(visualEngine->renderTarget->getHeight()))
				{
					visualEngine->renderTarget->getWidth();
					visualEngine->renderTarget->getHeight();
					needInvalidate = true;
				}
			}
		}
		if (needInvalidate)
		{
			CWnd* top = this;
			while (top->GetParent())
				top = top->GetParent();
			::InvalidateRgn(top->m_hWnd, NULL, FALSE);
			parentInvalidated = true;
			return false;
		}
	}
	else
	{
		parentInvalidated = false;
	}
	draw(true);
	return true;
}

// Paints the window and marks the view valid if nothing was drawn.
void CRobloxWnd::OnPaint()
{
	bool handled;
	if (graphicsMode == CRenderSettings::OpenGLStable)
		handled = tryPaint();
	else
		handled = repaintIfResized();

	if (!handled && runService.get())
		runService->runViewValid(static_cast<RBX::IRunView*>(this));
}

// Times its enclosing block with a stopwatch.
class StopwatchScope
{
	G3D::Stopwatch* watch;

public:
	explicit StopwatchScope(G3D::Stopwatch& watch) : watch(&watch)
	{
		watch.tick();
	}

	~StopwatchScope()
	{
		watch->tock();
	}
};

// Tells Ogre the window moved or resized and updates the camera.
void CRobloxWnd::OnSize(UINT, int, int)
{
	if (visualEngine)
	{
		RECT rect;
		::GetClientRect(m_hWnd, &rect);
		Ogre::Camera* camera = visualEngine->camera;
		Ogre::RenderTarget* target = visualEngine->renderTarget;
		static_cast<Ogre::RenderWindow*>(target)->windowMovedOrResized();
		if (rect.bottom - rect.top && camera)
			camera->setAspectRatio(static_cast<float>(target->getWidth()) / static_cast<float>(target->getHeight()));
		camera->yaw(Ogre::Radian(0.0f));
	}
}

// Registers the window class with its own device context and a minimum size.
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

// Turns on keyboard capture when the view gains focus.
void CRobloxWnd::OnSetFocus(CWnd* oldWnd)
{
	CWnd::OnSetFocus(oldWnd);
	if (userInput.get())
		userInput->setKeyboardWanted(true);
}

// Handles timer codes for buffer swap with throttling, and mouse updates.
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

// Presents the back buffer if a frame is pending.
void CRobloxWnd::swapBuffers()
{
	if (swapPending)
	{
		StopwatchScope scope(viewBase->getRenderStats().swapBuffer);
		adorn->swapGLBuffers();
		swapPending = false;
	}
}

// Releases the render device and adorn objects.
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

// Records the render thread and creates the renderer.
int CRobloxWnd::OnCreate(LPCREATESTRUCT cs)
{
	if (CWnd::OnCreate(cs) == -1)
		return -1;
	renderThreadId = reinterpret_cast<void*>(::GetCurrentThreadId());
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

// Shuts down whichever renderer is in use.
void CRobloxWnd::releaseRenderer()
{
	if (graphicsMode == CRenderSettings::OpenGLStable)
	{
		shutdownGraphics();
		return;
	}
	if (visualEngine)
	{
		adornRbx.reset();
		delete visualEngine;
	}
}

// Forwards keyboard and mouse messages to the input handler.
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
		case WM_MOUSEMOVE:
		case WM_MOUSEWHEEL:
			*pResult = 0;
			handled = true;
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

namespace RBX
{
	extern int renderMode;
}

// INFERRED: a detail factor, lowered on cards with little video memory.
extern "C" float g_textureDetailFactor = 1.0f;

// Creates the G3D or Ogre renderer and lowers a detail factor on low video memory.
void CRobloxWnd::createRenderer(int width, int height)
{
	if (graphicsMode == CRenderSettings::OpenGLStable)
		initG3DRenderer(width, height);
	else
		initRbxGfxRenderer(width, height);
	RBX::renderMode = (graphicsMode == CRenderSettings::OpenGLStable);
	if (static_cast<int>(Ogre::getVideoMemory()) < 0x1ab3f00)
		g_textureDetailFactor = 0.5f;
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

// Releases the keyboard and presents when focus is lost.
void CRobloxWnd::OnKillFocus(CWnd* newWnd)
{
	if (userInput.get())
		userInput->setKeyboardWanted(false);
	swapBuffers();
	CWnd::OnKillFocus(newWnd);
}

// Suppresses background erase unless enabled.
BOOL CRobloxWnd::OnEraseBkgnd(CDC* pDC)
{
	if (eraseBackground)
		return CWnd::OnEraseBkgnd(pDC);
	return TRUE;
}

void CRobloxWnd::setActive(bool) {}

IMPLEMENT_DYNAMIC(CRobloxWnd, CWnd)

// Initializes renderer state and the latched graphics mode.
CRobloxWnd::CRobloxWnd(int arg)
    : meshFlushPending(true),
      wantAlpha(static_cast<unsigned char>(arg)),
      drawing(0),
      swapPending(0),
      forceSwap(1),
      pendingThrottle(666.0),
      renderProfiler(new RBX::Profiling::CodeProfiler("Render")),
      noUserInput(false),
      renderThreadId(0),
      adorn(0),
      eraseBackground(false),
      visualEngine(0)
{
	rendererRetries = 0;
	graphicsMode = CRenderSettings::singleton().getLatchedGraphicsMode();
	if (graphicsMode == CRenderSettings::AutoGraphicsMode)
		graphicsMode = CRenderSettings::Direct3DExperimental;
}

ATL::CCriticalSection throttleCriticalSection;

// Sets the pending throttle value under a lock.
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

// Takes the main window out of fullscreen after a graphics failure.
// INFERRED: the byte at +0xf8 of the main window is its fullscreen flag.
void closeAfterGraphicsFailure()
{
	CWnd* wnd = AfxGetApp()->m_pMainWnd;
	if (reinterpret_cast<unsigned char*>(wnd)[0xf8] != 0)
		::PostMessageA(wnd->m_hWnd, WM_COMMAND, ID_VIEW_FULLSCREEN, 0);
}

// Creates and initializes the G3D render device for the given window.
void CRobloxWnd::createRenderDevice(G3D::GWindow* window)
{
	adorn = window;
	window->makeCurrent();
	if (G3D::GLCaps::renderer() == "GDI Generic")
	{
		throw std::runtime_error(
		    "This computer does not have correctly installed graphics drivers and is using the default Microsoft OpenGL implementation. Most graphics capabilities are disabled. To correct this problem, download and install the latest drivers for the graphics card.");
	}
	renderDevice.reset(new G3D::RenderDevice());
	if (!renderDevice->init(adorn, G3D::Log::common()))
	{
		renderDevice.reset();
		throw std::runtime_error("renderDevice->init failed");
	}
	RBX::Render::SpecData::glLoaded = true;
	renderDevice->setSwapBuffersAutomatically(false);
	if (wantAlpha)
		renderDevice->enableAlphaWrite();
	if (glGetError() != 0)
	{
		throw std::runtime_error("GL error creating RenderDevice");
	}
}

// Creates the G3D window, render device and view for this window.
void CRobloxWnd::initG3DRenderer(int width, int height)
{
	G3D::GWindow::Settings settings;
	settings.width = width;
	settings.height = height;
	settings.depthBits = 24;
	settings.alphaBits = wantAlpha ? 8 : 0;
	settings.stencilBits = 8;
	settings.rgbBits = 8;
	settings.fsaaSamples = CRenderSettings::aaSamples;

	CClientDC dc(this);
	RECT rc;
	::GetClientRect(m_hWnd, &rc);
	G3D::Win32Window* window;
	try
	{
		window = G3D::Win32Window::create(settings, dc.m_hDC);
	}
	catch (std::exception&)
	{
		if (CRenderSettings::singleton().getLatchedGraphicsMode() == CRenderSettings::AutoGraphicsMode)
		{
			CRenderSettings::singleton().setGraphicsMode((CRenderSettings::GraphicsMode)3);
			RBX::GlobalSettings::singleton()->saveState();
			AfxMessageBox(
			    "There has been an error in graphics initialization. ROBLOX has made changes to your setting which will take effect after you restart. Please restart ROBLOX and try again.",
			    MB_ICONEXCLAMATION, 0);
			AfxPostQuitMessage(0);
			closeAfterGraphicsFailure();
			throw;
		}
		closeAfterGraphicsFailure();
		std::string message("Graphics failed to initialize");
		throw std::runtime_error(message);
	}
	try
	{
		createRenderDevice(window);
	}
	catch (std::exception& e)
	{
		if (rendererRetries == 0 &&
		    CRenderSettings::singleton().getLatchedGraphicsMode() == CRenderSettings::AutoGraphicsMode)
		{
			++rendererRetries;
			RBX::StandardOut::singleton()->print(
			    RBX::MESSAGE_WARNING, "OpenGL-G3D failed: \"%s\". Trying RbxGfx.", e.what());
			graphicsMode = CRenderSettings::Direct3DExperimental;
			initRbxGfxRenderer(width, height);
		}
		else
		{
			closeAfterGraphicsFailure();
			std::string message("Graphics failed to initialize");
			throw std::runtime_error(message);
		}
	}
}

namespace RBX
{
	ContentProvider* guiContentProvider = NULL;
}

// Returns the path of a Windows special folder.
std::string getFolderPath(int csidl)
{
	std::string result;
	LPITEMIDLIST pidl;
	char path[MAX_PATH];
	if (SUCCEEDED(SHGetSpecialFolderLocation(0, csidl, &pidl)) && SHGetPathFromIDListA(pidl, path))
		result = path;
	return result;
}

// Adds the render statistics entries to the stats tree.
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

// Updates the on-screen render stats about chunk aggregation.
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

extern int nativeShadowMode;

// Creates the RbxGfx renderer and view for this window.
void CRobloxWnd::initRbxGfxRenderer(int width, int height)
{
	G3D::GWindow::Settings settings;
	settings.width = width;
	settings.height = height;
	settings.stencilBits = 8;
	settings.rgbBits = 8;
	settings.depthBits = 24;
	settings.alphaBits = wantAlpha ? 8 : 0;
	settings.fsaaSamples = CRenderSettings::aaSamples;

	CClientDC dc(this);
	CRect rect;
	GetClientRect(&rect);

	int videoMemory = Ogre::getVideoMemory();
	visualEngine = new Ogre::VisualEngine();
	std::string gfxcard = RBX::DebugSettings::singleton().gfxcard();

	// Video memory limits of the three shadow levels, per card vendor.
	CRenderSettings::ShadowMode shadowMode = CRenderSettings::singleton().shadowMode;
	bool shadows = false;
	int limits[3] = {100000000, 200000000, 400000000};
	int limitsATI[3] = {200000000, 400000000, 800000000};
	int limitsIntel[3] = {200000000, 800000000, 1600000000};
	int* limit = limits;
	if (Ogre::StringUtil::match(gfxcard, "*XPRESS*", false) ||
	    Ogre::StringUtil::match(gfxcard, "*Radeon*", false) ||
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
	{
		Ogre::VisualEngine* engine = visualEngine;
		engine->largeVertexBufferSetting = 0;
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
		visualEngine->initialize(graphicsMode != CRenderSettings::Direct3DExperimental, m_hWnd, rect.Width(), rect.Height(),
		    antialiasing, MainLogManager::getMainLogManger()->MakeLogFileName("gfx"));
	}
	catch (std::exception& e)
	{
		if (rendererRetries == 0 &&
		    CRenderSettings::singleton().getLatchedGraphicsMode() == CRenderSettings::AutoGraphicsMode)
		{
			++rendererRetries;
			RBX::StandardOut::singleton()->print(
			    RBX::MESSAGE_WARNING, "Direct3D error: \"%s\". Trying OpenGL stable.", e.what());
			graphicsMode = CRenderSettings::OpenGLStable;
			createRenderer(width, height);
			return;
		}
		closeAfterGraphicsFailure();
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
	RBX::ViewNew::setUseBevels(bevels);

	Ogre::Animation::setDefaultInterpolationMode(Ogre::Animation::IM_LINEAR);
	Ogre::Animation::setDefaultRotationInterpolationMode(Ogre::Animation::RIM_LINEAR);
	Ogre::SceneManager* sceneManager = visualEngine->getSceneManager();
	sceneManager->setAmbientLight(Ogre::ColourValue(0.5f, 0.5f, 0.5f, 1.0f));
	visualEngine->camera->setPosition(0, 50, 200);
	visualEngine->camera->lookAt(0, 50, 0);
}

LRESULT CRobloxWnd::OnMessage4bb(WPARAM, LPARAM)
{
	SetFocus();
	return 0;
}

// Detaches the data model and releases the renderer as the window is destroyed.
void CRobloxWnd::OnDestroy()
{
	swapBuffers();
	setDataModel(0);
	releaseRenderer();
	CWnd::OnDestroy();
}

// Renders one frame of the 3D scene and overlays under the data model lock.
void CRobloxWnd::render(bool render2d)
{
	renderDevice->pushState();
	try
	{
		RBX::DataModel::Lock lock(dataModelPtr);
		viewBase->render(renderDevice.get());
		StopwatchScope scope(viewBase->getRenderStats().render2D);
		dataModelPtr->renderPass3dAdorn(adornRbx.get());
		if (render2d)
		{
			renderDevice->push2D();
			dataModelPtr->renderPass2d(adornRbx.get(), this);
			renderDevice->pop2D();
		}
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e);
	}
	if (runService)
		runService->runViewValid(this);
	renderDevice->popState();
}

inline void RBX::ControllerService::setHardwareDevice(UserInputBase* device)
{
	hardwareDevice = device;
}

// Detaches the old data model and hooks the renderer and input up to the new one.
void CRobloxWnd::setDataModel(void* document)
{
	IUnknown* unknown = static_cast<IUnknown*>(document);
	if (unknown != dataModel)
	{
		if (dataModelPtr)
		{
			RBX::DataModel::Lock lock(dataModelPtr);
			if (renderStatsItem)
			{
				renderStatsItem->setParent(NULL);
				renderStatsItem.reset();
			}
			if (RBX::ControllerService* controller =
			        RBX::ServiceProvider::find<RBX::ControllerService>(dataModelPtr.get()))
				controller->setHardwareDevice(NULL);
			adorn->makeCurrent();
			viewBase.reset();
			runService->removeRunView(this);
			userInput.reset();
			runService.reset();
		}
		dataModel = unknown;
		if (unknown)
			dataModelPtr = static_cast<CWorkspace*>(document)->getDataModel();
		else
			dataModelPtr.reset();
		if (dataModelPtr)
		{
			RBX::DataModel::Lock lock(dataModelPtr);
			if (!noUserInput)
				userInput.reset(new RBX::DxUserInput(this, dataModelPtr.get()));
			runService = RBX::shared_from(RBX::ServiceProvider::create<RBX::RunService>(dataModelPtr.get()));
			CRenderSettings::singleton().checkProfile(false);
			if (graphicsMode == CRenderSettings::OpenGLStable)
				attachG3DAdorn();
			else
				attachRbxGfxAdorn();
			userInput->init(adornRbx.get());
			AdjustThrottle(0.0);
			applyPendingThrottle();
			RBX::ControllerService* controller =
			    RBX::ServiceProvider::create<RBX::ControllerService>(dataModelPtr.get());
			controller->setHardwareDevice(userInput.get());
			RBX::Stats::StatsService* statsService =
			    RBX::ServiceProvider::create<RBX::Stats::StatsService>(dataModelPtr.get());
			renderStatsItem = RBX::Creatable<RBX::Instance>::create<RenderStatsItem>(&viewBase->getRenderStats());
			renderStatsItem->setName("Render");
			renderStatsItem->setParent(statsService);
			static_cast<RBX::Stats::Item*>(renderStatsItem.get())->createBoundChildItem(*renderProfiler);
			runService->addRunView(this);
		}
	}
	if (m_hWnd)
		Invalidate();
}

// Creates the Ogre view and adornment renderer.
void CRobloxWnd::attachRbxGfxAdorn()
{
	RBX::ViewBase* view = new RBX::ViewNew::ViewRbxGfx(dataModelPtr);
	viewBase.reset(view);

	RBX::AdornRbxGfx* adorn = new RBX::AdornRbxGfx(visualEngine);
	adornRbx.reset(adorn);
}

// Creates the G3D view and adornment renderer.
void CRobloxWnd::attachG3DAdorn()
{
	RBX::ViewBase* view = new RBX::ViewNew::ViewG3D(dataModelPtr);
	viewBase.reset(view);

	RBX::Adorn* adorn = new RBX::AdornG3D(renderDevice.get());
	adornRbx.reset(adorn);
}

namespace RBX
{
	void setCharacterRenderImportance(Instance*);
}

// Renders a frame with the Ogre path and saves a screenshot on Ctrl+G.
void CRobloxWnd::doRender(bool)
{
	if (CRenderSettings::singleton().getShadowMode() == CRenderSettings::ShadowModeOff)
		RBX::shadowsEnabled = false;

	Ogre::Timer timer;
	float ms;
	{
		StopwatchScope scope(viewBase->getRenderStats().cpuRenderTotal);
		timer.reset();
		RBX::DataModel::Lock lock(dataModelPtr);
		RBX::ModelInstance* character = RBX::Network::Players::findLocalCharacter(dataModelPtr.get());
		if (!character)
		{
			nativeShadowThrottle = false;
		}
		else
		{
			nativeShadowThrottle =
			    CRenderSettings::singleton().frameRateManagerMode != CRenderSettings::FrameRateManagerOff;
			character->for_eachChild(RBX::setCharacterRenderImportance);
		}

		dataModelPtr->renderPass2d(adornRbx.get(), this);
		dataModelPtr->renderPass3dAdorn(adornRbx.get());
		adornRbx->prepareRenderPass();
		viewBase->render(reinterpret_cast<G3D::RenderDevice*>(visualEngine));
		adornRbx->finishRenderPass();
		ms = static_cast<float>(timer.getMilliseconds());
	}

	if (nativeShadowThrottle && visualEngine->getFrameHistory().getCount())
		visualEngine->getFrameHistory().get(0)->time = ms;

	StopwatchScope scope2(viewBase->getRenderStats().render2D);
	if (runService.get())
		runService->runViewValid(this);

	if (dataModelPtr.get())
	{
		RBX::ControllerService* controller = dataModelPtr->find<RBX::ControllerService>();
		if (controller)
		{
			RBX::UserInputBase* input = controller->getHardwareDevice();
			if (input && input->keyDown(SDLK_g) && input->ctrlKeyDown() && visualEngine)
			{
				std::string path = getFolderPath(0) + "\\Roblox.jpg";
				visualEngine->renderTarget->writeContentsToFile(path);
			}
		}
	}
}

// Raises or lowers shading quality and mesh detail from the throttle value.
void CRobloxWnd::applyPendingThrottle()
{
	throttleCriticalSection.Enter();
	if (pendingThrottle == 666.0)
	{
		throttleCriticalSection.Leave();
		return;
	}
	double throttle = pendingThrottle;
	pendingThrottle = 666.0;
	throttleCriticalSection.Leave();

	if (viewBase.get() == NULL || dataModelPtr == NULL)
		return;

	RBX::DataModel::Lock lock(dataModelPtr);
	float shadingQuality = viewBase->getShadingQuality();
	float meshDetail = viewBase->getMeshDetail();
	if (throttle < -0.01)
	{
		shadingQuality *= 0.8f;
		meshDetail *= 0.8f;
	}
	else if (throttle > 0.002)
	{
		shadingQuality = shadingQuality * 1.05f + 1.0f;
		meshDetail = meshDetail * 1.05f + 1.0f;
	}
	shadingQuality = std::min(shadingQuality, CRenderSettings::singleton().getMaxShadingQuality());
	shadingQuality = std::max(shadingQuality, CRenderSettings::singleton().getMinShadingQuality());
	meshDetail = std::min(meshDetail, CRenderSettings::singleton().getMaxMeshDetail());
	meshDetail = std::max(meshDetail, CRenderSettings::singleton().getMinMeshDetail());

	if (dataModelPtr->getWorkspace() && dataModelPtr->getWorkspace()->getCamera())
	{
		const G3D::CoordinateFrame& cameraFrame = dataModelPtr->getWorkspace()->getCamera()->getCameraCoordinateFrame();
		float distance =
		    (cameraFrame.translation - dataModelPtr->getWorkspace()->getCamera()->getCameraFocus().translation)
		        .length();
		if ((graphicsMode == CRenderSettings::OpenGLExperimental || graphicsMode == CRenderSettings::Direct3DExperimental) && Ogre::sRoot && Ogre::sRoot->getRenderSystem() &&
		    !Ogre::sRoot->getRenderSystem()->getCapabilities()->hasCapability(Ogre::RSC_VERTEX_PROGRAM))
			RBX::shadowsEnabled = false;
		viewBase->updateSettings(shadingQuality, meshDetail, RBX::shadowsEnabled, distance);
	}
}

namespace RBX
{
	// Sets full render importance on every part under the instance.
	void setCharacterRenderImportance(Instance* instance)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(instance))
			part->setRenderImportance(1.0f);
		else if (ModelInstance* model = dynamic_cast<ModelInstance*>(instance))
			model->for_eachChild(&setCharacterRenderImportance);
	}
}

// INFERRED: a file of its own, name included: applyMouseDelta compiles correctly only when
// the wrap helpers are defined elsewhere.

// Free cursor mode: accumulates movement and reports no wrap delta.
void wrapMouseFree(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last)
{
	const G3D::Vector2& zero = G3D::Vector2::zero();
	output.x = zero.x;
	output.y = zero.y;
	last.x = input.x + last.x;
	last.y = input.y + last.y;
}

void wrapMouseCenter(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last)
{
	output.x += input.x;
	output.y += input.y;
}

// Converts one mouse axis reading into a 2D delta.
G3D::Vector2 mouseDataToDelta(const DxDeviceObjectData& data)
{
	G3D::Vector2 result(0.0f, 0.0f);
	float value = (float)static_cast<int>(data.dwData);
	if (data.dwOfs == 0) // DIMOFS_X
		result.x = value;
	else
		result.y = value;
	return result;
}

// Translates a DirectInput scan code to an SDL key.
// INFERRED: name from the body
SDLKey dikToSDLKey(int key)
{
	static bool initialized = false;
	static SDLKey table[256];
	if (!initialized)
	{
		for (int i = 0; i < 256; ++i)
			table[i] = (SDLKey)0;
		table[1] = SDLK_ESCAPE;
		table[2] = SDLK_1;
		table[3] = SDLK_2;
		table[4] = SDLK_3;
		table[5] = SDLK_4;
		table[6] = SDLK_5;
		table[7] = SDLK_6;
		table[8] = SDLK_7;
		table[9] = SDLK_8;
		table[10] = SDLK_9;
		table[11] = SDLK_0;
		table[12] = SDLK_MINUS;
		table[13] = SDLK_EQUALS;
		table[14] = SDLK_BACKSPACE;
		table[15] = SDLK_TAB;
		table[16] = SDLK_q;
		table[17] = SDLK_w;
		table[18] = SDLK_e;
		table[19] = SDLK_r;
		table[20] = SDLK_t;
		table[21] = SDLK_y;
		table[22] = SDLK_u;
		table[23] = SDLK_i;
		table[24] = SDLK_o;
		table[25] = SDLK_p;
		table[26] = SDLK_LEFTBRACKET;
		table[27] = SDLK_RIGHTBRACKET;
		table[28] = SDLK_RETURN;
		table[29] = SDLK_LCTRL;
		table[30] = SDLK_a;
		table[31] = SDLK_s;
		table[32] = SDLK_d;
		table[33] = SDLK_f;
		table[34] = SDLK_g;
		table[35] = SDLK_h;
		table[36] = SDLK_j;
		table[37] = SDLK_k;
		table[38] = SDLK_l;
		table[39] = SDLK_SEMICOLON;
		table[40] = SDLK_QUOTE;
		table[41] = SDLK_BACKQUOTE;
		table[42] = SDLK_LSHIFT;
		table[43] = SDLK_BACKSLASH;
		table[86] = SDLK_BACKSLASH;
		table[44] = SDLK_z;
		table[45] = SDLK_x;
		table[46] = SDLK_c;
		table[47] = SDLK_v;
		table[48] = SDLK_b;
		table[49] = SDLK_n;
		table[50] = SDLK_m;
		table[51] = SDLK_COMMA;
		table[52] = SDLK_PERIOD;
		table[53] = SDLK_SLASH;
		table[54] = SDLK_RSHIFT;
		table[55] = SDLK_KP_MULTIPLY;
		table[56] = SDLK_LALT;
		table[57] = SDLK_SPACE;
		table[58] = SDLK_CAPSLOCK;
		table[59] = SDLK_F1;
		table[60] = SDLK_F2;
		table[61] = SDLK_F3;
		table[62] = SDLK_F4;
		table[63] = SDLK_F5;
		table[64] = SDLK_F6;
		table[65] = SDLK_F7;
		table[66] = SDLK_F8;
		table[67] = SDLK_F9;
		table[68] = SDLK_F10;
		table[69] = SDLK_NUMLOCK;
		table[70] = SDLK_SCROLLOCK;
		table[71] = SDLK_KP7;
		table[72] = SDLK_KP8;
		table[73] = SDLK_KP9;
		table[74] = SDLK_KP_MINUS;
		table[75] = SDLK_KP4;
		table[76] = SDLK_KP5;
		table[77] = SDLK_KP6;
		table[78] = SDLK_KP_PLUS;
		table[79] = SDLK_KP1;
		table[80] = SDLK_KP2;
		table[81] = SDLK_KP3;
		table[82] = SDLK_KP0;
		table[83] = SDLK_KP_PERIOD;
		table[87] = SDLK_F11;
		table[88] = SDLK_F12;
		table[100] = SDLK_F13;
		table[101] = SDLK_F14;
		table[102] = SDLK_F15;
		table[141] = SDLK_KP_EQUALS;
		table[156] = SDLK_KP_ENTER;
		table[157] = SDLK_RCTRL;
		table[181] = SDLK_KP_DIVIDE;
		table[183] = SDLK_SYSREQ;
		table[184] = SDLK_RALT;
		table[197] = SDLK_PAUSE;
		table[199] = SDLK_HOME;
		table[200] = SDLK_UP;
		table[201] = SDLK_PAGEUP;
		table[203] = SDLK_LEFT;
		table[205] = SDLK_RIGHT;
		table[207] = SDLK_END;
		table[208] = SDLK_DOWN;
		table[209] = SDLK_PAGEDOWN;
		table[210] = SDLK_INSERT;
		table[211] = SDLK_DELETE;
		table[219] = SDLK_LMETA;
		table[220] = SDLK_RMETA;
		table[221] = SDLK_MENU;
		initialized = true;
	}
	return table[key];
}

// Translates an SDL key to a DirectInput scan code.
// INFERRED: name from the body
int sdlKeyToDIK(SDLKey key)
{
	static int table[SDLK_LAST];
	static bool initialized;
	if (!initialized)
	{
		for (int i = 0; i < SDLK_LAST; ++i)
			table[i] = 0;
		table[SDLK_ESCAPE] = 0x01;
		table[SDLK_1] = 0x02;
		table[SDLK_2] = 0x03;
		table[SDLK_3] = 0x04;
		table[SDLK_4] = 0x05;
		table[SDLK_5] = 0x06;
		table[SDLK_6] = 0x07;
		table[SDLK_7] = 0x08;
		table[SDLK_8] = 0x09;
		table[SDLK_9] = 0x0a;
		table[SDLK_0] = 0x0b;
		table[SDLK_MINUS] = 0x0c;
		table[SDLK_EQUALS] = 0x0d;
		table[SDLK_BACKSPACE] = 0x0e;
		table[SDLK_TAB] = 0x0f;
		table[SDLK_q] = 0x10;
		table[SDLK_w] = 0x11;
		table[SDLK_e] = 0x12;
		table[SDLK_r] = 0x13;
		table[SDLK_t] = 0x14;
		table[SDLK_y] = 0x15;
		table[SDLK_u] = 0x16;
		table[SDLK_i] = 0x17;
		table[SDLK_o] = 0x18;
		table[SDLK_p] = 0x19;
		table[SDLK_LEFTBRACKET] = 0x1a;
		table[SDLK_RIGHTBRACKET] = 0x1b;
		table[SDLK_RETURN] = 0x1c;
		table[SDLK_LCTRL] = 0x1d;
		table[SDLK_a] = 0x1e;
		table[SDLK_s] = 0x1f;
		table[SDLK_d] = 0x20;
		table[SDLK_f] = 0x21;
		table[SDLK_g] = 0x22;
		table[SDLK_h] = 0x23;
		table[SDLK_j] = 0x24;
		table[SDLK_k] = 0x25;
		table[SDLK_l] = 0x26;
		table[SDLK_SEMICOLON] = 0x27;
		table[SDLK_QUOTE] = 0x28;
		table[SDLK_BACKQUOTE] = 0x29;
		table[SDLK_LSHIFT] = 0x2a;
		table[SDLK_BACKSLASH] = 0x56;
		table[SDLK_z] = 0x2c;
		table[SDLK_x] = 0x2d;
		table[SDLK_c] = 0x2e;
		table[SDLK_v] = 0x2f;
		table[SDLK_b] = 0x30;
		table[SDLK_n] = 0x31;
		table[SDLK_m] = 0x32;
		table[SDLK_COMMA] = 0x33;
		table[SDLK_PERIOD] = 0x34;
		table[SDLK_SLASH] = 0x35;
		table[SDLK_RSHIFT] = 0x36;
		table[SDLK_KP_MULTIPLY] = 0x37;
		table[SDLK_LALT] = 0x38;
		table[SDLK_SPACE] = 0x39;
		table[SDLK_CAPSLOCK] = 0x3a;
		table[SDLK_F1] = 0x3b;
		table[SDLK_F2] = 0x3c;
		table[SDLK_F3] = 0x3d;
		table[SDLK_F4] = 0x3e;
		table[SDLK_F5] = 0x3f;
		table[SDLK_F6] = 0x40;
		table[SDLK_F7] = 0x41;
		table[SDLK_F8] = 0x42;
		table[SDLK_F9] = 0x43;
		table[SDLK_F10] = 0x44;
		table[SDLK_NUMLOCK] = 0x45;
		table[SDLK_SCROLLOCK] = 0x46;
		table[SDLK_KP7] = 0x47;
		table[SDLK_KP8] = 0x48;
		table[SDLK_KP9] = 0x49;
		table[SDLK_KP_MINUS] = 0x4a;
		table[SDLK_KP4] = 0x4b;
		table[SDLK_KP5] = 0x4c;
		table[SDLK_KP6] = 0x4d;
		table[SDLK_KP_PLUS] = 0x4e;
		table[SDLK_KP1] = 0x4f;
		table[SDLK_KP2] = 0x50;
		table[SDLK_KP3] = 0x51;
		table[SDLK_KP0] = 0x52;
		table[SDLK_KP_PERIOD] = 0x53;
		table[SDLK_F11] = 0x57;
		table[SDLK_F12] = 0x58;
		table[SDLK_F13] = 0x64;
		table[SDLK_F14] = 0x65;
		table[SDLK_F15] = 0x66;
		table[SDLK_KP_EQUALS] = 0x8d;
		table[SDLK_KP_ENTER] = 0x9c;
		table[SDLK_RCTRL] = 0x9d;
		table[SDLK_KP_DIVIDE] = 0xb5;
		table[SDLK_SYSREQ] = 0xb7;
		table[SDLK_RALT] = 0xb8;
		table[SDLK_PAUSE] = 0xc5;
		table[SDLK_HOME] = 0xc7;
		table[SDLK_UP] = 0xc8;
		table[SDLK_PAGEUP] = 0xc9;
		table[SDLK_LEFT] = 0xcb;
		table[SDLK_RIGHT] = 0xcd;
		table[SDLK_END] = 0xcf;
		table[SDLK_DOWN] = 0xd0;
		table[SDLK_PAGEDOWN] = 0xd1;
		table[SDLK_INSERT] = 0xd2;
		table[SDLK_DELETE] = 0xd3;
		table[SDLK_LMETA] = 0xdb;
		table[SDLK_RMETA] = 0xdc;
		table[SDLK_MENU] = 0xdd;
		initialized = true;
	}
	return table[key];
}

// Translates an SDL key to a Windows virtual key code.
// INFERRED: name from the body
int sdlKeyToVirtualKey(SDLKey key)
{
	static int keyMap[SDLK_LAST];
	static bool initialized = false;

	if (!initialized)
	{
		for (int i = 0; i < SDLK_LAST; ++i)
			keyMap[i] = 0;
		keyMap[SDLK_RETURN] = VK_RETURN;
		keyMap[SDLK_KP_ENTER] = VK_RETURN;
		keyMap[SDLK_PRINT] = VK_PRINT;
		keyMap[SDLK_SYSREQ] = VK_SNAPSHOT;
		keyMap[SDLK_ESCAPE] = VK_ESCAPE;
		keyMap[SDLK_BACKSPACE] = VK_BACK;
		keyMap[SDLK_TAB] = VK_TAB;
		keyMap[SDLK_LCTRL] = VK_LCONTROL;
		keyMap[SDLK_LSHIFT] = VK_LSHIFT;
		keyMap[SDLK_BACKSLASH] = VK_OEM_102;
		keyMap[SDLK_RSHIFT] = VK_RSHIFT;
		keyMap[SDLK_KP_MULTIPLY] = VK_MULTIPLY;
		keyMap[SDLK_LALT] = VK_LMENU;
		keyMap[SDLK_SPACE] = VK_SPACE;
		keyMap[SDLK_CAPSLOCK] = VK_CAPITAL;
		keyMap[SDLK_F1] = VK_F1;
		keyMap[SDLK_F2] = VK_F2;
		keyMap[SDLK_F3] = VK_F3;
		keyMap[SDLK_F4] = VK_F4;
		keyMap[SDLK_F5] = VK_F5;
		keyMap[SDLK_F6] = VK_F6;
		keyMap[SDLK_F7] = VK_F7;
		keyMap[SDLK_F8] = VK_F8;
		keyMap[SDLK_F9] = VK_F9;
		keyMap[SDLK_F10] = VK_F10;
		keyMap[SDLK_NUMLOCK] = VK_NUMLOCK;
		keyMap[SDLK_SCROLLOCK] = VK_SCROLL;
		keyMap[SDLK_KP7] = VK_NUMPAD7;
		keyMap[SDLK_KP8] = VK_NUMPAD8;
		keyMap[SDLK_KP9] = VK_NUMPAD9;
		keyMap[SDLK_KP_MINUS] = VK_SUBTRACT;
		keyMap[SDLK_KP4] = VK_NUMPAD4;
		keyMap[SDLK_KP5] = VK_NUMPAD5;
		keyMap[SDLK_KP6] = VK_NUMPAD6;
		keyMap[SDLK_KP_PLUS] = VK_ADD;
		keyMap[SDLK_KP1] = VK_NUMPAD1;
		keyMap[SDLK_KP2] = VK_NUMPAD2;
		keyMap[SDLK_KP3] = VK_NUMPAD3;
		keyMap[SDLK_KP0] = VK_NUMPAD0;
		keyMap[SDLK_KP_PERIOD] = VK_DECIMAL;
		keyMap[SDLK_F11] = VK_F11;
		keyMap[SDLK_F12] = VK_F12;
		keyMap[SDLK_F13] = VK_F13;
		keyMap[SDLK_F14] = VK_F14;
		keyMap[SDLK_F15] = VK_F15;
		keyMap[SDLK_RCTRL] = VK_RCONTROL;
		keyMap[SDLK_KP_DIVIDE] = VK_DIVIDE;
		keyMap[SDLK_RALT] = VK_RMENU;
		keyMap[SDLK_HOME] = VK_HOME;
		keyMap[SDLK_UP] = VK_UP;
		keyMap[SDLK_PAGEUP] = VK_PRIOR;
		keyMap[SDLK_LEFT] = VK_LEFT;
		keyMap[SDLK_RIGHT] = VK_RIGHT;
		keyMap[SDLK_END] = VK_END;
		keyMap[SDLK_DOWN] = VK_DOWN;
		keyMap[SDLK_PAGEDOWN] = VK_NEXT;
		keyMap[SDLK_INSERT] = VK_INSERT;
		keyMap[SDLK_DELETE] = VK_DELETE;
		keyMap[SDLK_LMETA] = VK_LWIN;
		keyMap[SDLK_RMETA] = VK_RWIN;
		keyMap[SDLK_MENU] = VK_APPS;
		initialized = true;
	}
	return keyMap[key];
}

// Maps a Windows mouse message to a UI event type.
// INFERRED: name from the body
int mouseMessageToEventType(int code)
{
	switch (code)
	{
		case WM_MOUSEMOVE:
			return RBX::UIEvent::MOUSE_MOVE;
		case WM_LBUTTONDOWN:
			return RBX::UIEvent::MOUSE_LEFT_BUTTON_DOWN;
		case WM_RBUTTONDOWN:
			return RBX::UIEvent::MOUSE_RIGHT_BUTTON_DOWN;
		case WM_LBUTTONUP:
			return RBX::UIEvent::MOUSE_LEFT_BUTTON_UP;
		case WM_RBUTTONUP:
			return RBX::UIEvent::MOUSE_RIGHT_BUTTON_UP;
		default:
			return RBX::UIEvent::NO_EVENT;
	}
}

// DirectInput scan codes (the toolchain has no dinput.h).
enum
{
	DikLeftControl = 0x1d,
	DikLeftShift = 0x2a,
	DikRightShift = 0x36,
	DikLeftAlt = 0x38,
	DikRightControl = 0x9d
};

// Builds SDL modifier flags from the keyboard state array. Both alt flags follow the left alt key.
// INFERRED: name from the body
int getSDLModState(const unsigned char* keys)
{
	int result = 0;
	if (keys[DikLeftShift] & 0x80)
		result = KMOD_LSHIFT;
	if (keys[DikRightShift] & 0x80)
		result |= KMOD_RSHIFT;
	if (keys[DikLeftControl] & 0x80)
		result |= KMOD_LCTRL;
	if (keys[DikRightControl] & 0x80)
		result |= KMOD_RCTRL;
	if (keys[DikLeftAlt] & 0x80)
		result |= KMOD_LALT;
	if (keys[DikLeftAlt] & 0x80)
		result |= KMOD_RALT;
	return result;
}

// Keeps the cursor inside a screen margin and passes the overflow on as camera delta.
void wrapMouseBorder(const G3D::Vector2& mouseDelta, G3D::Vector2& cameraDelta, G3D::Vector2& position,
    const G3D::Vector2& size, int margin, float overflowKept)
{
	const G3D::Vector2 half = size * 0.5f;
	const G3D::Vector2 negative = -half;
	RBX::Rect r(negative, half);
	r.low.x += margin;
	r.low.y += margin;
	r.high.x -= margin;
	r.high.y -= margin;
	const G3D::Vector2 original = position;
	r.unionWith(RBX::Rect(original, original));
	const G3D::Vector2 desired = mouseDelta + original;
	const G3D::Vector2 clamped = desired.clamp(r.low, r.high);
	const G3D::Vector2 difference = desired - clamped;
	position = clamped + difference * overflowKept;
	cameraDelta += difference;
}

void wrapMouseDragging(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size)
{
	wrapMouseBorder(input, output, last, size, 6, 0.0f);
}

// Edge wrapping for full screen: only horizontal overflow moves the camera.
void wrapMouseFullScreen(const G3D::Vector2& mouseDelta, G3D::Vector2& cameraDelta, G3D::Vector2& position,
    const G3D::Vector2& size)
{
	float y = mouseDelta.y + position.y;
	wrapMouseBorder(mouseDelta, cameraDelta, position, size, 6, 0.0f);
	cameraDelta.y = 0.0f;
	position.y = y;
	float top = -(size.y * 0.5f - 2.0f);
	position.y = std::max(top, position.y);
}

// Edge wrapping for windowed mode with a wider margin.
void wrapMouseWindowed(const G3D::Vector2& mouseDelta, G3D::Vector2& cameraDelta, G3D::Vector2& position,
    const G3D::Vector2& size)
{
	float y = mouseDelta.y + position.y;
	wrapMouseBorder(mouseDelta, cameraDelta, position, size, 20, 0.05f);
	cameraDelta.y = 0.0f;
	position.y = y;
}

DEVMODEA* findDisplayMode(DEVMODEA* volatile result, const char* deviceName, int pixels);

// Switches the display resolution and window to fullscreen on the current monitor.
void CMainFrame::configureFullscreen()
{
	if (monitor == NULL)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "CMainFrame::ChangeResolution hm is NULL");
		return;
	}
	RBX::ScopedAssign<bool> changing(changingResolution, true);
	MONITORINFOEXA info;
	info.cbSize = sizeof(info);
	if (!GetMonitorInfoA(monitor, &info))
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "GetMonitorInfo failed");
		return;
	}
	G3D::Vector2int16 resolution = CRenderSettings::singleton().getFullscreenSize();
	DEVMODEA mode;
	DEVMODEA found;
	mode = *findDisplayMode(&found, info.szDevice, resolution.x * resolution.y);
	LONG result = ChangeDisplaySettingsExA(info.szDevice, &mode, NULL, CDS_FULLSCREEN, NULL);
	if (result == DISP_CHANGE_SUCCESSFUL)
	{
		ModifyStyle(WS_CAPTION | WS_THICKFRAME, 0, 0);
		CRect area = XTPMultiMonitor()->GetScreenArea(this);
		int cxBorder = GetSystemMetrics(SM_CXBORDER);
		int cyBorder = GetSystemMetrics(SM_CYBORDER);
		SetWindowPos(NULL, area.left - cxBorder, area.top - cyBorder, area.right - area.left + 2 * cxBorder,
		    area.bottom - area.top + 2 * cyBorder, SWP_NOZORDER);
	}
	else
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "ChangeDisplaySettings == %d", result);
	}
}

extern bool nativeLockC;

// Initializes window state and reads the layout lock setting from the registry.
CMainFrame::CMainFrame()
    : fullscreenMode(false),
      closedFullscreen(false),
      changingResolution(false),
      monitor(NULL),
      resource(NULL),
      gameLayout(false),
      gameLayoutLocked(false),
      splitter(NULL),
      propertyGrid(NULL),
      selectionCaption(NULL)
{
	{
		DWORD value = 0;
		ATL::CRegKey key;
		if (key.Open(HKEY_CURRENT_USER, "Software\\ROBLOX Corporation\\Roblox", KEY_READ) == ERROR_SUCCESS)
			key.QueryDWORDValue("OverrideLockViewGamelayout", value);
		DHTMLWindow::showAllowed = RBX::Accoutrement::writeUnlocked = nativeLockC = (value == 1);
	}
	std::string path = RBX::FileSystem::getUserAppDataDirectory(true, NULL);
	if (path.size() > 0)
		text.Format("%s\\IDESettings.xml", path.c_str());
	RBX::FillTool::color.addListener(this);
	XTPImageManager()->InternalAddRef();
	dockingPanes.SetImageManager(XTPImageManager());
}

void CMainFrame::ActivateFrame(int nCmdShow)
{
	CFrameWnd::ActivateFrame(nCmdShow);
}

// Shows vertex memory use in the status bar.
void CMainFrame::OnUpdateIndicatorVarMemory(CCmdUI* ui)
{
	std::string value = RBX::Log::formatMem(G3D::VARArea::sizeOfAllVARAreasInMemory());
	CString text;
	text.Format("VAR %s", value.c_str());
	ui->SetText(text);
}

// Shows texture memory use in the status bar.
void CMainFrame::OnUpdateIndicatorTextureMemory(CCmdUI* ui)
{
	std::string value = RBX::Log::formatMem(G3D::Texture::sizeOfAllTexturesInMemory());
	CString text;
	text.Format("TEX %s", value.c_str());
	ui->SetText(text);
}

// Opens a color dialog and sets the fill color to the closest brick color.
void CMainFrame::OnMoreColors(NMHDR*, LRESULT*)
{
	G3D::Color3uint8 rgb(RBX::FillTool::color.get().color3());
	COLORREF color = RGB(rgb.r, rgb.g, rgb.b);
	CXTColorDialog dialog(color, color, CPS_XT_SHOW3DSELECTION, this);
	if (dialog.DoModal() == 1)
	{
		COLORREF selectedColor = dialog.GetColor();
		RBX::FillTool::color.set(RBX::BrickColor::closest(
		    G3D::Color3uint8(GetRValue(selectedColor), GetGValue(selectedColor), GetBValue(selectedColor))));
	}
}

// Registers a window class with the application icon for the main frame.
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& create)
{
	if (!CMDIFrameWnd::PreCreateWindow(create))
		return FALSE;
	AfxGetModuleState();
	create.lpszClass = AfxRegisterWndClass(
	    0, 0, 0, ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(IDR_MAINFRAME), RT_GROUP_ICON), MAKEINTRESOURCE(IDR_MAINFRAME)));
	return TRUE;
}

// Hides or restores the tabs and docking panes around print preview.
void CMainFrame::OnSetPreviewMode(BOOL preview, CPrintPreviewState* state)
{
	GetCommandBars()->OnSetPreviewMode(preview);
	tabClient.ShowWorkspace(preview ? FALSE : !gameLayout);
	dockingPanes.OnSetPreviewMode(preview);
	if (GetCommandBars())
		GetCommandBars()->OnSetPreviewMode(preview);
	CMDIFrameWnd::OnSetPreviewMode(preview, state);
}

// Locks the window into game layout and hides the editor controls.
void CMainFrame::OnLockPlayMode()
{
	if (!nativeLockC)
	{
		gameLayoutLocked = true;
		hideEditorChrome();
	}
}

IMPLEMENT_DYNCREATE(CWrapperView, CView)

CWrapperView::CWrapperView() {}

void CWrapperView::OnDraw(CDC*) {}

// Removes the sunken border from the view.
BOOL CWrapperView::PreCreateWindow(CREATESTRUCT& cs)
{
	if (!CView::PreCreateWindow(cs))
		return FALSE;
	cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
	return TRUE;
}

// Commands the view does not handle go to the tree.
BOOL CWrapperView::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
	if (CView::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
		return TRUE;
	return tree.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

// The tree fills the view: created on WM_CREATE, resized on WM_SIZE.
BOOL CWrapperView::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	BOOL handled = CView::OnWndMsg(message, wParam, lParam, pResult);
	if (handled && *pResult)
		return TRUE;
	switch (message)
	{
		case WM_CREATE:
		{
			CRect rect(0, 0, 100, 100);
			if (!tree.Create(WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, rect, this, 0))
			{
				*pResult = -1;
				return TRUE;
			}
			tree.ModifyStyleEx(0, WS_EX_CLIENTEDGE, SWP_FRAMECHANGED);
			return TRUE;
		}
		case WM_SIZE:
			if (tree.m_hWnd)
				tree.MoveWindow(0, 0, LOWORD(lParam), HIWORD(lParam), TRUE);
			return TRUE;
	}
	return handled;
}

// XTPWM_DOCKINGPANE_NOTIFY: create pane contents the first time they are shown.
LRESULT CMainFrame::OnDockingPaneNotify(WPARAM wParam, LPARAM lParam)
{
	if (wParam == XTP_DPN_SHOWWINDOW)
	{
		CXTPDockingPane* pane = (CXTPDockingPane*)lParam;
		if (!pane->IsValid())
		{
			switch (pane->GetID())
			{
				case IDS_PANE_PROPERTIES:
					if (!splitter || !splitter->m_hWnd)
					{
						splitter.reset(new CXTSplitterWnd);
						if (!splitter->CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE, AFX_IDW_PANE_FIRST))
							return FALSE;
						selectionCaption.reset(new CSelectionCaption);
						if (!static_cast<CXTCaption*>(selectionCaption.get())
						        ->Create(splitter.get(), _T(""), 2, 0x10000201, CRect(0, 0, 0, 0),
						            splitter->IdFromRowCol(0, 0)))
							return -1;
						propertyGrid.reset(new CDataModelPropGrid);
						propertyGrid->Create(CRect(0, 0, 0, 0), splitter.get(), splitter->IdFromRowCol(1, 0), 0);
						propertyGrid->ShowToolBar(TRUE);
						propertyGrid->SetTheme(xtpGridThemeWhidbey);
						propertyGrid->ActiveDocView::refresh();
						splitter->SetRowInfo(0, 28, 0);
						splitter->SetSplitterStyle(XT_SPLIT_NOSIZE);
					}
					pane->Attach(splitter.get());
					return TRUE;
				case IDS_PANE_EXPLORER:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CWrapperView));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
				case IDS_PANE_OUTPUT:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CStandardOutputView));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
				case IDS_PANE_REPORT:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CRobloxReportPaneView));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
				case IDS_PANE_TOOLBOX:
				{
					CWnd* view = pane->AttachView(this, RUNTIME_CLASS(CWebToolbox));
					if (view && ::IsWindow(view->m_hWnd))
						view->SendMessage(WM_INITIALUPDATE);
					return TRUE;
				}
			}
		}
		else
			return TRUE;
	}
	return FALSE;
}

// WM_XTP_CREATECOMMANDBAR: the "Camera Positioning" popup becomes a tear-off bar.
int CMainFrame::OnCreateCommandBar(LPCREATEBARSTRUCT lpCreatePopup)
{
	if (lpCreatePopup->bPopup && _tcscmp(lpCreatePopup->lpcstrCaption, _T("Camera Positioning")) == 0)
	{
		CXTPPopupBar* popup = CXTPPopupBar::CreatePopupBar(GetCommandBars());
		popup->SetTearOffPopup(lpCreatePopup->lpcstrCaption, 1001, 400);
		lpCreatePopup->pCommandBar = popup;
		return TRUE;
	}
	return FALSE;
}

// WM_XTP_CREATECONTROL: Roblox's custom toolbar controls.
int CMainFrame::OnCreateControl(LPCREATECONTROLSTRUCT lpCreateControl)
{
	if (lpCreateControl->bToolBar)
	{
		CXTPToolBar* toolBar = DYNAMIC_DOWNCAST(CXTPToolBar, lpCreateControl->pCommandBar);
		if (!toolBar)
			return FALSE;
		if (lpCreateControl->nID == ID_EDIT_UNDO)
		{
			lpCreateControl->controlType = xtpControlSplitButtonPopup;
			return TRUE;
		}
		if (lpCreateControl->nID == ID_EDIT_REDO)
		{
			lpCreateControl->controlType = xtpControlSplitButtonPopup;
			return TRUE;
		}
		if (lpCreateControl->nID == ID_SCRIPTMEMORY)
		{
			lpCreateControl->pControl = (CXTPControl*)CXTPControlLabel::CreateObject();
			lpCreateControl->pControl->SetFlags(lpCreateControl->pControl->GetFlags() & ~xtpFlagManualUpdate);
			lpCreateControl->pControl->SetStyle(xtpButtonCaption);
			return TRUE;
		}
		if (lpCreateControl->nID == ID_SCRIPTTHREADS)
		{
			lpCreateControl->pControl = (CXTPControl*)CXTPControlLabel::CreateObject();
			lpCreateControl->pControl->SetFlags(lpCreateControl->pControl->GetFlags() & ~xtpFlagManualUpdate);
			lpCreateControl->pControl->SetStyle(xtpButtonCaption);
			return TRUE;
		}
		if (lpCreateControl->nID == ID_COMMANDLINE)
		{
			CXTPControlComboBox* combo = new CPatchedControlComboBox();
			combo->SetDropDownListStyle(TRUE);
			combo->SetCaption(_T("Command >"));
			combo->SetStyle(xtpButtonCaption);
			combo->SetFlags(xtpFlagControlStretched);
			lpCreateControl->pControl = combo;
			return TRUE;
		}
		if (lpCreateControl->nID == ID_TOOL_FILLCOLOR)
		{
			CXTPControlPopupColor* popupColor = (CXTPControlPopupColor*)CXTPControlPopupColor::CreateObject();
			CXTPPopupBar* colorBar = CXTPPopupToolBar::CreatePopupToolBar(GetCommandBars());
			popupColor->SetCommandBar(colorBar);
			colorBar->GetControls()->Add(new CRobloxControlColorSelector(), ID_COLORSELECTOR);
			colorBar->SetTearOffPopup(_T("Color"), 0x3ed, FALSE);
			colorBar->EnableCustomization(TRUE);
			colorBar->InternalRelease();
			lpCreateControl->pControl = popupColor;
			return TRUE;
		}
	}
	return FALSE;
}

// XTP customization command: the toolkit's stock customize sheet.
void CMainFrame::OnCustomize()
{
	CXTPCommandBars* commandBars = GetCommandBars();
	if (commandBars)
	{
		CXTPCustomizeSheet sheet(commandBars);
		CXTPCustomizeOptionsPage options(&sheet);
		sheet.AddPage(&options);
		CXTPCustomizeCommandsPage* commands = sheet.GetCommandsPage();
		commands->AddCategories(IDR_ROBLOXTYPE);
		commands->InsertAllCommandsCategory();
		commands->InsertBuiltInMenus(IDR_ROBLOXTYPE);
		commands->InsertNewMenuCategory();
		sheet.DoModal();
	}
}

// Creates the docking pane if needed, then shows and focuses it.
void CMainFrame::showDockPane(int id, CRect bounds, XTPDockingPaneDirection direction)
{
	CXTPDockingPane* pane = dockingPanes.FindPane(id);
	if (!pane)
		pane = dockingPanes.CreatePane(id, bounds, direction, NULL);
	dockingPanes.ShowPane(pane, TRUE);
	pane->SetFocus();
}

void CMainFrame::OnUpdateAlwaysEnable(CCmdUI* ui)
{
	ui->Enable(TRUE);
}

void CMainFrame::OnUpdateViewGameLayout(CCmdUI* ui)
{
	ui->SetCheck(gameLayout);
}

void CMainFrame::OnUpdateViewFullScreen(CCmdUI* ui)
{
	ui->SetCheck(fullscreenMode);
}

void CMainFrame::OnViewExplorer()
{
	showDockPane(IDS_PANE_EXPLORER, CRect(0, 0, 250, 300), xtpPaneDockRight);
}

void CMainFrame::OnViewToolbox()
{
	showDockPane(IDS_PANE_TOOLBOX, CRect(0, 0, 280, 400), xtpPaneDockLeft);
}

void CMainFrame::OnViewOutput()
{
	showDockPane(IDS_PANE_OUTPUT, CRect(0, 0, 640, 200), xtpPaneDockBottom);
}

void CMainFrame::OnViewReport()
{
	showDockPane(IDS_PANE_REPORT, CRect(0, 0, 150, 400), xtpPaneDockLeft);
}

void CMainFrame::OnUpdateIndicatorBlank(CCmdUI* ui)
{
	ui->SetText("");
}

// Toggles between the game layout and the editor layout.
void CMainFrame::OnViewGameLayout()
{
	if (gameLayout)
		showEditorChrome(false);
	else
		hideEditorChrome();
}

void CMainFrame::OnViewFullScreen()
{
	setFullscreen(!fullscreenMode);
}

// Shows the properties pane, placing it relative to the explorer when first created.
void CMainFrame::OnViewProperties()
{
	bool missing = dockingPanes.FindPane(IDS_PANE_PROPERTIES) == NULL;
	showDockPane(IDS_PANE_PROPERTIES, CRect(0, 0, 250, 300), xtpPaneDockRight);
	if (missing)
	{
		CXTPDockingPane* relative = dockingPanes.FindPane(IDS_PANE_EXPLORER);
		if (relative)
		{
			CXTPDockingPaneBase* base = relative;
			CXTPDockingPane* pane = dockingPanes.FindPane(IDS_PANE_PROPERTIES);
			dockingPanes.DockPane(pane, xtpPaneDockBottom, base);
		}
	}
}

// Enters or leaves fullscreen, saving or restoring the window placement.
void CMainFrame::setFullscreen(bool value)
{
	RECT rect;
	if (fullscreenMode != value)
	{
		fullscreenMode = value;
		if (value)
		{
			::GetWindowRect(m_hWnd, &windowPosition.rcNormalPosition);
			::CopyRect(&rect, &windowPosition.rcNormalPosition);
			configureFullscreen();
		}
		else
		{
			restoreFullscreen();
			::CopyRect(&rect, &windowPosition.rcNormalPosition);
			if (!::IsRectEmpty(&rect))
				SetWindowPos(NULL, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOOWNERZORDER | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
		}
		RecalcLayout(TRUE);
	}
}

namespace
{
	struct ResolutionGuard
	{
		bool* value;
		bool old;

		ResolutionGuard(bool& target) : value(&target), old(target)
		{
			target = true;
		}

		~ResolutionGuard()
		{
			*value = old;
		}
	};
}

// Restores the desktop resolution after fullscreen.
void CMainFrame::restoreFullscreen()
{
	ResolutionGuard guard(changingResolution);
	if (!monitor)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "CMainFrame::RestoreResolution hm is NULL");
		return;
	}
	MONITORINFOEXA info;
	info.cbSize = sizeof(info);
	if (::GetMonitorInfoA(monitor, &info))
	{
		ShowWindow(SW_HIDE);
		LONG result = ::ChangeDisplaySettingsExA(info.szDevice, NULL, NULL, 0, NULL);
		if (result)
			RBX::StandardOut::singleton()->print(
			    RBX::MESSAGE_ERROR, "CMainFrame::RestoreResolution ChangeDisplaySettings == %d", result);
	}
	ModifyStyle(0, WS_CAPTION | WS_THICKFRAME, 0);
}

// Reapplies fullscreen when the window is activated.
void CMainFrame::OnActivate(UINT state, CWnd* other, BOOL minimized)
{
	CFrameWnd::OnActivate(state, other, minimized);
	if (fullscreenMode && !changingResolution && state)
	{
		configureFullscreen();
		ShowWindow(SW_RESTORE);
	}
}

// Restores the resolution and minimizes when the application loses focus.
void CMainFrame::OnActivateApp(BOOL active, DWORD)
{
	Default();
	if (fullscreenMode && !changingResolution && !active)
	{
		restoreFullscreen();
		ShowWindow(SW_SHOWMINNOACTIVE);
	}
}

// Blocks moving and resizing while fullscreen.
void CMainFrame::OnWindowPosChanging(WINDOWPOS* position)
{
	Default();
	if (fullscreenMode && !changingResolution)
		position->flags |= SWP_NOSIZE | SWP_NOMOVE;
}

// Limits window position and size in fullscreen and game layout.
void CMainFrame::OnGetMinMaxInfo(MINMAXINFO* info)
{
	Default();
	if (fullscreenMode)
	{
		info->ptMaxPosition.x = 0;
		info->ptMaxPosition.y = 0;
	}
	if (!changingResolution && !fullscreenMode && gameLayout)
	{
		G3D::Vector2int16 size = CRenderSettings::singleton().getFullscreenSize();
		RECT rect = {0, 0, size.x, size.y};
		CalcWindowRect(&rect, 0);
		info->ptMaxSize.x = info->ptMaxTrackSize.x = rect.right - rect.left;
		info->ptMaxSize.y = info->ptMaxTrackSize.y = rect.bottom - rect.top;
	}
}

// Saves fullscreen and window placement before closing.
void CMainFrame::OnDestroy()
{
	int fullscreen = fullscreenMode || closedFullscreen ? 1 : 0;
	AfxGetApp()->WriteProfileInt("Settings", "fullscreen", fullscreen);
	if (fullscreenMode)
		restoreFullscreen();
	else
		windowPosition.SaveWindowPos(this, "CMainFrameV2", NULL);
	if (gameLayout)
		initializeToolbars(false);
	CMDIFrameWnd::OnDestroy();
	tabClient.Detach();
}

// Saves the editor layout and hides its chrome for the game layout.
void CMainFrame::hideEditorChrome()
{
	if (!gameLayout)
	{
		CXTPPropExchangeXMLNode exchange(FALSE, NULL, "IDE");
		if (exchange.OnBeforeExchange())
		{
			exchangeLayout(&exchange, TRUE);
			exchange.SaveToFile(static_cast<LPCTSTR>(text), TRUE);
		}
		status.ShowWindow(SW_HIDE);
		tabClient.ShowWorkspace(FALSE);
		GetCommandBars()->RemoveAll();
		dockingPanes.DestroyAll();
		RecalcLayout(TRUE);
		gameLayout = true;
	}
}

// Saves or loads command bars, shortcuts and options.
void CMainFrame::exchangeLayout(CXTPPropExchange* px, int mode)
{
	CXTPCommandBars* bars = GetCommandBars();
	XTP_COMMANDBARS_PROPEXCHANGE_PARAM options;
	options.bSerializeControls = mode;
	options.bLoadSilent = TRUE;
	CXTPPropExchangeSection commandBars(px->GetSection("CommandBars"));
	bars->DoPropExchange(&commandBars, &options);
	CXTPPropExchangeSection shortcuts(px->GetSection("Shortcuts"));
	bars->GetShortcutManager()->DoPropExchange(&shortcuts);
	CXTPPropExchangeSection settings(px->GetSection("Options"));
	bars->GetCommandBarsOptions()->DoPropExchange(&settings, TRUE);
	CXTPPropExchangeSection docking(px->GetSection("DockingPane"));
	dockingPanes.DoPropExchange(&docking);
}

// Picks the display mode closest to a pixel count with the current aspect, depth and refresh rate.
DEVMODEA* findDisplayMode(DEVMODEA* volatile result, const char* deviceName, int pixels)
{
	DEVMODEA* const best = result;
	DEVMODEA mode;
	memset(&mode, 0, sizeof(mode));
	mode.dmSize = sizeof(DEVMODEA);
	if (!EnumDisplaySettingsExA(deviceName, ENUM_CURRENT_SETTINGS, &mode, 0))
		RBX::StandardOut::singleton()->print(
		    RBX::MESSAGE_ERROR, "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
	double aspect = static_cast<double>(mode.dmPelsWidth) / static_cast<double>(mode.dmPelsHeight);
	*best = mode;
	DWORD i = 0;
	while (EnumDisplaySettingsExA(deviceName, i, &mode, 0))
	{
		++i;
		if (fabs(aspect - static_cast<double>(mode.dmPelsWidth) / static_cast<double>(mode.dmPelsHeight)) * (1.0 / aspect) <= 0.1 &&
		    best->dmBitsPerPel == mode.dmBitsPerPel && best->dmDisplayFrequency == mode.dmDisplayFrequency &&
		    abs(pixels - static_cast<int>(mode.dmPelsWidth * mode.dmPelsHeight)) <
		        abs(pixels - static_cast<int>(best->dmPelsWidth * best->dmPelsHeight)))
			*best = mode;
	}
	best->dmFields = DM_PELSWIDTH | DM_PELSHEIGHT;
	return best;
}

// Restores the editor status bar, toolbars and saved layout.
void CMainFrame::showEditorChrome(bool loadIcons)
{
	if (gameLayout && !gameLayoutLocked)
	{
		status.ShowWindow(SW_SHOW);
		initializeToolbars(loadIcons);
		tabClient.ShowWorkspace(TRUE);
		CXTPPropExchangeXMLNode exchange(TRUE, NULL, "IDE");
		if (exchange.LoadFromFile(static_cast<LPCTSTR>(text)))
			exchangeLayout(&exchange, TRUE);
		else
		{
			OnViewExplorer();
			OnViewProperties();
		}
		gameLayout = false;
	}
}

// Leaves fullscreen and game layout before closing.
void CMainFrame::OnClose()
{
	loginRenewer.reset();
	if (fullscreenMode)
	{
		setFullscreen(false);
		closedFullscreen = true;
	}
	else
		closedFullscreen = false;
	if (!gameLayout)
	{
		CXTPPropExchangeXMLNode exchange(FALSE, NULL, "IDE");
		if (exchange.OnBeforeExchange())
		{
			exchangeLayout(&exchange, TRUE);
			exchange.SaveToFile(static_cast<LPCTSTR>(text), TRUE);
		}
	}
	CFrameWnd::OnClose();
}

// Finds the monitor the window is on.
void CMainFrame::updateMonitor()
{
	monitor = ::MonitorFromWindow(m_hWnd, MONITOR_DEFAULTTONEAREST);
	if (!monitor)
		RBX::StandardOut::singleton()->print(
		    RBX::MESSAGE_WARNING, "CMainFrameFrameWnd::getMonitorInfo MonitorFromWindow returned NULL");
}

IMPLEMENT_DYNAMIC(CMainFrame, CXTPMDIFrameWnd)

// Updates the color popup when the fill color changes.
void CMainFrame::onEvent(const RBX::FillToolColor*, RBX::BrickColor color)
{
	G3D::Color3uint8 rgb(color.color3());
	COLORREF value = RGB(rgb.r, rgb.g, rgb.b);
	CXTPControlPopupColor* popup =
	    static_cast<CXTPControlPopupColor*>(GetCommandBars()->FindControl(xtpControlPopup, ID_TOOL_FILLCOLOR, TRUE, TRUE));
	if (popup)
		popup->SetColor(value);
}

// Keeps the toolbar color selector in step with the fill color.
void CMainFrame::OnUpdateColorSelector(CCmdUI* ui)
{
	if (ui->m_pOther)
	{
		CXTPControls* controls = ((CXTPToolBar*)ui->m_pOther)->GetControls();
		int index = static_cast<int>(ui->m_nIndex);
		CRobloxControlColorSelector* control =
		    index >= 0 && index < controls->GetCount() ? (CRobloxControlColorSelector*)controls->GetAt(index) : NULL;
		G3D::Color3uint8 color(RBX::FillTool::color.get().color3());
		control->SetColor(RGB(color.r, color.g, color.b));
	}
	ui->Enable(TRUE);
}

void InitializeAllIcons(CXTPImageManager*);
UINT nativeStatusIndicators[] = {0, ID_INDICATOR_GAMETIME, ID_INDICATOR_FPS, ID_INDICATOR_DUTYCYCLE, ID_INDICATOR_TEXTUREMEMORY, ID_INDICATOR_VARMEMORY};

// Creates the status bar, command bars and docking panes.
int CMainFrame::OnCreate(LPCREATESTRUCT create)
{
	if (CMDIFrameWnd::OnCreate(create) == -1)
		return -1;
	if (!status.Create(this, WS_CHILD | WS_VISIBLE | CBRS_BOTTOM, AFX_IDW_STATUS_BAR))
		return 0;
	if (!status.SetIndicators(nativeStatusIndicators, 6))
		return 0;
	if (!InitCommandBars(const_cast<CRuntimeClass*>(&MyXTPCommandBars::classMyXTPCommandBars)))
		return -1;
	theme.SetTheme(xtThemeOffice2003);
	CXTPPaintManager::SetTheme(xtpThemeWhidbey);
	dockingPanes.InstallDockingPanes(this, true);
	dockingPanes.SetTheme(xtpPaneThemeVisualStudio2005);
	tabClient.Attach(this, FALSE);
	tabClient.GetPaintManager()->m_bShowIcons = FALSE;
	tabClient.EnableToolTips(xtpTabToolTipAlways);
	CXTPCommandBars* bars = GetCommandBars();
	if (!bars)
		return 0;
	bars->GetImageManager()->SetIcons(IDR_CAMERA, xtpImageNormal);
	dockingPanes.SetAlphaDockingContext(TRUE);
	dockingPanes.SetShowDockingContextStickers(TRUE);
	bars->GetCommandBarsOptions()->ShowKeyboardCues(xtpKeyboardCuesShowWindowsDefault);
	bars->GetToolTipContext()->SetStyle((XTPToolTipStyle)2);
	XTPImageManager()->InternalAddRef();
	bars->SetImageManager(XTPImageManager());
	XTPImageManager()->SetIcons(IDR_CAMERA, xtpImageNormal);
	gameLayout = true;
	showEditorChrome(true);
	InitializeAllIcons(XTPImageManager());
	updateMonitor();
	if (AfxGetApp()->GetProfileInt("Settings", "fullscreen", 0) == 1)
		setFullscreen(true);
	::PostMessageA(m_hWnd, WM_COMMAND, ID_TOOLS_REPORTCRASHES, 0);
	loginRenewer.reset(new LoginRenewer());
	return 0;
}

// Releases the held resource and stops listening to the fill color.
CMainFrame::~CMainFrame()
{
	if (resource)
	{
		reinterpret_cast<CCmdTarget*>(resource)->InternalRelease();
		resource = NULL;
	}
	RBX::FillTool::color.removeListener(this);
}

UINT nativeHiddenCommands[26] = {ID_FILE_NEW, ID_FILE_CLOSE, ID_FILE_SAVESELECTIONASMODEL, ID_FILE_PUBLISHSELECTION, ID_EDIT_CUT, ID_EDIT_CLEAR, ID_EDIT_DUPLICATE, ID_EDIT_LOCK,
    ID_EDIT_UNLOCKALL, 0x805d, 0x805e, AFX_IDW_TOOLBAR, XTP_ID_CUSTOMIZE, AFX_IDW_STATUS_BAR, ID_VIEW_TOOLBOXPANE, ID_VIEW_EXPLORER, ID_VIEW_PROPERTIES, ID_VIEW_OUTPUT, ID_VIEW_STARTPAGE, 0x803d, ID_FORMAT_GLUETOWELDS, ID_FORMAT_WELDTOSNAPS,
    0x8013, 0x8014, 0x8047, ID_WINDOW_NEW};

// Creates the menu bar and toolbars.
bool CMainFrame::initializeToolbars(bool loadIcons)
{
	CXTPCommandBars* bars = GetCommandBars();
	CXTPMenuBar* menu = bars->SetMenu("Menu Bar", IDR_MAINFRAME);
	if (!menu)
		return false;
	menu->SetFlags(0x1700, 0);
	CXTPToolBar* standard = bars->Add("Standard", xtpBarTop, NULL);
	if (!standard || !standard->LoadToolBar(IDR_MAINFRAME, loadIcons))
		return false;
	CXTPToolBar* mouse = bars->Add("Mouse", xtpBarTop, NULL);
	if (!mouse || !mouse->LoadToolBar(IDR_MOUSETOOLS, loadIcons))
		return false;
	CXTPToolBar* test = bars->Add("Test", xtpBarTop, NULL);
	if (!test || !test->LoadToolBar(IDR_RUN, loadIcons))
		return false;
	CXTPToolBar* camera = bars->Add("Camera", xtpBarTop, NULL);
	if (!camera || !camera->LoadToolBar(IDR_CAMERA, loadIcons))
		return false;
	CXTPToolBar* command = bars->Add("Command", xtpBarBottom, NULL);
	if (!command || !command->LoadToolBar(IDR_COMMANDBAR, loadIcons))
		return false;
	command->EnableDocking(0x73);
	command->SetVisible(FALSE);
	DockRightOf(test, standard);
	DockRightOf(mouse, test);
	bars->HideCommands(nativeHiddenCommands, 26);
	bars->GetCommandBarsOptions()->bAlwaysShowFullMenus = TRUE;
	CXTPCommandBar::s_nExpandDelay = 4500;
	bars->GetCommandBarsOptions()->bToolBarAccelTips = TRUE;
	return true;
}

void CMainFrame::OnViewStartPage()
{
	static_cast<CRobloxApp*>(AfxGetApp())->initializeEmptyDocument();
}

// Restores the saved window placement and shows the frame.
BOOL CMainFrame::showFrame(int command)
{
	windowPosition.LoadWindowPos(this, "CMainFrameV2", NULL);
	if (command)
		command = windowPosition.showCmd;
	return ShowWindow(command) != FALSE;
}

// INFERRED: handler names follow the command's menu or toolbar text.
BEGIN_MESSAGE_MAP(CMainFrame, CXTPMDIFrameWnd)
    ON_WM_ACTIVATE()
    ON_WM_GETMINMAXINFO()
    ON_WM_ACTIVATEAPP()
    ON_WM_CREATE()
    ON_COMMAND(XTP_ID_CUSTOMIZE, OnCustomize)
    ON_MESSAGE(XTPWM_DOCKINGPANE_NOTIFY, OnDockingPaneNotify)
    ON_WM_CLOSE()
    ON_WM_PAINT()
    ON_COMMAND(ID_VIEW_OUTPUT, OnViewOutput)
    ON_UPDATE_COMMAND_UI(ID_VIEW_OUTPUT, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_TOOLBOXPANE, OnViewToolbox)
    ON_UPDATE_COMMAND_UI(ID_VIEW_TOOLBOXPANE, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_EXPLORER, OnViewExplorer)
    ON_UPDATE_COMMAND_UI(ID_VIEW_EXPLORER, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_PROPERTIES, OnViewProperties)
    ON_UPDATE_COMMAND_UI(ID_VIEW_PROPERTIES, OnUpdateAlwaysEnable)
    ON_XTP_CREATECOMMANDBAR()
    ON_XTP_CREATECONTROL()
    ON_NOTIFY(CBN_XTP_EXECUTE, ID_COLORSELECTOR, OnColorSelector)
    ON_UPDATE_COMMAND_UI(ID_COLORSELECTOR, OnUpdateColorSelector)
    ON_NOTIFY(CBN_XTP_EXECUTE, XTP_IDS_CLR_MORE, OnMoreColors)
    ON_UPDATE_COMMAND_UI(XTP_IDS_CLR_MORE, OnUpdateAlwaysEnable)
    ON_WM_DESTROY()
    ON_COMMAND(ID_VIEW_STARTPAGE, OnViewStartPage)
    ON_UPDATE_COMMAND_UI(ID_VIEW_STARTPAGE, OnUpdateAlwaysEnable)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_GAMETIME, OnUpdateIndicatorBlank)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_FPS, OnUpdateIndicatorBlank)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_DUTYCYCLE, OnUpdateIndicatorBlank)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_VARMEMORY, OnUpdateIndicatorVarMemory)
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_TEXTUREMEMORY, OnUpdateIndicatorTextureMemory)
    ON_COMMAND(ID_VIEW_LOCKPLAYMODE, OnLockPlayMode)
    ON_COMMAND(ID_TOOLS_SETTINGS, OnToolsSettings)
    ON_UPDATE_COMMAND_UI(ID_TOOLS_SETTINGS, OnUpdateAlwaysEnable)
    ON_COMMAND(ID_VIEW_REPORT, OnViewReport)
    ON_UPDATE_COMMAND_UI(ID_VIEW_REPORT, OnUpdateAlwaysEnable)
    ON_UPDATE_COMMAND_UI(ID_VIEW_GAMELAYOUT, OnUpdateViewGameLayout)
    ON_COMMAND(ID_VIEW_GAMELAYOUT, OnViewGameLayout)
    ON_COMMAND(ID_VIEW_FULLSCREEN, OnViewFullScreen)
    ON_UPDATE_COMMAND_UI(ID_VIEW_FULLSCREEN, OnUpdateViewFullScreen)
    ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

void CMainFrame::OnPaint()
{
	Default();
}

void showSettingsDialog(CWnd* parent);

void CMainFrame::OnToolsSettings()
{
	showSettingsDialog(this);
}

bool nativeLockC;

IMPLEMENT_DYNCREATE(MyXTPCommandBars, CXTPCommandBars)

// Creates a custom toolbar, limiting docking for one of them.
CXTPToolBar* MyXTPCommandBars::AddCustomBar(LPCTSTR caption, UINT id, BOOL tearOff)
{
	CXTPToolBar* bar = CXTPCommandBars::AddCustomBar(caption, id, tearOff);
	if (id == 0x3ed)
		bar->EnableDocking(xtpFlagFloating);
	return bar;
}

IMPLEMENT_XTP_CONTROL(CPatchedControlComboBox, CXTPControlComboBox)

// Treats combo boxes as equal only if their item counts match too.
BOOL CPatchedControlComboBox::Compare(CXTPControl* pOther)
{
	if (!CXTPControlComboBox::Compare(pOther))
		return FALSE;
	return GetCount() == ((CPatchedControlComboBox*)pOther)->GetCount();
}

CPatchedControlComboBox::CPatchedControlComboBox(void) : CXTPControlComboBox(NULL) {}

static bool loadIcon(CXTPImageManager* manager, UINT id, const char* name, XTPImageState state)
{
	HINSTANCE module = AfxFindResourceHandle(name, "PNG");
	if (!module)
		return false;
	HRSRC resource = FindResource(module, name, "PNG");
	if (!resource)
		return false;
	HGLOBAL data = LoadResource(module, resource);
	if (!data)
		return false;
	const unsigned char* bytes = static_cast<const unsigned char*>(LockResource(data));
	if (!bytes)
		return false;
	G3D::GImage decoded(bytes, SizeofResource(module, resource), G3D::GImage::PNG);
	for (int x = 0; x < decoded.width; ++x)
		for (int y = 0; y < decoded.height; ++y)
			std::swap(decoded.pixel4()[y * decoded.width + x].r, decoded.pixel4()[y * decoded.width + x].b);
	RBXImage bitmap;
	if (!bitmap.Create(decoded.width, decoded.height, decoded.channels * 8, decoded.channels == 4))
		return false;
	bitmap.GetWidth();
	G3D::Color4uint8* pixels = decoded.pixel4();
	for (int y = 0; y < decoded.height; ++y)
	{
		void* destination = bitmap.GetPixelAddress(0, y);
		const G3D::Color4uint8* row = pixels + y * decoded.width;
		memcpy(destination, row, decoded.width * sizeof(G3D::Color4uint8));
	}
	bool ok = manager->SetIcon(CXTPImageManagerIconHandle((HBITMAP)bitmap), id, CSize(0), state) != FALSE;
	FreeResource(data);
	return ok;
}

static void SetIcon(CXTPImageManager* manager, UINT id, const char* name, int size)
{
	CString text;
	text.Format("\"%s_%d\"", name, size);
	if (loadIcon(manager, id, text.MakeUpper(), xtpImageNormal))
	{
		text.Format("\"%s_%d_D\"", name, size);
		loadIcon(manager, id, text.MakeUpper(), xtpImageDisabled);
		text.Format("\"%s_%d_H\"", name, size);
		loadIcon(manager, id, text.MakeUpper(), xtpImageHot);
	}
}

// Replaces the stop, home and refresh toolbar icons.
void __cdecl InitializeIcons(CXTPImageManager* manager)
{
	manager->RemoveIcon(ID_BROWSER_STOP);
	SetIcon(manager, ID_BROWSER_STOP, "stop", 16);
	SetIcon(manager, ID_BROWSER_STOP, "stop", 32);

	manager->RemoveIcon(ID_BROWSER_HOME);
	SetIcon(manager, ID_BROWSER_HOME, "home_brown", 16);
	SetIcon(manager, ID_BROWSER_HOME, "home_brown", 32);

	manager->RemoveIcon(ID_BROWSER_REFRESH);
	SetIcon(manager, ID_BROWSER_REFRESH, "refresh_doc", 16);
	SetIcon(manager, ID_BROWSER_REFRESH, "refresh_doc", 32);

	manager->RemoveIcon(ID_BROWSER_BACK);
	SetIcon(manager, ID_BROWSER_BACK, "arrowleft_green", 16);
	SetIcon(manager, ID_BROWSER_BACK, "arrowleft_green", 32);

	manager->RemoveIcon(ID_BROWSER_FORWARD);
	SetIcon(manager, ID_BROWSER_FORWARD, "arrowright_green", 16);
	SetIcon(manager, ID_BROWSER_FORWARD, "arrowright_green", 32);
}

// Replaces all toolbar icons with the application's own.
void __cdecl InitializeAllIcons(CXTPImageManager* manager)
{
	InitializeIcons(manager);

	manager->RemoveIcon(ID_FILE_NEW);
	SetIcon(manager, ID_FILE_NEW, "new_document", 16);
	SetIcon(manager, ID_FILE_NEW, "new_document", 32);

	manager->RemoveIcon(ID_FILE_OPEN);
	SetIcon(manager, ID_FILE_OPEN, "open_document", 16);
	SetIcon(manager, ID_FILE_OPEN, "open_document", 32);

	manager->RemoveIcon(ID_FILE_SAVE);
	SetIcon(manager, ID_FILE_SAVE, "save", 16);
	SetIcon(manager, ID_FILE_SAVE, "save", 32);

	manager->RemoveIcon(ID_EDIT_UNDO);
	SetIcon(manager, ID_EDIT_UNDO, "undo", 16);
	SetIcon(manager, ID_EDIT_UNDO, "undo", 32);

	manager->RemoveIcon(ID_EDIT_REDO);
	SetIcon(manager, ID_EDIT_REDO, "redo", 16);
	SetIcon(manager, ID_EDIT_REDO, "redo", 32);

	manager->RemoveIcon(ID_EDIT_CLEAR);
	SetIcon(manager, ID_EDIT_CLEAR, "delete_x", 16);
	SetIcon(manager, ID_EDIT_CLEAR, "delete_x", 32);

	manager->RemoveIcon(ID_EDIT_COPY);
	SetIcon(manager, ID_EDIT_COPY, "copy_clipboard", 16);
	SetIcon(manager, ID_EDIT_COPY, "copy_clipboard", 32);

	manager->RemoveIcon(ID_EDIT_CUT);
	SetIcon(manager, ID_EDIT_CUT, "cut_clipboard", 16);
	SetIcon(manager, ID_EDIT_CUT, "cut_clipboard", 32);

	manager->RemoveIcon(ID_EDIT_PASTE);
	SetIcon(manager, ID_EDIT_PASTE, "paste_clipboard", 16);
	SetIcon(manager, ID_EDIT_PASTE, "paste_clipboard", 32);

	manager->RemoveIcon(ID_TOOL_FILLCOLOR);
	SetIcon(manager, ID_TOOL_FILLCOLOR, "paintcan", 16);
	SetIcon(manager, ID_TOOL_FILLCOLOR, "paintcan", 32);

	manager->RemoveIcon(ID_TOOL_LOCK);
	SetIcon(manager, ID_TOOL_LOCK, "lock", 16);
	SetIcon(manager, ID_TOOL_LOCK, "lock", 32);

	manager->RemoveIcon(ID_EDIT_LOCK);
	SetIcon(manager, ID_EDIT_LOCK, "lock", 16);
	SetIcon(manager, ID_EDIT_LOCK, "lock", 32);

	manager->RemoveIcon(ID_EDIT_UNLOCKALL);
	SetIcon(manager, ID_EDIT_UNLOCKALL, "lock_open", 16);
	SetIcon(manager, ID_EDIT_UNLOCKALL, "lock_open", 32);

	manager->RemoveIcon(ID_TOOLS_GC);
	SetIcon(manager, ID_TOOLS_GC, "recycle", 16);
	SetIcon(manager, ID_TOOLS_GC, "recycle", 32);

	manager->RemoveIcon(ID_TOOLS_EXECUTESCRIPT);
	SetIcon(manager, ID_TOOLS_EXECUTESCRIPT, "script_go", 16);
	SetIcon(manager, ID_TOOLS_EXECUTESCRIPT, "script_go", 32);

	manager->RemoveIcon(ID_VIEW_REPORT);
	SetIcon(manager, ID_VIEW_REPORT, "report", 16);
	SetIcon(manager, ID_VIEW_REPORT, "report", 32);

	manager->RemoveIcon(ID_VIEW_PROPERTIES);
	SetIcon(manager, ID_VIEW_PROPERTIES, "table", 16);
	SetIcon(manager, ID_VIEW_PROPERTIES, "table", 32);

	manager->RemoveIcon(ID_SCRIPT_LINENUMBERS);
	SetIcon(manager, ID_SCRIPT_LINENUMBERS, "text_list_numbers", 16);
	SetIcon(manager, ID_SCRIPT_LINENUMBERS, "text_list_numbers", 32);

	manager->RemoveIcon(ID_VIEW_STARTPAGE);
	SetIcon(manager, ID_VIEW_STARTPAGE, "world", 16);
	SetIcon(manager, ID_VIEW_STARTPAGE, "world", 32);

	manager->RemoveIcon(ID_TOOLS_REPORTCRASHES);
	SetIcon(manager, ID_TOOLS_REPORTCRASHES, "bug_error", 16);
	SetIcon(manager, ID_TOOLS_REPORTCRASHES, "bug_error", 32);

	manager->RemoveIcon(ID_TOOLS_REPORTABUSE);
	SetIcon(manager, ID_TOOLS_REPORTABUSE, "shield", 16);
	SetIcon(manager, ID_TOOLS_REPORTABUSE, "shield", 32);

	manager->RemoveIcon(ID_FORMAT_UNGROUP);
	SetIcon(manager, ID_FORMAT_UNGROUP, "ungroup", 16);
	SetIcon(manager, ID_FORMAT_UNGROUP, "ungroup", 32);

	manager->RemoveIcon(ID_FORMAT_GROUP);
	SetIcon(manager, ID_FORMAT_GROUP, "group", 16);
	SetIcon(manager, ID_FORMAT_GROUP, "group", 32);
}

namespace RBX
{
	template <>
	template <>
	inline boost::shared_ptr<Hat> __cdecl Creatable<Instance>::create<Hat>()
	{
		return boost::shared_ptr<Hat>(new Hat(), Creatable<Instance>::Deleter());
	}
}

boost::shared_ptr<RBX::DataModel> getActiveDataModel() throw();

// Sets the fill color from the toolbar color selector.
void CMainFrame::OnColorSelector(NMHDR* notification, LRESULT* result)
{
	CRobloxControlColorSelector* control =
	    static_cast<CRobloxControlColorSelector*>(reinterpret_cast<NMXTPCONTROL*>(notification)->pControl);
	G3D::Color3uint8 color;
	color.r = GetRValue(control->GetColor());
	color.g = GetGValue(control->GetColor());
	color.b = GetBValue(control->GetColor());
	RBX::FillTool::color.set(RBX::BrickColor::closest(color));
	if (getActiveDataModel())
	{
		RBX::DataModel::Lock lock(getActiveDataModel());
		RBX::Verb* verb = getActiveDataModel()->getVerb("FillTool");
		verb->doIt(getActiveDataModel().get());
	}
	*result = TRUE;
}

// mfc-noinline-pcxstr: CSimpleStringT::operator PCXSTR is called out of line (mfc90).

bool silentCrashReport;

// Set by MainLogManager construction and cleared during its destruction.
MainLogManager* mainLogManager = 0;

CString __stdcall logDirectory()
{
	std::string directory = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
	return directory.c_str();
}

inline CrashReporter::CrashReporter()
{
	singleton = this;
}

// Configures crash dump settings, including the dump path, app name and version.
RobloxCrashReporter::RobloxCrashReporter(const char* pathToMinidump, const char* appName, MINIDUMP_TYPE minidumpType)
{
	controls.minidumpType = minidumpType;
	controls.actionToTake = 0xc;
	strcpy(controls.pathToMinidump, pathToMinidump);
	strcpy(controls.appName, appName);
	CVersionInfo info;
	info.Load(ATL::_AtlBaseModule.GetModuleInstance());
	CString version = info.GetFileVersionAsString();
	strcpy(controls.appVersion, version);
}

// Writes the crash dump, then shows one apology message unless running silently.
LONG RobloxCrashReporter::ProcessException(EXCEPTION_POINTERS* ExceptionInfo)
{
	LONG result = CrashReporter::ProcessException(ExceptionInfo);
	static bool messageShown = silentCrashReport;
	if (!messageShown)
	{
		messageShown = true;
		MessageBoxA(
		    NULL, "An unexpected error occurred and ROBLOX needs to quit.  We're sorry!", "ROBLOX Crash", MB_OK);
	}
	return result;
}

std::string MoveRelative(const char* fileName, std::string folder);

// Closes the thread's log and moves it to the error or archive folder.
LogManager::~LogManager()
{
	if (log)
	{
		std::string path(log->logFile);
		RBX::Log::Severity severity = log->worstSeverity;
		delete log;
		log = 0;
		if (severity == RBX::Log::Error)
			MoveRelative(path.c_str(), "error\\");
		else
			MoveRelative(path.c_str(), "archive\\");
	}
}

extern bool loggingEnabled;

// Returns the log, creating it on first use if logging is enabled.
RBX::Log* LogManager::getLog()
{
	if (!loggingEnabled)
		return 0;
	if (!log)
		log = new RBX::Log(getLogPath().c_str(), name.c_str());
	return log;
}

MainLogManager* LogManager::getMainLogManger()
{
	return mainLogManager;
}

ATL::CPath LogManager::GetLogPath() const
{
	std::string result = RBX::FileSystem::getUserAppDataDirectory(true, "logs");
	return result.c_str();
}

// True if any crash dump files are waiting in the log folder.
bool MainLogManager::hasCrashLogs() const
{
	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				return true;
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return false;
}

// Moves a file into a subfolder next to it, creating the folder.
std::string MoveRelative(const char* fileName, std::string folder)
{
	ATL::CPath dir(fileName);
	dir.RemoveFileSpec();
	dir.Append(folder.c_str());
	if (!dir.FileExists())
		_mkdir(dir);
	ATL::CPath file(fileName);
	file.StripPath();
	dir.Append(file);
	if (!MoveFile(fileName, dir))
		DeleteFile(fileName);
	return std::string(dir);
}

// Moves crash dumps into the archive and returns their new paths.
std::vector<std::string> MainLogManager::archiveCrashLogs()
{
	std::vector<std::string> result;

	ATL::CPath path = GetLogPath();
	path.AddBackslash();

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.dmp", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				result.push_back(MoveRelative(path + FindFileData.cFileName, "archive\\"));

				std::string wildCard = FindFileData.cFileName;
				wildCard = wildCard.substr(0, 9) + "*.*";

				WIN32_FIND_DATA FindOtherFileData;
				HANDLE hFindOther = FindFirstFile(path + wildCard.c_str(), &FindOtherFileData);
				if (hFindOther != INVALID_HANDLE_VALUE)
				{
					do
					{
						if (!(FindOtherFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
						{
							result.push_back(MoveRelative(path + FindOtherFileData.cFileName, "archive\\"));
						}
					} while (FindNextFile(hFindOther, &FindOtherFileData));
				}
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	return result;
}

// Builds a log file path from the session id and a suffix.
std::string MainLogManager::MakeLogFileName(const char* suffix)
{
	ATL::CPath path = GetLogPath();

	std::string fileName = "log_";
	fileName += logIdentity;

	fileName.erase(12);
	fileName.erase(4, 3);
	fileName += suffix;
	fileName += ".txt";

	path.Append(fileName.c_str());

	return (LPCSTR)path;
}

// Prints an event to standard out with a severity matching its type.
void LogManager::ReportEvent(WORD type, const char* message)
{
	switch (type)
	{
	case EVENTLOG_SUCCESS:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_ERROR_TYPE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	case EVENTLOG_INFORMATION_TYPE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_AUDIT_SUCCESS:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, "%s", message);
		break;
	case EVENTLOG_AUDIT_FAILURE:
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "%s", message);
		break;
	}
}

// Logs a failed assertion and optionally asks the user what to do.
bool MainLogManager::handleDebugAssert(const char* expression, const std::string& message, const char* filename,
    int lineNumber, bool& ignoreAlways, bool useGuiPrompt)
{
	CString eventMessage;
	if (message.length() > 0)
	{
		eventMessage.Format(
		    "Assertion failed: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber);
	}
	else
	{
		eventMessage.Format("Assertion failed: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_WARNING_TYPE, eventMessage);

	return false;
}

// Formats a G3D assertion failure into a message and reports it.
bool MainLogManager::handleG3DFailure(const char* expression, const std::string& message, const char* filename,
    int lineNumber, bool& ignoreAlways, bool useGuiPrompt)
{
	CString eventMessage;
	if (message.length() > 0)
	{
		eventMessage.Format(
		    "G3D Error: %s\n\nMessage: %s\n\n%s(%d)", expression, message.c_str(), filename, lineNumber);
	}
	else
	{
		eventMessage.Format("G3D Error: %s\n%s(%d)", expression, filename, lineNumber);
	}
	ReportEvent(EVENTLOG_ERROR_TYPE, eventMessage);

	// Crash on purpose so the crash reporter writes a dump.
	int* p = NULL;
	*p = p[1];

	return false;
}

const char* currentThreadName();

LogManager::LogManager(const char* label) : log(0), threadId(GetCurrentThreadId()), name(label) {}

ThreadLogManager::ThreadLogManager() : LogManager(currentThreadName()) {}

namespace
{
	boost::thread_specific_ptr<ThreadLogManager>* threadLogs;
	boost::once_flag threadLogsOnce = BOOST_ONCE_INIT;

	void initializeThreadLogs()
	{
		static boost::thread_specific_ptr<ThreadLogManager> storage;
		threadLogs = &storage;
	}
}

// Returns the calling thread's log manager, creating it on first use.
ThreadLogManager* currentThreadLogManager()
{
	boost::call_once(initializeThreadLogs, threadLogsOnce);
	ThreadLogManager* manager = threadLogs->get();
	if (!manager)
	{
		manager = new ThreadLogManager;
		threadLogs->reset(manager);
	}
	return manager;
}

// Formats an HRESULT with file and line and sends it to the status log.
void __cdecl reportWorkspaceHResult(int severity, HRESULT code, const char* file, int line)
{
	COleException error;
	char buffer[1024];
	error.m_sc = code;
	error.COleException::GetErrorMessage(buffer, 1024, 0);
	CStringA message;
	message.Format("HRESULT = %d: %s\n%s(%d)", code, buffer, file, line);
	LogManager::ReportEvent(static_cast<WORD>(severity), message);
}

// Returns this session's main log file path.
std::string MainLogManager::getLogPath()
{
	CString directory = logDirectory();
	std::string filename("log_");
	filename += logIdentity;
	filename.erase(12, std::string::npos);
	filename.erase(4, 3);
	filename += ".txt";
	const char* text = filename.c_str();
	char* buffer = directory.GetBuffer(CString::StringLength(text) + directory.GetLength() + 1);
	PathAppendA(buffer, text);
	directory.ReleaseBuffer();
	return std::string(static_cast<const char*>(directory));
}

// Returns the main log or the current thread's own log.
RBX::Log* MainLogManager::provideLog()
{
	if (GetCurrentThreadId() == threadId)
		return LogManager::getLog();
	return currentThreadLogManager()->getLog();
}

// Reports a pure virtual call and then crashes deliberately.
void __cdecl purecallHandler()
{
	CString eventMessage;
	eventMessage.Format("Pure Call Error");
	LogManager::ReportEvent(EVENTLOG_ERROR_TYPE, eventMessage);

	int* p = NULL;
	*p = p[1];
}

// Adds the thread name and id to the main log file name.
std::string ThreadLogManager::getLogPath()
{
	std::string result = mainLogManager->getLogPath();
	CString suffix;
	suffix.Format("_%s_%d", name.c_str(), threadId);
	result.insert(result.size() - 4, static_cast<const char*>(suffix));
	return result;
}

void LogManager::ReportException(const std::exception& error)
{
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, error.what());
}

// Reports an HRESULT with its message, file and line.
void LogManager::ReportEvent(WORD type, HRESULT hr, const char* file, int line)
{
	COleException exception;
	exception.m_sc = hr;
	char message[1024];
	exception.GetErrorMessage(message, 1024);

	CString text;
	text.Format("HRESULT = %d: %s\n%s(%d)", hr, message, file, line);
	ReportEvent(type, text);
}

HRESULT LogManager::ReportCOMError(const GUID& guid, const char* message, HRESULT hr)
{
	ReportEvent(EVENTLOG_ERROR_TYPE, message);
	return AtlReportError(guid, message, GUID_NULL, hr);
}

HRESULT LogManager::ReportExceptionAsCOMError(const GUID& guid, const std::exception& e)
{
	return ReportCOMError(guid, e.what(), S_OK);
}

bool loggingEnabled = true;

// Moves the G3D log to the error or archive folder at shutdown.
MainLogManager::~MainLogManager()
{
	if (G3D::Log::common())
	{
		std::string path = G3D::Log::getCommonLogFilename();
		delete G3D::Log::common();
		if (RBX::Log::aggregateWorstSeverity == RBX::Log::Error)
			MoveRelative(path.c_str(), "error\\");
		else
			MoveRelative(path.c_str(), "archive\\");
	}
	::mainLogManager = 0;
}

// Assigns a session id, trims old logs and starts the G3D log.
MainLogManager::MainLogManager(const char* productName) : LogManager(productName)
{
	RBX::Guid::generateGUID(logIdentity);
	CullLogs("\\", 32);
	CullLogs("error\\", 32);
	CullLogs("archive\\", 32);

	std::string path = getLogPath();
	path.erase(path.size() - 4);
	path += "_G3D.txt";
	new G3D::Log(path);

	::mainLogManager = this;
	RBX::Log::setLogProvider(this);
	G3D::setAssertionHook(handleDebugAssert);
	G3D::setFailureHook(handleG3DFailure);
	_set_purecall_handler(purecallHandler);
}

// Starts the crash dump reporter.
void MainLogManager::startCrashReporter()
{
	std::string appName("log_");
	appName += logIdentity;
	appName.erase(12, std::string::npos);
	appName.erase(4, 3);
	crashReporter.reset(new RobloxCrashReporter(GetLogPath(), appName.c_str(), MiniDumpWithDataSegs));
	crashReporter->Start();
}

namespace
{
	// Finds the first file created after the given one.
	struct DateCompare
	{
		ATL::CFileTime fileTime;

		DateCompare(const WIN32_FIND_DATA& data) : fileTime(data.ftCreationTime) {}

		bool operator()(WIN32_FIND_DATA data) const { return fileTime < ATL::CFileTime(data.ftCreationTime); }
	};
}

// Deletes the oldest files in a log folder beyond a maximum count.
void MainLogManager::CullLogs(const char* folder, int maxLogs)
{
	ATL::CPath path = GetLogPath();
	path.Append(folder);
	path.AddBackslash();

	std::list<WIN32_FIND_DATA> files;

	WIN32_FIND_DATA FindFileData;
	HANDLE hFind = FindFirstFile(path + "*.*", &FindFileData);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			{
				files.insert(std::find_if(files.begin(), files.end(), DateCompare(FindFileData)), FindFileData);
			}
		} while (FindNextFile(hFind, &FindFileData));
	}

	std::list<WIN32_FIND_DATA>::iterator iter = files.begin();
	for (size_t i = maxLogs; i < files.size(); ++i)
	{
		DeleteFile(path + iter->cFileName);
		++iter;
	}
}

IMPLEMENT_DYNCREATE(CRobloxDoc, CDocument)

// INFERRED: handler names follow the command's menu or toolbar text.
BEGIN_MESSAGE_MAP(CRobloxDoc, CDocument)
ON_COMMAND(ID_FILE_SAVESELECTIONASMODEL, OnFileSaveSelectionAsModel)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVESELECTIONASMODEL, OnUpdateHasSelection)
ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, OnUpdateEditUndo)
ON_COMMAND(ID_EDIT_REDO, OnEditRedo)
ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, OnUpdateEditRedo)
ON_COMMAND(ID_FILE_PUBLISHASPLACE, OnFilePublishAsPlace)
ON_UPDATE_COMMAND_UI(ID_FILE_PUBLISHASPLACE, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(ID_FILE_PUBLISHSELECTION, OnUpdateHasSelection)
ON_COMMAND(ID_FILE_PUBLISHSELECTION, OnFilePublishSelectionToRoblox)
ON_NOTIFY(0x64, ID_COMMANDLINE, OnExecuteCommandLine)
ON_UPDATE_COMMAND_UI(ID_COMMANDLINE, OnUpdateAlwaysEnable)
ON_COMMAND(ID_RUN_PAUSE, OnRunPause)
ON_UPDATE_COMMAND_UI(ID_RUN_PAUSE, OnUpdateRunPause)
ON_COMMAND(ID_RUN_RESET, OnRunReset)
ON_UPDATE_COMMAND_UI(ID_RUN_RESET, OnUpdateRunReset)
ON_COMMAND(ID_RUN_RUN, OnRunRun)
ON_UPDATE_COMMAND_UI(ID_RUN_RUN, OnUpdateRunRun)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_GAMETIME, OnUpdateIndicatorGameTime)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_FPS, OnUpdateIndicatorFps)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_DUTYCYCLE, OnUpdateIndicatorDutyCycle)
ON_UPDATE_COMMAND_UI(ID_TOOLS_GC, OnUpdateToolsGc)
ON_COMMAND(ID_TOOLS_GC, OnToolsGc)
ON_UPDATE_COMMAND_UI(ID_SCRIPTTHREADS, OnUpdateScriptThreads)
ON_UPDATE_COMMAND_UI(ID_SCRIPTMEMORY, OnUpdateScriptMemory)
ON_COMMAND(ID_TOOLS_EXECUTESCRIPT, OnToolsExecuteScript)
ON_UPDATE_COMMAND_UI(ID_TOOLS_EXECUTESCRIPT, OnUpdateAlwaysEnable)
ON_COMMAND(ID_INSERT_LDRAWFILE, OnInsertLDrawFile)
ON_UPDATE_COMMAND_UI(ID_INSERT_LDRAWFILE, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(ID_INSERT_INTOFROMFILE, OnUpdateAlwaysEnable)
ON_COMMAND(ID_INSERT_INTOFROMFILE, OnInsertIntoFromFile)
ON_COMMAND(ID_TOOLS_REPORTABUSE, OnToolsReportAbuse)
ON_UPDATE_COMMAND_UI(ID_TOOLS_REPORTABUSE, OnUpdateToolsReportAbuse)
ON_COMMAND(ID_TEST_PLAYSOLO, OnToolsTestPlaySolo)
ON_UPDATE_COMMAND_UI(ID_TEST_PLAYSOLO, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(ID_TEST_STARTSERVER, OnUpdateAlwaysEnable)
ON_COMMAND(ID_TEST_STARTSERVER, OnToolsTestStartServer)
ON_COMMAND(ID_TEST_STARTPLAYER, OnToolsTestStartPlayer)
ON_UPDATE_COMMAND_UI(ID_TEST_STARTPLAYER, OnUpdateAlwaysEnable)
END_MESSAGE_MAP()

// Saves the place to a temporary test file and returns its path.
static CString copyDocument(CRobloxDoc* doc, const char* suffix)
{
	CString result;
	GetShortPathNameA(
	    RBX::FileSystem::getUserAppDataDirectory(true, "Test").c_str(), result.GetBuffer(MAX_PATH), MAX_PATH);
	result.ReleaseBuffer();
	result += suffix;
	result += ".rbxl";
	if (doc->workspace->SaveToFile(ATL::CComBSTR(result)) != S_OK)
		throw std::runtime_error("Failed to copy document");
	return result;
}

// Starts another copy of the program on a file with extra arguments.
static void launch(const char* first, const char* second)
{
	CString folder;
	if (SHGetFolderPathA(NULL, CSIDL_COMMON_DOCUMENTS, NULL, 0, folder.GetBuffer(MAX_PATH)) != S_OK)
		throw std::runtime_error("Unable to get common document folder");
	folder.ReleaseBuffer();
	CString executable;
	CWinApp* app = afxCurrentWinApp;
	AfxGetModuleShortFileName(app->m_hInstance, executable);
	CString args;
	if (first)
		args += first;
	if (second)
		args += second;
	CWinThread* thread = AfxGetThread();
	CWnd* main = thread ? thread->GetMainWnd() : NULL;
	if ((UINT_PTR)ShellExecuteA(main->m_hWnd, "open", executable, args, folder, SW_SHOW) <= 32)
		throw std::runtime_error("ShellExecute failed");
}

// False on a network client that is not also the server.
inline bool canSaveDocument(RBX::DataModel* model)
{
	if (RBX::Network::Players::clientIsPresent(model, true) && !RBX::Network::Players::serverIsPresent(model, true))
		return false;
	return true;
}

CRobloxDoc::CRobloxDoc() : workspace(0) {}

// DeleteContents owns the workspace/verb cleanup before destruction.
CRobloxDoc::~CRobloxDoc()
{
}

// Returns the workspace's data model, or null.
boost::shared_ptr<RBX::DataModel> CRobloxDoc::getDataModel()
{
	if (workspace)
		return workspace->getDataModel();
	return boost::shared_ptr<RBX::DataModel>();
}

inline RBX::VerbContainer* workspaceVerbs(RBX::Workspace* root)
{
	return root;
}

RBX::VerbContainer* CRobloxDoc::getVerbContainer()
{
	return workspaceVerbs(getDataModel()->getWorkspace());
}

// Common update handler used by several document commands.
void CRobloxDoc::OnUpdateAlwaysEnable(CCmdUI* ui)
{
	ui->Enable(TRUE);
}

inline RBX::RunService* documentRunService(const boost::shared_ptr<RBX::DataModel>& model)
{
	return model ? model->create<RBX::RunService>() : 0;
}

// Invoke undo under the document model lock.
void CRobloxDoc::OnEditUndo()
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	model->create<RBX::ChangeHistoryService>()->unplay();
}

// Redo the next recorded change.
void CRobloxDoc::OnEditRedo()
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	model->create<RBX::ChangeHistoryService>()->play();
}

// Original undo/redo command captions and availability.
void CRobloxDoc::OnUpdateEditUndo(CCmdUI* ui)
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	RBX::ChangeHistoryService* history = model->create<RBX::ChangeHistoryService>();
	std::string name;
	ui->Enable(history->queryUnplay(name, 0));
	CString caption;
	caption.Format(IDS_UNDO_FORMAT, name.c_str());
	ui->SetText(caption);
}

// Enables Redo and puts the action's name in its caption.
void CRobloxDoc::OnUpdateEditRedo(CCmdUI* ui)
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	RBX::ChangeHistoryService* history = model->create<RBX::ChangeHistoryService>();
	std::string name;
	ui->Enable(history->queryPlay(name, 0));
	CString caption;
	caption.Format(IDS_REDO_FORMAT, name.c_str());
	ui->SetText(caption);
}

// Enable command when selection has entries.
void CRobloxDoc::OnUpdateHasSelection(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::Selection* selected = RBX::ServiceProvider::create<RBX::Selection>(workspace->getDataModel().get());
	ui->Enable(selected->selection->size() > 0);
}

// Pause is available while simulation runs.
void CRobloxDoc::OnUpdateRunPause(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::RunService>()->getRunState() == RBX::RS_RUNNING);
}

// Stop is available for local simulation without a local player.
void CRobloxDoc::OnUpdateRunReset(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunState state = getDataModel()->create<RBX::RunService>()->getRunState();
	bool player = RBX::Network::Players::findLocalPlayer(getDataModel().get()) != 0;
	ui->Enable(state && !player);
}

// Run is unavailable for remote clients or an active simulation.
void CRobloxDoc::OnUpdateRunRun(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunService* state = getDataModel()->create<RBX::RunService>();
	bool client = RBX::Network::Players::clientIsPresent(getDataModel().get(), true);
	ui->Enable(!client && state->getRunState() != RBX::RS_RUNNING);
}

// Original status bar game-time and frame-rate updates.
void CRobloxDoc::OnUpdateIndicatorGameTime(CCmdUI* ui)
{
	if (getDataModel())
	{
		char text[32];
		{
			RBX::DataModel::Lock lock(workspace->getDataModel());
			sprintf(text, "t %.4g", getDataModel()->getGameTime());
		}
		ui->SetText(text);
	}
}

// Shows the frame rate in the status bar.
void CRobloxDoc::OnUpdateIndicatorFps(CCmdUI* ui)
{
	if (getDataModel())
	{
		char text[32];
		RBX::DataModel::Lock lock(workspace->getDataModel());
		sprintf(text, "%.3gfps", getDataModel()->getFrameRate());
		ui->SetText(text);
	}
}

inline bool RBX::ScriptContext::hasState() const
{
	return globalState != 0;
}

// Enable script operations when a Lua state exists.
void CRobloxDoc::OnUpdateToolsGc(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	ui->Enable(context && context->hasState());
}

// Display active script thread count.
void CRobloxDoc::OnUpdateScriptThreads(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	if (context && context->allocator)
	{
		char text[32];
		sprintf(text, "%d threads", context->getThreadCount());
		ui->SetText(text);
		ui->Enable(TRUE);
	}
	else
	{
		ui->SetText("");
		ui->Enable(FALSE);
	}
}

// Display simulation duty cycle.
void CRobloxDoc::OnUpdateIndicatorDutyCycle(CCmdUI* ui)
{
	if (getDataModel())
	{
		RBX::DataModel::Lock lock(workspace->getDataModel());
		double value = getDataModel()->getDutyCycle() * 100.0;
		char text[32];
		sprintf(text, "%.3g%%", value);
		ui->SetText(text);
	}
}

// Display script allocator heap usage.
void CRobloxDoc::OnUpdateScriptMemory(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	if (context && context->allocator)
	{
		size_t bytes, blocks;
		context->allocator->getHeapStats(bytes, blocks);
		std::string text = RBX::Log::formatMem(bytes);
		ui->SetText(text.c_str());
		ui->Enable(TRUE);
	}
	else
	{
		ui->SetText("");
		ui->Enable(FALSE);
	}
}

// Collect Lua garbage and report allocator and thread totals.
void CRobloxDoc::OnToolsGc()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	if (context && context->allocator)
	{
		context->gc();
		size_t bytes, blocks;
		context->allocator->getHeapStats(bytes, blocks);
		std::string heap = RBX::Log::formatMem(bytes);
		unsigned int threads = context->getThreadCount();
		RBX::StandardOut::singleton()->print(
		    RBX::MESSAGE_INFO, "Script heap %s (%d blocks), %d threads", heap.c_str(), blocks, threads);
	}
}

// Enable abuse reporting when the players service supports it.
void CRobloxDoc::OnUpdateToolsReportAbuse(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::Network::Players>()->canReportAbuse() != 0);
}

// Save selected instances to a model file.
void CRobloxDoc::OnFileSaveSelectionAsModel()
{
	CString filter;
	filter.LoadString(IDS_MODELFILTER);
	CFileDialog dialog(FALSE, "rbxm", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		ATL::CComBSTR filename((LPCSTR)dialog.GetPathName());
		workspace->SaveSelectionToFile(filename);
	}
}

// Open native publish dialogs.
void CRobloxDoc::OnFilePublishAsPlace()
{
	CPublishAsPlaceDialog dialog(workspace, 0);
	dialog.DoModal();
}

void CRobloxDoc::OnFilePublishSelectionToRoblox()
{
	CSaveModelToRobloxDialog dialog(workspace, 0);
	dialog.DoModal();
}

// Show the in-game abuse report dialog.
void CRobloxDoc::OnToolsReportAbuse()
{
	CRobloxDHtmlDialog dialog(0x7b, applicationBaseUrl() + "/AbuseReport/InGameChat.aspx", 0);
	dialog.SetExternalDispatch(workspace);
	dialog.DoModal();
}

// Launches a copy of the place in Play Solo mode.
void CRobloxDoc::OnToolsTestPlaySolo()
{
	try
	{
		launch(
		    copyDocument(this, "Visit"), (" -script \"loadfile('" + applicationBaseUrl() + "/game/visit.ashx')()\""));
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what(), MB_OK, 0);
	}
}

// Launches a test server for a copy of the place.
void CRobloxDoc::OnToolsTestStartServer()
{
	try
	{
		launch(copyDocument(this, "Server"),
		    (" -script \"loadfile('" + applicationBaseUrl() + "/game/gameserver.ashx')(0, 53640)\""));
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what(), MB_OK, 0);
	}
}

// Launches a test player that joins the local server.
void CRobloxDoc::OnToolsTestStartPlayer()
{
	try
	{
		launch(
		    NULL, (" -script \"loadfile('" + applicationBaseUrl() + "/game/join.ashx?UserID=0&serverPort=53640')()\""));
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what(), MB_OK, 0);
	}
}

// Stop simulation, restore the saved place and rebuild joints.
void CRobloxDoc::OnRunReset()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	if (getDataModel()->create<RBX::RunService>()->getRunState() != RBX::RS_NORMAL)
	{
		documentRunService(getDataModel())->setRunState(RBX::RS_NORMAL);
		getDataModel()->clearContents();
		SerializerV2::load(savedState.get(), getDataModel().get());
		getDataModel()->getWorkspace()->joinAllHack();
		savedState.reset();
	}
}

// Insert a model file into the current place.
void CRobloxDoc::OnInsertIntoFromFile()
{
	CString filter;
	filter.LoadString(IDS_MODELFILTER);
	CFileDialog dialog(TRUE, "rbxm", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		std::ifstream input(dialog.GetPathName(), std::ios::in | std::ios::binary);
		RBX::DataModel::Lock lock(workspace->getDataModel());
		workspace->insert(input, true);
	}
}

// Pause the current simulation.
void CRobloxDoc::OnRunPause()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	documentRunService(getDataModel())->setRunState(RBX::RS_PAUSED);
}

// Snapshot before entering play, then start simulation.
void CRobloxDoc::OnRunRun()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	if (getDataModel()->create<RBX::RunService>()->getRunState() == RBX::RS_NORMAL)
	{
		savedState.reset(SerializerV2::newRootElement());
		getDataModel()->writeChildren(savedState.get());
	}
	documentRunService(getDataModel())->setRunState(RBX::RS_RUNNING);
}

// Preserve original save guard before calling MFC.
BOOL CRobloxDoc::DoSave(LPCTSTR path, BOOL replace)
{
	if (!canSaveDocument(workspace->getDataModel().get()))
		return FALSE;
	return CDocument::DoSave(path, replace);
}

// Save through the native COM workspace.
BOOL CRobloxDoc::OnSaveDocument(LPCTSTR path)
{
	if (!canSaveDocument(workspace->getDataModel().get()))
		return FALSE;
	if (workspace->SaveToFile(ATL::CComBSTR(path)) != 0)
		return FALSE;
	SetModifiedFlag(FALSE);
	return TRUE;
}

// Reject cached paths, then load and enable history.
BOOL CRobloxDoc::OnOpenDocument(LPCTSTR path)
{
	{
		char folder[MAX_PATH];
		if (SHGetFolderPathA(0, CSIDL_INTERNET_CACHE, 0, 0, folder) == S_OK)
		{
			CString relative;
			char* buffer = relative.GetBuffer(MAX_PATH);
			BOOL result = PathRelativePathToA(buffer, folder, FILE_ATTRIBUTE_DIRECTORY, path, 0);
			relative.ReleaseBuffer();
			if (result)
			{
				bool inCache = relative.Left(2).Compare(".\\") == 0;
				if (inCache)
					return FALSE;
			}
		}
	}
	DeleteContents();
	initializeCommands();
	SetModifiedFlag(TRUE);
	try
	{
		std::ifstream input(path, std::ios::in | std::ios::binary);
		workspace->load(input);
		SetModifiedFlag(FALSE);
		RBX::DataModel::Lock lock(workspace->getDataModel());
		RBX::ChangeHistoryService* history = workspace->getDataModel()->create<RBX::ChangeHistoryService>();
		history->setEnabled(true);
		return TRUE;
	}
	catch (const std::exception& error)
	{
		LogManager::ReportException(error);
		ReportSaveLoadException(path, 0, FALSE, 0xf101);
		return FALSE;
	}
}

// Keep document and DataModel titles in sync.
void CRobloxDoc::SetTitle(LPCTSTR title)
{
	CDocument::SetTitle(title);
	if (workspace)
	{
		std::string name(title);
		workspace->getDataModel()->setName(name);
	}
}

// Query dirty state while holding the DataModel lock.
BOOL CRobloxDoc::IsModified()
{
	if (getDataModel())
	{
		RBX::DataModel::Lock lock(getDataModel());
		return getDataModel()->isDirty();
	}
	return FALSE;
}

// Synchronize MFC modification flag with native IDataState.
void CRobloxDoc::SetModifiedFlag(BOOL modified)
{
	m_bModified = modified;
	if (workspace)
		workspace->getDataModel()->setDirty(modified == TRUE);
}

void CRobloxDoc::OnCloseDocument()
{
	CDocument::OnCloseDocument();
}

// Deletes the verbs and tears down the data model on document close.
void CRobloxDoc::DeleteContents()
{
	{
		RBX::DataModel::Lock lock(getDataModel());
		std::vector<RBX::Verb*>::iterator it = ownedVerbs.begin();
		std::vector<RBX::Verb*>::iterator last = ownedVerbs.end();
		for (; it != last; ++it)
			delete *it;
		ownedVerbs.erase(ownedVerbs.begin(), ownedVerbs.end());
		standardVerbs.reset();
	}
	if (workspace)
	{
		workspace->cleanup();
		static_cast<IWorkspace*>(workspace)->Release();
		workspace = 0;
	}
	if (activeRobloxDoc == this)
		setActiveDocument(1, this);
	CDocument::DeleteContents();
}

// Creates a new place and its commands, reporting errors.
BOOL CRobloxDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	try
	{
		initializeCommands();
	}
	catch (std::exception& error)
	{
		LogManager::ReportException(error);
		AfxMessageBox("An error occured while creating the document", MB_ICONEXCLAMATION, 0);
		return FALSE;
	}
	SetModifiedFlag(FALSE);
	return TRUE;
}

inline const RBX::Name& RBX::Verb::getName() const
{
	return name;
}

// External verb ownership stays with its container.
void CRobloxDoc::bindExisting(UINT id, RBX::Verb* verb)
{
	if (verb)
	{
		const RBX::Name* name = &verb->getName();
		commandNames[static_cast<DWORD>(id)] = name;
	}
	else
	{
		const RBX::Name* name = &RBX::Name::getNullName();
		commandNames[static_cast<DWORD>(id)] = name;
	}
}

// Document also tracks the newly owned verb.
void CRobloxDoc::bindOwned(UINT id, RBX::Verb* verb)
{
	if (verb)
	{
		ownedVerbs.push_back(verb);
		commandNames[static_cast<DWORD>(id)] = &verb->getName();
	}
	else
	{
		const RBX::Name* name = &RBX::Name::getNullName();
		commandNames[static_cast<DWORD>(id)] = name;
	}
}

// Route mapped commands through the workspace verb container.
template<>
BOOL VerbBinder<CRobloxDoc, CDocument>::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info)
{
	if (code == 0 || code == -1)
	{
		std::map<UINT, const RBX::Name*>::iterator it = commandNames.find(id);
		if (it != commandNames.end() && it->second)
		{
			CRobloxDoc* doc = static_cast<CRobloxDoc*>(this);
			boost::shared_ptr<RBX::DataModel> model = doc->getDataModel();
			RBX::DataModel::Lock lock(model);
			const RBX::Name* name = it->second;
			RBX::VerbContainer* verbs = doc->getVerbContainer();
			RBX::Verb* verb = verbs ? verbs->getVerb(*name) : 0;
			if (verb)
			{
				if (code == 0)
				{
					try
					{
						verb->doIt(model ? static_cast<RBX::IDataState*>(model.get()) : 0);
					}
					catch (std::exception& error)
					{
						AfxMessageBox(error.what(), MB_OK, 0);
					}
				}
				else
				{
					CCmdUI* ui = static_cast<CCmdUI*>(extra);
					ui->Enable(verb->isEnabled() ? TRUE : FALSE);
					ui->SetCheck(verb->isChecked() ? 1 : 0);
				}
			}
			return TRUE;
		}
	}
	return CDocument::OnCmdMsg(id, code, extra, info);
}

// Imports an LDraw file by converting it to a Lua script and running it.
void CRobloxDoc::OnInsertLDrawFile()
{
	CString filter;
	filter.LoadString(IDS_LDRAWFILTER);
	CFileDialog dlg(TRUE, "ldr", 0, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, 0, 0, TRUE);
	if (dlg.DoModal() == IDOK)
	{
		RBX::LDraw2Lua::LDrawParser parser(dlg.GetPathName());
		std::ostringstream stream(std::ios_base::out);
		parser.parse(stream);
		stream.flush();
		try
		{
			RBX::DataModel::Lock request(workspace->getDataModel());
			RBX::Reflection::ValueCollection args;
			std::string script = stream.str();
			getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
			    RBX::Security::LocalGUI, script.c_str(), "LDraw", args);
		}
		catch (std::exception& e)
		{
			AfxMessageBox(e.what(), MB_ICONHAND);
		}
	}
}

static RBX::ContentProvider* contentProvider(RBX::DataModel* model)
{
	return model ? model->create<RBX::ContentProvider>() : NULL;
}

// Reads a local or content URL file and runs its contents.
int CRobloxDoc::loadFile(std::string path)
{
	if (RBX::ContentProvider::isUrl(path.c_str()))
		path = contentProvider(getDataModel().get())->getFile(RBX::ContentId(path.c_str()));
	CString contents;
	{
		CFile file(path.c_str(), CFile::modeRead);
		char buffer[0x1000];
		unsigned count;
		do
		{
			count = file.Read(buffer, 0xfff);
			buffer[count] = 0;
			contents += buffer;
		} while (count);
	}
	return loadFromString(std::string((const char*)contents));
}

// Runs a string as a Lua script in the data model.
int CRobloxDoc::loadFromString(std::string text)
{
	RBX::DataModel::Lock lock(getDataModel());
	RBX::Reflection::ValueCollection args;
	try
	{
		getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
		    RBX::Security::LocalGUI, text.c_str(), "Doc script", args);
		return 1;
	}
	catch (std::exception&)
	{
		return 0;
	}
}

// Runs the command bar text and keeps a ten-entry history.
void CRobloxDoc::OnExecuteCommandLine(NMHDR* header, LRESULT* result)
{
	CXTPControlComboBox* combo = static_cast<CXTPControlComboBox*>(reinterpret_cast<NMXTPCONTROL*>(header)->pControl);
	if (combo->GetType() != xtpControlComboBox)
		return;
	std::string script(combo->GetEditText());
	if (combo->FindString(-1, script.c_str()) == -1)
	{
		combo->InsertString(0, script.c_str());
		if (combo->GetCount() > 10)
			combo->DeleteItem(combo->GetCount() - 1);
	}
	combo->SetEnabled(FALSE);
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_OUTPUT, "> %s", script.c_str());
	try
	{
		if (RBX::ContentProvider::isUrl(script))
		{
			std::auto_ptr<std::istream> stream(RBX::ServiceProvider::create<RBX::ContentProvider>(getDataModel().get())
			        ->getContent(RBX::ContentId(script)));
			std::ostringstream buffer;
			boost::iostreams::copy(*stream, buffer, 4096);
			script = buffer.str();
		}
		RBX::DataModel::Lock lock(getDataModel());
		workspace->getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
		    RBX::Security::CmdLine, script.c_str(), "Cmd");
	}
	catch (std::exception&)
	{
	}
	combo->SetEnabled(TRUE);
	combo->GetEditCtrl()->SetSel(0, -1);
	combo->GetEditCtrl()->SetFocus();
	*result = 1;
}

// Pauses the game and asks whether to save a modified place.
BOOL CRobloxDoc::SaveModified()
{
	if (!workspace || !workspace->getDataModel())
		return TRUE;
	if (!IsModified())
		return TRUE;
	RBX::DataModel::Lock request(getDataModel());
	bool wasRunning =
	    RBX::ServiceProvider::create<RBX::RunService>(getDataModel().get())->getRunState() == RBX::RS_RUNNING;
	RBX::ServiceProvider::create<RBX::RunService>(getDataModel().get())->setRunState(RBX::RS_PAUSED);
	RBX::Visit* visit = RBX::ServiceProvider::find<RBX::Visit>(getDataModel().get());
	if (!visit || visit->getUploadUrl() == "NoVisit")
	{
		SetForegroundWindow(AfxGetMainWnd()->m_hWnd);
		return CDocument::SaveModified();
	}
	if (visit->getUploadUrl().size() == 0)
		return TRUE;
	FlashWindow(AfxGetMainWnd()->m_hWnd, FALSE);
	CUploadPlaceDialog dlg(workspace, 0);
	int result = dlg.DoModal() == IDOK;
	if (!result && wasRunning)
		RBX::ServiceProvider::create<RBX::RunService>(workspace->getDataModel().get())->setRunState(RBX::RS_RUNNING);
	return result;
}

CPublishAsPlaceDialog::CPublishAsPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/IDE/Upload.aspx", parent)
{
}

CSaveModelToRobloxDialog::CSaveModelToRobloxDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/UI/Save.aspx?type=Model", parent)
{
}

ActiveDocView::ActiveDocView()
{
	activeDocViews.insert(this);
}

ActiveDocView::~ActiveDocView()
{
	activeDocViews.erase(this);
}

CRobloxDoc* activeRobloxDoc = 0;
std::set<ActiveDocView*> activeDocViews;
boost::shared_ptr<RBX::DataModel> activeDocDataModel;

// Records or clears the active document and its data model.
void setActiveDocument(bool active, CRobloxDoc* document)
{
	boost::shared_ptr<RBX::DataModel> previous(activeDocDataModel);
	if (active)
	{
		activeRobloxDoc = document;
		activeDocDataModel = document->getDataModel();
	}
	else
	{
		if (document == activeRobloxDoc)
			activeRobloxDoc = NULL;
		if (document->getDataModel() == activeDocDataModel)
			activeDocDataModel.reset();
	}
	if (activeDocDataModel != previous)
	{
		for (std::set<ActiveDocView*>::iterator it = activeDocViews.begin(); it != activeDocViews.end(); ++it)
			(*it)->update(activeDocDataModel, previous);
	}
}

// Picks a Lua file and runs it.
void CRobloxDoc::OnToolsExecuteScript()
{
	CString filter;
	filter.LoadString(IDS_SCRIPTFILTER);
	CFileDialog dialog(TRUE, "lua", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter);
	if (dialog.DoModal() == IDOK)
		loadFile((const char*)dialog.GetPathName());
}

RBX::StandardVerbs::~StandardVerbs() {}

using namespace RBX;

class ReportAbuseVerb : public Verb
{
	CRobloxDoc* doc;

public:
	ReportAbuseVerb(CRobloxDoc* doc, VerbContainer* container) : Verb(container, "ReportAbuse"), doc(doc)
	{
	}

	virtual bool isEnabled() const;
	virtual void doIt(IDataState*);
};

void ReportAbuseVerb::doIt(IDataState*)
{
	::PostMessage(AfxGetApp()->m_pMainWnd->m_hWnd, WM_COMMAND, ID_TOOLS_REPORTABUSE, 0);
}

bool ReportAbuseVerb::isEnabled() const
{
	DataModel::Lock lock(doc->getDataModel());
	return doc->getDataModel()->create<Network::Players>()->canReportAbuse();
}

// Creates the COM workspace and registers all of the document's commands.
void CRobloxDoc::initializeCommands()
{
	HRESULT hr =
	    ATL::CComObject<CWorkspace>::CreateInstance(reinterpret_cast<ATL::CComObject<CWorkspace>**>(&workspace));
	if (hr == S_OK)
	{
	}
	else
		throw std::runtime_error("Unable to create CWorkspace");
	workspace->AddRef();
	boost::shared_ptr<DataModel> dm = workspace->getDataModel();
	DataModel::Lock lock(dm);
	{
		std::string documentName(m_strTitle);
		dm->setName(documentName);
	}
	standardVerbs.reset(new StandardVerbs(dm.get()));
	ownedVerbs.push_back(new ReportAbuseVerb(this, static_cast<VerbContainer*>(dm.get())));
	ownedVerbs.push_back(new ExitCommand(this, static_cast<VerbContainer*>(dm.get())));
	ownedVerbs.push_back(new FixedCameraCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraPanLeftCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraPanRightCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraTiltUpCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraTiltDownCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomInCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomOutCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraCenterCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomExtentsCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraModelViewCommand(workspace->getWorkspace()));
	bindExisting(ID_EDIT_CLEAR, &standardVerbs->deleteSelection);
	bindExisting(ID_EDIT_SELECT_ALL, &standardVerbs->selectAll);
	bindExisting(ID_EDIT_DUPLICATE, &standardVerbs->duplicate);
	bindExisting(ID_EDIT_UNLOCKALL, &standardVerbs->allCanSelect);
	bindExisting(ID_EDIT_LOCK, &standardVerbs->canNotSelect);
	bindExisting(ID_TOOLS_JOINSELECTEDBRICKS, &standardVerbs->join);
	bindExisting(ID_TOOLS_FORCEASSERTION, &standardVerbs->forceAssertion);
	bindExisting(ID_TOOLS_ENGINESTATS, &standardVerbs->engineStats);
	{
		const Name& name = Name::lookup("Group");
		commandNames[ID_FORMAT_GROUP] = &name;
	}
	{
		const Name& name = Name::lookup("UnGroup");
		commandNames[ID_FORMAT_UNGROUP] = &name;
	}
	{
		const Name& name = Name::lookup("WeldSelection");
		commandNames[ID_FORMAT_GLUETOWELDS] = &name;
	}
	{
		const Name& name = Name::lookup("SnapSelection");
		commandNames[ID_FORMAT_WELDTOSNAPS] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionRotate");
		commandNames[ID_FORMAT_ROTATE] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionTilt");
		commandNames[ID_FORMAT_TILT] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionUpBrick");
		commandNames[ID_SELECTION_UPBRICK] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionUpPlate");
		commandNames[ID_SELECTION_UPPLATE] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionDown");
		commandNames[ID_SELECTION_DOWN] = &name;
	}
	bindExisting(ID_FORMAT_SETMODELFRONT, &standardVerbs->toolModelSetFront);
	bindExisting(ID_FORMAT_SETMODELPRIMARYPART, &standardVerbs->toolModelSetPrimaryPart);
	bindOwned(ID_EDIT_CUT, new CutVerb(dm.get()));
	bindOwned(ID_EDIT_COPY, new CopyVerb(dm.get()));
	bindOwned(ID_EDIT_PASTE, new PasteVerb(dm.get(), false));
	bindOwned(ID_EDIT_PASTEINTO, new PasteVerb(dm.get(), true));
	bindOwned(ID_INSERT_DECAL, new InsertDecal(dm.get(), "InsertDecal"));
	bindOwned(ID_INSERT_TEXTURE, new InsertTexture(dm.get()));
	bindOwned(ID_INSERT_OBJECT, new InsertObject(dm.get()));
	bindOwned(ID_INSERT_SERVICE, new InsertService(dm.get()));
	bindExisting(ID_INSERT_CLEARSTARTERPACK, &standardVerbs->clearStarterpack);
	bindExisting(ID_INSERT_CLEARBACKPACK, &standardVerbs->clearBackpack);
	{
		const Name& name = Name::lookup("FillTool");
		commandNames[ID_TOOL_FILLCOLOR] = &name;
	}
	const Name& name = Name::lookup("DropperTool");
	commandNames[ID_TOOL_PICKCOLOR] = &name;
	bindExisting(ID_TOOL_DRAG, &standardVerbs->toolArrow);
	bindExisting(ID_TOOL_RESIZE, &standardVerbs->toolResize);
	bindExisting(ID_TOOL_MOVE, &standardVerbs->toolAxisMove);
	bindExisting(ID_TOOL_LOCK, &standardVerbs->toolLock);
	bindExisting(ID_TOOL_ANCHOR, &standardVerbs->toolAnchor);
	bindExisting(ID_TOOL_GLUESURFACE, &standardVerbs->toolGlue);
	bindExisting(ID_TOOL_SMOOTHSURFACE, &standardVerbs->toolFlat);
	bindExisting(ID_TOOL_WELDSURFACE, &standardVerbs->toolWeld);
	bindExisting(ID_TOOL_STUDS, &standardVerbs->toolStuds);
	bindExisting(ID_TOOL_INLET, &standardVerbs->toolInlet);
	bindExisting(ID_TOOL_MOTORSURFACE, &standardVerbs->toolRightMotor);
	bindExisting(ID_TOOL_HINGESURFACE, &standardVerbs->toolHinge);
}

IMPLEMENT_DYNCREATE(CBrowserFrameWnd, CXTPFrameWnd)

BEGIN_MESSAGE_MAP(CBrowserFrameWnd, CFrameWnd)
ON_WM_DESTROY()
ON_WM_CREATE()
ON_WM_NCDESTROY()
END_MESSAGE_MAP()

// drop the frame's menu and give the pane a clean (borderless, no client edge) look.
int CBrowserFrameWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	CMenu* menu = GetMenu();
	if (menu && ::IsMenu(menu->m_hMenu))
	{
		menu->DestroyMenu();
		SetMenu(NULL);
	}
	CWnd* pane = GetDescendantWindow(m_hWnd, AFX_IDW_PANE_FIRST, TRUE);
	pane->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);
	pane->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
	return 0;
}

inline CNullDoc::CNullDoc() {}

IMPLEMENT_DYNCREATE(CNullDoc, CDocument)

void CNullDoc::OnUpdateDisabledCommand(CCmdUI* command)
{
	command->Enable(FALSE);
}

BOOL CNullDoc::IsModified()
{
	return FALSE;
}

BOOL CNullDoc::SaveModified()
{
	return TRUE;
}

BEGIN_MESSAGE_MAP(CNullDoc, CDocument)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(32950, OnUpdateDisabledCommand)
END_MESSAGE_MAP()
