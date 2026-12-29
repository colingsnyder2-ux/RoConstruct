// DxUserInput.cpp
// DirectInput keyboard and mouse handling, including cursor wrapping and capture.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "util/Rect.h"
#include "util/DxUserInput.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/ServiceFind.h"

int getSDLModState(const unsigned char* keys);
SDLKey dikToSDLKey(int key);
int sdlKeyToVirtualKey(SDLKey key);

// Initialises the critical section, raising an out-of-memory error if that fails.
DxCriticalSection::DxCriticalSection()
{
	__try
	{
		InitializeCriticalSection(&m_sec);
	}
	__except (STATUS_NO_MEMORY == GetExceptionCode())
	{
		AtlThrow(E_OUTOFMEMORY);
	}
}

// Mouse wrapping helpers from UserInputUtil.cpp; INFERRED names, from applyMouseDelta's wrap-mode dispatch.
G3D::Vector2 mouseDataToDelta(const DxDeviceObjectData& data);
void wrapMouseBorder(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last,
    const G3D::Vector2& size, int margin, float recentre);
void wrapMouseDragging(
    const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size);
void wrapMouseFullScreen(
    const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size);
void wrapMouseWindowed(
    const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size);
void wrapMouseFree(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last);
void wrapMouseCenter(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last);

G3D::Vector2 extendFromZero(const G3D::Vector2& in, int n);
bool isToolboxVisible();
boost::shared_ptr<RBX::DataModel> getActiveDocDataModel() throw();

namespace RBX
{
	// Same as ATLENSURE_SUCCEEDED.
	static inline void check(HRESULT hr)
	{
		if (FAILED(hr))
			AtlThrow(hr);
	}

	// remember the key while it is down, clear it on release
	void DxUserInput::setKeyState(SDLKey key, bool down)
	{
		heldKey = down ? key : (SDLKey)0;
	}

	// The mouse device, with a 0x800-entry buffer (DIPROP_BUFFERSIZE).
	void DxUserInput::createMouse()
	{
		check(directInput->CreateDevice(GUID_SysMouse, &mouse, NULL));
		check(mouse->SetDataFormat(c_dfDIMouse2));
		DxPropDword prop = {0x14, 0x10, 0, 0, 0x800};
		check(mouse->SetProperty((const GUID*)1, &prop));
	}

	// The keyboard device, with the same buffer size.
	void DxUserInput::createKeyboard()
	{
		check(directInput->CreateDevice(GUID_SysKeyboard, &keyboard, NULL));
		check(keyboard->SetDataFormat(c_dfDIKeyboard));
		DxPropDword prop = {0x14, 0x10, 0, 0, 0x800};
		check(keyboard->SetProperty((const GUID*)1, &prop));
	}

	// Takes the mouse exclusively and remembers where the cursor is relative to the window centre.
	void DxUserInput::acquireMouse(const G3D::Vector2& position)
	{
		mouse->Unacquire();
		if (mouse->SetCooperativeLevel(hwnd, 5) == 0)
		{
			if (mouse->Acquire() == 0)
			{
				lastPosition = extendFromZero(position - clientRect().center(), -10);
				mouseAcquired = true;
				dragging = false;
			}
		}
	}

	// Reacquires the DirectInput keyboard in exclusive foreground mode.
	void DxUserInput::acquireKeyboard()
	{
		keyboard->Unacquire();
		if (keyboard->SetCooperativeLevel(hwnd, 5) == 0)
		{
			if (SUCCEEDED(keyboard->Acquire()))
				keyboardAcquired = true;
		}
	}

