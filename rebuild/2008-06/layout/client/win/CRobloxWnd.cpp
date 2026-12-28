// CRobloxWnd.cpp
// Game render window: renderer setup, drawing, input forwarding and quality throttling.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <atlsync.h>
#include "RobloxResource.h"
#include "CRenderSettings.h"
#include "util/Profiling.h"
#include "util/DxUserInput.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/RbxSceneManager2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include <OgreRenderWindow.h>
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "LogManager.h"
#include "CWorkspace.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/UserController.h"
#include "RenderStatsItem2008/RenderStatsItem2008.h"
#include <OgreAnimation.h>
#include <OgreStringConverter.h>
#include <G3D/Log.h>
#include "AppUnit500/RenderSpecData.h"
#include <GLG3D/Win32Window.h>
#include <GLG3D/DXCaps.h>
#include "ViewG3D2008/ViewG3D2008.h"
#include "AppDraw/AdornG3D2008.h"
#include "network/Players.h"
#include "v8datamodel/Workspace.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include "v8tree/ServiceFind.h"
#include "v8datamodel/PartInstance.h"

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
extern "C" float g_009326f8 = 1.0f;

// Creates the G3D or Ogre renderer and lowers a detail factor on low video memory.
void CRobloxWnd::createRenderer(int width, int height)
{
	if (graphicsMode == CRenderSettings::OpenGLStable)
		initG3DRenderer(width, height);
	else
		initRbxGfxRenderer(width, height);
	RBX::renderMode = (graphicsMode == CRenderSettings::OpenGLStable);
	if (static_cast<int>(Ogre::getVideoMemory()) < 0x1ab3f00)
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
