// RobloxWnd.cpp
// Game render window: renderer setup, drawing, input forwarding and quality throttling.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "CRenderSettings.h"
#include "util/DxUserInput.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/RbxSceneManager.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSceneNode.h"
#include <OgreRenderWindow.h>
#include "v8datamodel/DataModel.h"
#include "RbxGraphics/AdornRbxGfx.h"
#include "Network/CrashReporter.h"
#include "CWorkspace.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/UserController.h"
#include "CRobloxView.h"
#include <OgreAnimation.h>
#include <OgreStringConverter.h>
#include <G3D/Log.h>
#include "RenderLib/RenderSpecData.h"
#include <GLG3D/Win32Window.h>
#include <GLG3D/DXCaps.h>
#include "rbxview/ViewG3D.h"
#include "AppDraw/AdornG3D.h"
#include "v8datamodel/Workspace.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include "v8tree/ServiceFind.h"
#include "util/Rect.h"
#include "util/scopedassign.h"
#include "v8datamodel/ToolsPart.h"
#include "util/FileSystem.h"
#include "CRobloxControlColorSelector.h"
#include "CSelectionTreeCtrl.h"
#include "COutputView.h"
#include "v8datamodel/Accoutrement.h"
#include "DHTMLWindow.h"
#include "CRobloxApp.h"
#include "CRobloxReportView.h"
#include "RBXImage.h"
#include "VersionInfo.h"
#include <direct.h>
#include <boost/iostreams/copy.hpp>
#include "script/ScriptContext.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "CRobloxDHtmlDialog.h"
#include "util/LDrawParser.h"
#include "CameraCommands.h"
#include "ClipboardVerbs.h"
#include "InsertObject.h"
#include "CBrowserDoc.h"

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