	// Acquires or releases the keyboard to match whether it is wanted.
	void DxUserInput::syncKeyboard()
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		if (keyboard && keyboardAcquired != keyboardWanted)
		{
			if (keyboardWanted)
			{
				acquireKeyboard();
			}
			else
			{
				keyboard->Unacquire();
				keyboardAcquired = false;
			}
		}
	}

	// The game cursor is only shown while the mouse is acquired.
	G3D::ReferenceCountedPointer<TextureProxyBase> DxUserInput::getGameCursor(Adorn* adorn)
	{
		if (mouseAcquired)
			return UserInputBase::getGameCursor(adorn);
		return G3D::ReferenceCountedPointer<TextureProxyBase>();
	}

	// Returns the virtual cursor position relative to the window centre.
	G3D::Vector2 DxUserInput::getCenteredPosition()
	{
		mutex.Lock();
		CRect rect;
		window->GetClientRect(&rect);
		G3D::Vector2 result =
		    0.5f * G3D::Vector2(static_cast<float>(rect.right - rect.left), static_cast<float>(rect.bottom - rect.top)) + lastPosition;
		mutex.Unlock();
		return result;
	}

	// Returns the centred cursor position with the offset adjusted away from the centre.
	G3D::Vector2 DxUserInput::getBiasedCenterPosition()
	{
		mutex.Lock();
		CRect rect;
		window->GetClientRect(&rect);
		G3D::Vector2 result = extendFromZero(lastPosition, 10) + G3D::Rect2D(G3D::Vector2(static_cast<float>(rect.Width()), static_cast<float>(rect.Height()))).center();
		mutex.Unlock();
		return result;
	}

	// Returns the system cursor position in window coordinates.
	G3D::Vector2 DxUserInput::getWindowCursorPosition()
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		POINT point;
		::GetCursorPos(&point);
		window->ScreenToClient(&point);
		return G3D::Vector2(static_cast<float>(point.x), static_cast<float>(point.y));
	}

	// Returns the cursor position, virtual or system depending on mouse capture.
	G3D::Vector2 DxUserInput::getCursorPosition()
	{
		mutex.Lock();
		G3D::Vector2 result = mouseAcquired ? getCenteredPosition() : getWindowCursorPosition();
		mutex.Unlock();
		return result;
	}

	// Returns true if the key is currently held.
	bool DxUserInput::keyDown(SDLKey key) const
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		if (heldKey && key == heldKey)
			return true;
		if (keyState[sdlKeyToDIK(key)] & 0x80)
			return true;
		return false;
	}

	// Records whether keyboard capture is wanted and applies it.
	void DxUserInput::setKeyboardWanted(bool wanted)
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		keyboardWanted = wanted;
		syncKeyboard();
	}

	// Hands the mouse back and puts the cursor where the game thought it was.
	void DxUserInput::releaseMouse()
	{
		mouse->Unacquire();
		G3D::Vector2 position = getBiasedCenterPosition();
		CPoint point(static_cast<int>(position.x), static_cast<int>(position.y));
		window->ClientToScreen(&point);
		::SetCursorPos(point.x, point.y);
		static HCURSOR arrow = AfxGetApp()->LoadStandardCursor(IDC_ARROW);
		::SetCursor(arrow);
		window->Invalidate(TRUE);
		mouseAcquired = false;
		dragging = false;
	}

	// Acquires or releases the mouse to match whether capture is wanted.
	void DxUserInput::updateMouseAcquisition(const G3D::Vector2& position)
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		if (!mouse)
		{
			mouseAcquired = false;
		}
		else if (mouseAcquired != mouseWanted)
		{
			if (mouseWanted)
				acquireMouse(position);
			else
				releaseMouse();
		}
	}

	// Wants the mouse only while the cursor is visible over an active window.
	void DxUserInput::updateMouseWanted(const G3D::Vector2& position)
	{
		int y = static_cast<int>(position.y);
		int x = static_cast<int>(position.x);
		CClientDC dc(window);
		CDC* context = &dc;
		bool inside = context->PtVisible(x, y) != 0;
		bool active = window->IsTopParentActive() != 0;
		mouseWanted = inside && active;
		updateMouseAcquisition(position);
	}

	// Releases mouse capture when the pointer leaves the window.
	void DxUserInput::updateMouse()
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		if (mouseAcquired)
		{
			G3D::Vector2 position = getCenteredPosition();
			updateMouseWanted(position);
		}
	}

	void DxUserInput::onEvent(const RunService*, RunTransition)
	{
		syncKeyboard();
		updateMouse();
	}

	// Reads buffered device data; DI_BUFFEROVERFLOW is logged but not fatal.
	bool DxUserInput::readDeviceData(DxDeviceObjectData* data, DWORD* count, IDxInputDevice* device)
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		switch (device->GetDeviceData(sizeof(DxDeviceObjectData), data, count, 0))
		{
			case 0:
				break;
			case 1:
			{
				std::string name(device == keyboard ? "Keyboard " : "Mouse ");
				std::string message = name + "DI_BUFFEROVERFLOW!\n";
				StandardOut::singleton()->print(MESSAGE_ERROR, message.c_str());
			}
			break;
			default:
			{
				std::string name(device == keyboard ? "Keyboard " : "Mouse ");
				return false;
			}
		}
		return true;
	}

	// Turns a raw mouse delta into the delta/position pair for the current wrap mode.
	void DxUserInput::applyMouseDelta(const G3D::Vector2& input, G3D::Vector2& output)
	{
		switch (wrapMode)
		{
			case WRAP_AUTO:
				if (isMovementKeyDown() || dragging)
				{
					wrapMouseDragging(input, output, lastPosition, getClientSizeInt16());
				}
				else if (isToolboxVisible())
				{
					wrapMouseFree(input, output, lastPosition);
				}
				else if (clientOriginIsScreenOrigin())
				{
					wrapMouseFullScreen(input, output, lastPosition, getClientSizeInt16());
				}
				else
				{
					wrapMouseWindowed(input, output, lastPosition, getClientSizeInt16());
				}
				break;
			case WRAP_CENTER:
				wrapMouseCenter(input, output, lastPosition);
				break;
		}
	}

	// Hands the event to the DataModel under its lock.
	void DxUserInput::postEvent(const UIEvent& event)
	{
		DataModel::Lock lock(dataModel);
		dataModel->processInputEvent(event);
	}

	// INFERRED: mouse events are built with a (window size, mouse position) constructor that zeroes the delta.
	struct MouseEvent
	{
		UIEvent::EventType eventType;
		UserInputBase* userInput;
		G3D::Vector2int16 mousePosition;
		G3D::Vector2int16 mouseDelta;
		G3D::Vector2int16 windowSize;
		MouseEvent(UserInputBase* userInput, UIEvent::EventType eventType, const G3D::Vector2int16 windowSize,
		    const G3D::Vector2int16 mousePosition)
		: eventType(eventType), userInput(userInput), mousePosition(mousePosition), mouseDelta(), windowSize(windowSize)
		{
		}
	};

	// Tracks drag state and posts a mouse UI event.
	void DxUserInput::postMouseEvent(int eventType, const G3D::Vector2& position)
	{
		if (eventType == UIEvent::MOUSE_LEFT_BUTTON_DOWN)
			dragging = true;
		else if (eventType == UIEvent::MOUSE_LEFT_BUTTON_UP)
			dragging = false;
		MouseEvent event(this, (UIEvent::EventType)eventType, getClientSizeInt16(), position);
		postEvent(reinterpret_cast<const UIEvent&>(event));
	}

	// Reads buffered mouse data and turns it into UI events.
	void DxUserInput::processMouse()
	{
		DWORD count = 0x800;
		DxDeviceObjectData data[0x800];
		{
			CComCritSecLock<DxCriticalSection> lock(mutex);
			if (!readDeviceData(data, &count, mouse))
			{
				mouseAcquired = false;
				return;
			}
		}
		G3D::Vector2 delta(0.0f, 0.0f);
		bool moved = false;
		for (DWORD i = 0; i < count; ++i)
		{
			switch (data[i].dwOfs)
			{
				case 0xc: // DIMOFS_BUTTON0
					window->PostMessage(WM_USER + 0xbb);
					postMouseEvent(
					    data[i].dwData == 0x80 ? UIEvent::MOUSE_LEFT_BUTTON_DOWN : UIEvent::MOUSE_LEFT_BUTTON_UP,
					    getCursorPosition());
					break;
				case 0xd: // DIMOFS_BUTTON1
					window->PostMessage(WM_USER + 0xbb);
					postMouseEvent(
					    data[i].dwData == 0x80 ? UIEvent::MOUSE_RIGHT_BUTTON_DOWN : UIEvent::MOUSE_RIGHT_BUTTON_UP,
					    getCursorPosition());
					break;
				case 0: // DIMOFS_X
				case 4: // DIMOFS_Y
					moved = true;
					applyMouseDelta(mouseDataToDelta(data[i]), delta);
					break;
				case 8: // DIMOFS_Z
					postMouseEvent(static_cast<int>(data[i].dwData) * (1.0f / 120.0f) > 0.0f ? UIEvent::MOUSE_WHEEL_FORWARD
					                                                            : UIEvent::MOUSE_WHEEL_BACKWARD,
					    getCursorPosition());
					break;
			}
		}
		if (delta != G3D::Vector2::zero())
		{
			DataModel::Lock lock(dataModel);
			dataModel->getWorkspace()->onWrapMouse(delta);
			postMouseEvent(UIEvent::MOUSE_DELTA, getCursorPosition());
			postMouseEvent(UIEvent::MOUSE_MOVE, getCursorPosition());
		}
		else if (moved)
		{
			DataModel::Lock lock(dataModel);
			postMouseEvent(UIEvent::MOUSE_MOVE, getCursorPosition());
		}
	}

	// Heartbeat listener: polls both devices.
	void DxUserInput::onEvent(const RunService*, Heartbeat)
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		syncKeyboard();
		if (mouseAcquired)
			processMouse();
		if (keyboard)
			keyboard->GetDeviceState(sizeof(keyState), keyState);
		if (keyboardAcquired)
			processKeyboard();
	}

	static inline HWND topLevelHwnd(CWnd* window)
	{
		return window->GetTopLevelFrame()->GetSafeHwnd();
	}

	// Sets up input state and copies the main frame's accelerator table.
	DxUserInput::DxUserInput(CWnd* wnd, DataModel* dataModel)
	    : UserInputBase(),
	      accelerators(NULL),
	      numAccelerators(0),
	      ignoreNextLeftClick(false),
	      dragging(false),
	      wrapMode(WRAP_AUTO),
	      lastPosition(0, 0),
	      heldKey((SDLKey)0),
	      window(wnd),
	      hwnd(topLevelHwnd(wnd)),
	      dataModel(shared_from(dataModel)),
	      runService(shared_from(dataModel ? dataModel->create<RunService>() : NULL)),
	      mouseWanted(false),
	      keyboardWanted(false),
	      mouseAcquired(false),
	      keyboardAcquired(false)
	{
		mainFrame = this->window->GetParentFrame();
		while (mainFrame)
		{
			numAccelerators = ::CopyAcceleratorTableA(mainFrame->GetDefaultAccelerator(), NULL, 0);
			if (numAccelerators)
			{
				accelerators = new ACCEL[numAccelerators];
				::CopyAcceleratorTableA(mainFrame->GetDefaultAccelerator(), accelerators, numAccelerators);
				break;
			}
			mainFrame = mainFrame->GetParentFrame();
		}
		memset(keyState, 0, sizeof(keyState));
		check(DirectInput8Create(GetModuleHandleA(NULL), 0x800, IID_IDirectInput8A, (void**)&directInput, NULL));
		createMouse();
		createKeyboard();
		if (runService)
			runService->Notifier<RunService, Heartbeat>::addListener(
			    static_cast<Listener<RunService, Heartbeat>*>(this));
		if (runService)
			runService->Notifier<RunService, RunTransition>::addListener(
			    static_cast<Listener<RunService, RunTransition>*>(this));
	}

	// Releases through a reference, so the inlined test reloads the member.
	template <class T>
	inline void releaseDxInterface(CComPtr<T>& ptr)
	{
		if (ptr)
		{
			ptr.p->Release();
			ptr.p = NULL;
		}
	}

	// Removes run service listeners and releases the input devices.
	DxUserInput::~DxUserInput()
	{
		if (runService)
			runService->Notifier<RunService, Heartbeat>::removeListener(
			    static_cast<Listener<RunService, Heartbeat>*>(this));
		if (runService)
			runService->Notifier<RunService, RunTransition>::removeListener(
			    static_cast<Listener<RunService, RunTransition>*>(this));
		if (mouse)
		{
			mouse->Unacquire();
			if (mouse)
			{
				mouse.p->Release();
				mouse.p = NULL;
			}
		}
		if (keyboard)
		{
			keyboard->Unacquire();
			if (keyboard)
			{
				keyboard.p->Release();
				keyboard.p = NULL;
			}
		}
		if (directInput)
			releaseDxInterface(directInput);
		delete[] accelerators;
	}

	void DxUserInput::setWrapMode(WrapMode mode)
	{
		wrapMode = mode;
	}

	UserInputBase::WrapMode DxUserInput::getWrapMode() const
	{
		return wrapMode;
	}

	void DxUserInput::centerCursor()
	{
		lastPosition = G3D::Vector2::zero();
	}

	// A focus event: no mouse position or delta.
	UIEvent::UIEvent(UserInputBase* userInput, EventType eventType, G3D::Vector2int16 windowSize)
	    : eventType(eventType), userInput(userInput), mousePosition(0, 0), mouseDelta(0, 0), windowSize(windowSize)
	{
	}

	// The client rect's origin equals its screen position, i.e. the view is not offset on the screen.
	bool DxUserInput::clientOriginIsScreenOrigin() const
	{
		CRect rect;
		window->GetClientRect(&rect);

		CPoint clientOrigin = rect.TopLeft();
		CPoint screenOrigin = clientOrigin;
		window->ClientToScreen(&screenOrigin);

		if (screenOrigin == clientOrigin)
			return true;
		return false;
	}

	// The client area as a rectangle at the origin.
	G3D::Rect2D DxUserInput::clientRect() const
	{
		CRect rect;
		window->GetClientRect(&rect);
		return G3D::Rect2D(G3D::Vector2(rect.Width(), rect.Height()));
	}

	// The client size in 16 bit integers.
	G3D::Vector2int16 DxUserInput::getClientSizeInt16() const
	{
		G3D::Rect2D rect = clientRect();
		return G3D::Vector2int16((G3D::int16)rect.width(), (G3D::int16)rect.height());
	}

	// Turns window messages into input wanted flags and input events.
	void DxUserInput::processMessage(unsigned int message, int wParam, long lParam)
	{
		switch (message)
		{
			case WM_KEYDOWN:
			case WM_KEYUP:
				setKeyboardWanted(true);
				break;
			case WM_MOUSEACTIVATE:
				ignoreNextLeftClick = true;
				break;
			case WM_SETFOCUS:
			{
				UIEvent event(this, UIEvent::FOCUS_GAINED, getClientSizeInt16());
				postEvent(event);
			}
			break;
			case WM_KILLFOCUS:
			{
				UIEvent event(this, UIEvent::FOCUS_LOST, getClientSizeInt16());
				postEvent(event);
			}
			break;
			case WM_MOUSEMOVE:
			case WM_LBUTTONDOWN:
			case WM_LBUTTONUP:
			case WM_RBUTTONDOWN:
			case WM_RBUTTONUP:
				if (ignoreNextLeftClick && message == WM_LBUTTONDOWN)
				{
					ignoreNextLeftClick = false;
					break;
				}
				{
					G3D::Vector2 position((float)static_cast<short>(lParam & 0xffff), (float)static_cast<short>((unsigned long)lParam >> 16));
					postMouseEvent(mouseMessageToEventType(static_cast<int>(message)), position);
					updateMouseWanted(position);
				}
				break;
			case WM_MOUSEWHEEL:
			{
				G3D::Vector2 position((float)static_cast<short>(lParam & 0xffff), (float)static_cast<short>((unsigned long)lParam >> 16));
				postMouseEvent(wParam > 0.0 ? UIEvent::MOUSE_WHEEL_FORWARD : UIEvent::MOUSE_WHEEL_BACKWARD, position);
			}
			break;
			case WM_ENTERMENULOOP:
			case WM_ENTERSIZEMOVE:
				return;
		}
	}

	// Reads buffered keyboard data and raises key events with modifier state.
	void DxUserInput::processKeyboard()
	{
		DWORD count = 0x800;
		DxDeviceObjectData data[0x800];
		{
			CComCritSecLock<DxCriticalSection> lock(mutex);
			if (!readDeviceData(data, &count, keyboard))
			{
				keyboardAcquired = false;
				return;
			}
		}
		DataModel::Lock lock(dataModel);
		for (DWORD i = 0; i < count; ++i)
		{
			UINT scanCode = data[i].dwOfs;
			bool down = (data[i].dwData & 0x80) != 0;
			SDLMod mod = (SDLMod)getSDLModState(keyState);
			SDLKey key = dikToSDLKey(scanCode);
			if (down && mainFrame)
			{
				static HKL layout = GetKeyboardLayout(0);
				UINT virtualKey = MapVirtualKeyEx(scanCode, MAPVK_VSC_TO_VK, layout);
				if (!virtualKey)
					virtualKey = sdlKeyToVirtualKey(key);
				if (virtualKey == VK_SNAPSHOT)
					::PostMessage(mainFrame->m_hWnd, WM_COMMAND, MAKEWPARAM(ID_WINDOWCOMMAND, 1), 0);
				else if (virtualKey == VK_F1 || virtualKey == VK_F4 ||
				    !static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd)->gameLayout)
				{
					UINT character = MapVirtualKeyEx(virtualKey, MAPVK_VK_TO_CHAR, layout);
					int flags = ((mod & KMOD_ALT) ? FALT : 0) | ((mod & KMOD_CTRL) ? FCONTROL : 0) |
					    ((mod & KMOD_SHIFT) ? FSHIFT : 0);
					bool handled = false;
					for (unsigned int j = 0; j < numAccelerators; ++j)
					{
						if (accelerators[j].fVirt & FVIRTKEY)
						{
							if (accelerators[j].key != virtualKey)
								continue;
						}
						else
						{
							if (accelerators[j].key != static_cast<char>(character))
								continue;
						}
						if (flags != (accelerators[j].fVirt & (FSHIFT | FCONTROL | FALT)))
							continue;
						::PostMessage(mainFrame->m_hWnd, WM_COMMAND, MAKEWPARAM(accelerators[j].cmd, 1), 0);
						handled = true;
						break;
					}
					if (handled)
						continue;
				}
			}
			UIEvent event(this, down ? UIEvent::KEY_DOWN : UIEvent::KEY_UP, key, mod);
			postEvent(event);
		}
	}
}

static inline float signOf(float v)
{
	return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f);
}

// Pushes each component of a vector further from zero by a fixed amount.
G3D::Vector2 extendFromZero(const G3D::Vector2& in, int n)
{
	G3D::Vector2 out(in);
	for (int i = 0; i < 2; ++i)
		out[i] += signOf(in[i]) * n;
	return out;
}

// False only when in game layout and the ToggleToolbox verb is unchecked.
bool isToolboxVisible()
{
	CMainFrame* frame = static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
	bool fullScreen = frame->gameLayout;
	if (fullScreen)
	{
		if (getActiveDocDataModel())
		{
			RBX::DataModel::Lock lock(getActiveDocDataModel());
			RBX::Verb* verb = getActiveDocDataModel()->getVerb("ToggleToolbox");
			if (verb)
				return verb->isChecked();
		}
	}
	return true;
}

bool RBX::UserInputBase::isMovementKeyDown()
{
	return keyDown(SDLK_w) || keyDown(SDLK_s) || keyDown(SDLK_a) || keyDown(SDLK_d) || keyDown(SDLK_UP) ||
	       keyDown(SDLK_DOWN) || keyDown(SDLK_LEFT) || keyDown(SDLK_RIGHT);
}

namespace RBX
{
	UserInputBase::UserInputBase() : currentCursor(NULL) {}

	UserInputBase::~UserInputBase() {}
}

#include "CRenderSettings.h"
#include "RenderLib/SceneManager.h"
#include <GLG3D/DXCaps.h>
#include "Network/NetworkSettings.h"
#include "util/SurfaceType.h"
#include "v8datamodel/Stats.h"
#include "RenderLib/RenderStats.h"

#include "AuthoringSettings.h"
extern const char sRenderSettings[] = "RenderSettings";

using RBX::Reflection::EnumPropDescriptor;
using RBX::Reflection::PropDescriptor;
using RBX::Reflection::BoundProp;
using RBX::Reflection::PropertyDescriptor;
using RBX::RenderBase::AggregatingSceneManager;

inline int CRenderSettings::getAggregateSize() const
{
	return AggregatingSceneManager::aggregationSize;
}

static EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode> prop_graphicsMode("graphicsMode", "General",
    &CRenderSettings::getGraphicsMode, &CRenderSettings::setGraphicsMode, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::FrameRateManagerMode> prop_frameRateManager(
    "frameRateManager", "General", &CRenderSettings::getFrameRateManagerMode, &CRenderSettings::setFrameRateManagerMode,
    PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::BevelMode> prop_bevels(
    "Bevels", "General", &CRenderSettings::getBevelMode, &CRenderSettings::setBevelMode, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::ShadowMode> prop_shadow("Shadow", "General",
    &CRenderSettings::getShadowMode, &CRenderSettings::setShadowMode, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::AntialiasingMode> prop_antialiasing("Antialiasing",
    "General", &CRenderSettings::getAntialiasingMode, &CRenderSettings::setAntialiasingMode,
    PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, G3D::Vector2int16> prop_windowSize("WindowSize", "Screen",
    &CRenderSettings::getWindowSize, &CRenderSettings::setWindowSize, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, G3D::Vector2int16> prop_fullscreenSize("FullscreenSize", "Screen",
    &CRenderSettings::getFullscreenSize, &CRenderSettings::setFullscreenSize, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_minShadingQuality("minShadingQuality", "Qaulity",
    &CRenderSettings::getMinShadingQuality, &CRenderSettings::setMinShadingQuality, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_maxShadingQuality("maxShadingQuality", "Qaulity",
    &CRenderSettings::getMaxShadingQuality, &CRenderSettings::setMaxShadingQuality, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_minMeshDetail("minMeshDetail", "Qaulity",
    &CRenderSettings::getMinMeshDetail, &CRenderSettings::setMinMeshDetail, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_maxMeshDetail("maxMeshDetail", "Qaulity",
    &CRenderSettings::getMaxMeshDetail, &CRenderSettings::setMaxMeshDetail, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_aggregateSize("_AggregateSize", "Performance",
    &CRenderSettings::getAggregateSize, &CRenderSettings::setAggregateSize, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples> prop_aaSamples("AASamples", "Qaulity",
    &CRenderSettings::getAASamples, &CRenderSettings::setAASamples, PropertyDescriptor::STANDARD);
BoundProp<bool, 1> prop_delaySwapBuffer(
    "delaySwapBuffer", "Performance", &CRenderSettings::delaySwapBuffer, PropertyDescriptor::STANDARD);
static BoundProp<std::string, 1> prop_profileName(
    "profileName", "Qaulity", &CRenderSettings::profileName, PropertyDescriptor::STREAMING);

// Default full-screen size by video memory, constructed in place in the constructor below.
static G3D::Vector2int16 defaultFullscreenSize()
{
	if (static_cast<unsigned int>(G3D::DXCaps::videoMemorySize()) >= 16000000)
		return G3D::Vector2int16(1024, 768);
	else
		return G3D::Vector2int16(800, 600);
}

CRenderSettings::CRenderSettings()
    : graphicsMode(AutoGraphicsMode),
      bevelMode(BevelModeAuto),
      antialiasingMode(AntialiasingOff),
      shadowMode(ShadowModeAuto),
      frameRateManagerMode(FrameRateManagerAuto),
      minShadingQuality(defaultShadingQuality),
      maxShadingQuality(defaultShadingQuality),
      minMeshDetail(defaultMeshDetail),
      maxMeshDetail(defaultMeshDetail),
      delaySwapBuffer(true),
      fullscreenSize(defaultFullscreenSize()),
      windowSize(defaultWindowSize)
{
	setName("Rendering");
	AggregatingSceneManager::aggregationSize = 1;
}

// Sets the graphics mode and notifies.
void CRenderSettings::setGraphicsMode(GraphicsMode value)
{
	if (value != graphicsMode)
	{
		graphicsMode = value;
		raisePropertyChanged(prop_graphicsMode);
	}
}

// Sets the bevel mode and notifies.
void CRenderSettings::setBevelMode(BevelMode value)
{
	if (value != bevelMode)
	{
		bevelMode = value;
		raisePropertyChanged(prop_bevels);
	}
}

// Sets the antialiasing mode and notifies.
void CRenderSettings::setAntialiasingMode(AntialiasingMode value)
{
	if (value != antialiasingMode)
	{
		antialiasingMode = value;
		raisePropertyChanged(prop_antialiasing);
	}
}

// Sets the shadow mode and notifies.
void CRenderSettings::setShadowMode(ShadowMode value)
{
	if (value != shadowMode)
	{
		shadowMode = value;
		raisePropertyChanged(prop_shadow);
	}
}

// INFERRED name.
static const char* currentProfileName = "profiled5";

// INFERRED: the name (declared in CRenderSettings.h).
void CRenderSettings::checkProfile(bool force)
{
	if (force || profileName != currentProfileName)
	{
		setMaxMeshDetail(100.0f);
		setMinMeshDetail(100.0f);
		setMaxMeshDetail(100.0f);
		setMaxShadingQuality(100.0f);
		setMinShadingQuality(100.0f);
		setMaxShadingQuality(100.0f);
		prop_profileName.setValue(this, currentProfileName);
	}
}

// Sets the frame rate manager mode and notifies.
void CRenderSettings::setFrameRateManagerMode(FrameRateManagerMode value)
{
	if (value != frameRateManagerMode)
	{
		frameRateManagerMode = value;
		raisePropertyChanged(prop_frameRateManager);
	}
}

// Sets the antialiasing sample count and notifies.
void CRenderSettings::setAASamples(AASamples value)
{
	if (value != aaSamples)
	{
		aaSamples = value;
		raisePropertyChanged(prop_aaSamples);
	}
}

// Sets the fullscreen resolution and notifies.
void CRenderSettings::setFullscreenSize(G3D::Vector2int16 value)
{
	if (value != fullscreenSize)
	{
		fullscreenSize = value;
		raisePropertyChanged(prop_fullscreenSize);
	}
}

// Sets the window size and notifies.
void CRenderSettings::setWindowSize(G3D::Vector2int16 value)
{
	if (value != windowSize)
	{
		windowSize = value;
		raisePropertyChanged(prop_windowSize);
	}
}

// Sets chunk aggregate size, clamped to 1..1000.
void CRenderSettings::setAggregateSize(int value)
{
	value = std::min(1000, std::max(1, value));
	if (value != AggregatingSceneManager::aggregationSize)
	{
		AggregatingSceneManager::aggregationSize = value;
		raisePropertyChanged(prop_aggregateSize);
	}
}

// Sets minimum shading quality, raising the maximum if needed.
void CRenderSettings::setMinShadingQuality(float value)
{
	if (value > maxShadingQuality)
		setMaxShadingQuality(value);
	value = std::min(maxShadingQuality, value);
	value = std::max(0.0f, value);
	if (value != minShadingQuality)
	{
		minShadingQuality = value;
		raisePropertyChanged(prop_minShadingQuality);
	}
}

// Sets maximum shading quality, lowering the minimum if needed.
void CRenderSettings::setMaxShadingQuality(float value)
{
	if (value < minShadingQuality)
		setMinShadingQuality(value);
	value = std::max(minShadingQuality, value);
	value = std::min(100.0f, value);
	if (value != maxShadingQuality)
	{
		maxShadingQuality = value;
		raisePropertyChanged(prop_maxShadingQuality);
	}
}

// Sets minimum mesh detail, not above the maximum.
void CRenderSettings::setMinMeshDetail(float value)
{
	value = std::min(maxMeshDetail, std::max(0.0f, value));
	if (value != minMeshDetail)
	{
		minMeshDetail = value;
		raisePropertyChanged(prop_minMeshDetail);
	}
}

// Sets maximum mesh detail, between the minimum and 100.
void CRenderSettings::setMaxMeshDetail(float value)
{
	value = std::min(100.0f, std::max(minMeshDetail, value));
	if (value != maxMeshDetail)
	{
		maxMeshDetail = value;
		raisePropertyChanged(prop_maxMeshDetail);
	}
}

const float CRenderSettings::defaultShadingQuality = 20.0f;
const float CRenderSettings::defaultMeshDetail = 50.0f;

// INFERRED: field names are guesses.
// The descriptor is an unknown global, so it is declared as an extern.

G3D::Vector2int16 CRenderSettings::getFullscreenSize() const
{
	return fullscreenSize;
}

CRenderSettings::AASamples CRenderSettings::aaSamples = CRenderSettings::NONE;
G3D::Vector2int16 CRenderSettings::defaultWindowSize(800, 600);
CRenderSettings::GraphicsMode CRenderSettings::latchedGraphicsMode;

namespace RBX
{
	namespace Reflection
	{
		// Registers the names of the antialiasing sample count enum.
		template<>
		EnumDesc<CRenderSettings::AASamples>::EnumDesc()
		    : EnumDescriptor("AASamples", typeid(CRenderSettings::AASamples))
		{
			addPair(CRenderSettings::NONE, "None");
			addPair(CRenderSettings::AA4, "4");
			addPair(CRenderSettings::AA8, "8");
		}

		// Registers the names of the graphics mode enum.
		template<>
		EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc()
		    : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
		{
			addPair(CRenderSettings::AutoGraphicsMode, "Automatic");
			addPair(CRenderSettings::OpenGLStable, "OpenGL stable");
			addPair(CRenderSettings::Direct3DExperimental, "Direct3D experimental");
			addPair(CRenderSettings::OpenGLExperimental, "OpenGL experimental");
			addPair(CRenderSettings::NoGraphics, "No Graphics");
		}

		// Registers the names of the frame rate manager mode enum.
		template<>
		EnumDesc<CRenderSettings::FrameRateManagerMode>::EnumDesc()
		    : EnumDescriptor("Framerate Manager", typeid(CRenderSettings::FrameRateManagerMode))
		{
			addPair(CRenderSettings::FrameRateManagerAuto, "Automatic");
			addPair(CRenderSettings::FrameRateManagerOn, "On");
			addPair(CRenderSettings::FrameRateManagerOff, "Off");
		}

		// Off is added before On.
		template<>
		EnumDesc<CRenderSettings::AntialiasingMode>::EnumDesc()
		    : EnumDescriptor("Antialiasing", typeid(CRenderSettings::AntialiasingMode))
		{
			addPair(CRenderSettings::AntialiasingAuto, "Automatic");
			addPair(CRenderSettings::AntialiasingOff, "Off");
			addPair(CRenderSettings::AntialiasingOn, "On");
		}

		// Registers the names of the bevel mode enum.
		template<>
		EnumDesc<CRenderSettings::BevelMode>::EnumDesc() : EnumDescriptor("Bevels", typeid(CRenderSettings::BevelMode))
		{
			addPair(CRenderSettings::BevelModeAuto, "Automatic");
			addPair(CRenderSettings::BevelModeOn, "On");
			addPair(CRenderSettings::BevelModeOff, "Off");
		}

		// Registers the names of the shadow mode enum.
		template<>
		EnumDesc<CRenderSettings::ShadowMode>::EnumDesc()
		    : EnumDescriptor("Shadow", typeid(CRenderSettings::ShadowMode))
		{
			addPair(CRenderSettings::ShadowModeAuto, "Automatic");
			addPair(CRenderSettings::ShadowModeOn, "On");
			addPair(CRenderSettings::ShadowModeOff, "Off");
		}

		// Registers the names of the surface type enum.
		template<>
		EnumDesc<SurfaceType>::EnumDesc() : EnumDescriptor("SurfaceType", typeid(SurfaceType))
		{
			addPair(NO_SURFACE, "Smooth");
			addPair(GLUE, "Glue");
			addPair(WELD, "Weld");
			addPair(STUDS, "Studs");
			addPair(INLET, "Inlet");
			addLegacyName("Spawn", NO_SURFACE);
			addPair(ROTATE, "Hinge");
			addPair(ROTATE_V, "Motor");
			addPair(ROTATE_P, "SteppingMotor");
			addLegacyName("Bumps", GLUE);
		}
	}

	namespace Stats
	{
		template class TypedStatsItem<int>;
	}

	namespace Reflection
	{
		// INFERRED: the enum is looked up through enumDescPtr with Name::lookup(const char*).

		// Loads an antialiasing sample enum from XML as a name or number.
		template<>
		void EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			CRenderSettings::AASamples val;
			if (!element->isXsiNil())
			{
				if (element->isValueType<std::string>())
				{
					std::string text;
					if (element->getValue(text))
					{
						if (static_cast<const EnumDesc<CRenderSettings::AASamples>*>(enumDescPtr)
						        ->convertToValue(Name::lookup(text.c_str()), val))
						{
							setValue(instance, val);
							return;
						}

						if (text.size() == 0)
						{
							if (setIndexValue(instance, 0))
								return;
						}
					}
				}

				int value;
				if (element->getValue(value))
					setValue(instance, (CRenderSettings::AASamples)value);
			}
		}
	}
}

extern const char sAuthoringSettings[] = "Authoring";

namespace RBX
{
	namespace Reflection
	{
		template<>
		inline bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	}
} // namespace RBX

AuthoringSettings::AuthoringSettings() : showDepricatedObjects(false), showPreliminaryObjects(true) {}

static RBX::Reflection::BoundProp<bool, 1> prop_ShowDepricatedObjects("ShowDepricatedObjects", "Browsing",
    &AuthoringSettings::showDepricatedObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

// INFERRED: object name (not in the binary).
static RBX::Reflection::BoundProp<bool, 1> prop_ShowPreliminaryObjects("ShowPreliminaryObjects", "Browsing",
    &AuthoringSettings::showPreliminaryObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator& RBX::Reflection::
    MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}
