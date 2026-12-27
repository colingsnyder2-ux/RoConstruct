// DxUserInput.cpp
// DirectInput keyboard and mouse handling, including cursor wrapping and capture.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <algorithm>
using std::min;
using std::max;
#include "CMainFrame.h"
#include "util/Rect.h"
#include "util/DxUserInput.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h" // processMouse 004685b0 calls Workspace::onWrapMouse 005a0220 (through /I{headers}/variants/uievent-native)

int getSDLModState(const unsigned char* keys);
SDLKey dikToSDLKey(int key);
int sdlKeyToVirtualKey(SDLKey key);

// Initialises the critical section, raising an out-of-memory error if that fails.
// 004328c0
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

// Mouse wrapping helpers; INFERRED names, from applyMouseDelta's wrap-mode dispatch.
__declspec(noinline) G3D::Vector2 mouseDataToDelta(const DxDeviceObjectData& data);                 // 00469340
__declspec(noinline) G3D::Vector2 extendFromZero(const G3D::Vector2& in, int n);                    // 004672e0
__declspec(noinline) void wrapMouseBorder(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size,
    int margin, float recentre);                                                     // 0046a010
__declspec(noinline) void wrapMouseDragging(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size); // 0046a100
__declspec(noinline) void wrapMouseFullScreen(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size); // 0046a130
__declspec(noinline) void wrapMouseWindowed(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size); // 0046a1b0
__declspec(noinline) void wrapMouseFree(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last);   // 004692f0
__declspec(noinline) void wrapMouseCenter(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last); // 00469320
__declspec(noinline) bool isToolboxVisible();                                                                   // 00467d50

namespace RBX
{
	// ATL ATLENSURE_SUCCEEDED shape: AtlThrow (00401000) on a failed HRESULT
	static inline void check(HRESULT hr)
	{
		if (FAILED(hr))
			AtlThrow(hr);
	}

	// 00467530: remember the key while it is down, clear it on release (neg/sbb/and = down ? key : 0)
	void DxUserInput::setKeyState(SDLKey key, bool down)
	{
		heldKey = down ? key : (SDLKey)0;
	}

	// 00467550: the mouse device (GUID_SysMouse, c_dfDIMouse2) with a 0x800-entry buffer (DIPROP_BUFFERSIZE = guid 1)
	void DxUserInput::createMouse()
	{
		check(directInput->CreateDevice(GUID_SysMouse, &mouse, NULL));
		check(mouse->SetDataFormat(c_dfDIMouse2));
		DxPropDword prop = {0x14, 0x10, 0, 0, 0x800};
		check(mouse->SetProperty((const GUID*)1, &prop));
	}

	// 004675e0: the keyboard device (GUID_SysKeyboard, c_dfDIKeyboard) with the same buffer size
	void DxUserInput::createKeyboard()
	{
		check(directInput->CreateDevice(GUID_SysKeyboard, &keyboard, NULL));
		check(keyboard->SetDataFormat(c_dfDIKeyboard));
		DxPropDword prop = {0x14, 0x10, 0, 0, 0x800};
		check(keyboard->SetProperty((const GUID*)1, &prop));
	}

	// 00467670: take the mouse exclusively and remember where the cursor is relative to the window centre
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

	// Reacquires the DirectInput keyboard in non-exclusive foreground mode.
	// 00467720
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
	// 004677f0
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

	// 00467a90 (slot 1): the game cursor is only shown while the mouse is acquired
	G3D::ReferenceCountedPointer<TextureProxyBase> DxUserInput::getGameCursor(Adorn* adorn)
	{
		if (mouseAcquired)
			return UserInputBase::getGameCursor(adorn);
		return G3D::ReferenceCountedPointer<TextureProxyBase>();
	}

	// Returns the virtual cursor position relative to the window centre.
	// 00467ad0
	G3D::Vector2 DxUserInput::getCenteredPosition()
	{
		mutex.Lock();
		CRect rect;
		window->GetClientRect(&rect);
		G3D::Vector2 result = G3D::Vector2((float)rect.Width(), (float)rect.Height()) * 0.5f;
		result += lastPosition;
		mutex.Unlock();
		return result;
	}

	// Returns the centred cursor position with the offset adjusted away from the centre.
	// 00467b50
	G3D::Vector2 DxUserInput::getBiasedCenterPosition()
	{
		mutex.Lock();
		CRect rect;
		window->GetClientRect(&rect);
		G3D::Vector2 half((float)rect.Width() * 0.5f, (float)rect.Height() * 0.5f);
		G3D::Vector2 bias = extendFromZero(lastPosition, 10);
		G3D::Vector2 result = bias + half;
		mutex.Unlock();
		return result;
	}

	// Returns the system cursor position in window coordinates.
	// 00467bf0
	G3D::Vector2 DxUserInput::getWindowCursorPosition()
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		POINT point;
		::GetCursorPos(&point);
		window->ScreenToClient(&point);
		return G3D::Vector2((float)point.x, (float)point.y);
	}

	// Returns the cursor position, virtual or system depending on mouse capture.
	// 00467c50 (slot 0)
	G3D::Vector2 DxUserInput::getCursorPosition()
	{
		mutex.Lock();
		G3D::Vector2 result = mouseAcquired ? getCenteredPosition() : getWindowCursorPosition();
		mutex.Unlock();
		return result;
	}

	// Returns true if the key is currently held.
	// 00467cb0 (slot 5)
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
	// 00468050
	void DxUserInput::setKeyboardWanted(bool wanted)
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		keyboardWanted = wanted;
		syncKeyboard();
	}

	// 004680c0: hand the mouse back and put the cursor where the game thought it was
	void DxUserInput::releaseMouse()
	{
		mouse->Unacquire();
		G3D::Vector2 position = getBiasedCenterPosition();
		CPoint point((int)position.x, (int)position.y);
		window->ClientToScreen(&point);
		::SetCursorPos(point.x, point.y);
		static HCURSOR arrow = AfxGetApp()->LoadStandardCursor(IDC_ARROW);
		::SetCursor(arrow);
		window->Invalidate(TRUE);
		mouseAcquired = false;
		dragging = false;
	}

	// Acquires or releases the mouse to match whether capture is wanted.
	// 00468520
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
	// 00468a60
	void DxUserInput::updateMouseWanted(const G3D::Vector2& position)
	{
		int y = (int)position.y;
		int x = (int)position.x;
		CClientDC dc(window);
		CDC* context = &dc;
		bool inside = context->PtVisible(x, y) != 0;
		bool active = window->IsTopParentActive() != 0;
		mouseWanted = inside && active;
		updateMouseAcquisition(position);
	}

	// Releases mouse capture when the pointer leaves the window.
	// 00468b20
	void DxUserInput::updateMouse()
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		if (mouseAcquired)
		{
			G3D::Vector2 position = getCenteredPosition();
			updateMouseWanted(position);
		}
	}

	// 00468e70 (RunTransition listener at +0x28; the constructor adds it to the notifier at RunService +0x170)
	void DxUserInput::onEvent(const RunService*, RunTransition)
	{
		syncKeyboard();
		updateMouse();
	}

	// 00467880: read buffered device data; DI_BUFFEROVERFLOW is logged but not fatal
	bool DxUserInput::readDeviceData(DxDeviceObjectData* data, DWORD* count, IDxInputDevice* device)
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		switch (device->GetDeviceData(sizeof(DxDeviceObjectData), data, count, 0))
		{
		case 0:
			break;
		case 1: {
			std::string name(device == keyboard ? "Keyboard " : "Mouse ");
			StandardOut::singleton()->print(MESSAGE_ERROR, (name + "DI_BUFFEROVERFLOW!\n").c_str());
		}
		break;
		default: {
			std::string name(device == keyboard ? "Keyboard " : "Mouse ");
			return false;
		}
		}
		return true;
	}

	// 00467f10: turn a raw mouse delta into the delta/position pair for the current wrap mode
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

	// 00467a00: hand the event to the DataModel under its lock (DataModel::Lock 00411b40 / ~Lock 005773c0 from a
	// shared_ptr<const DataModel> copy of +0x180).
	void DxUserInput::postEvent(const UIEvent& event)
	{
		DataModel::Lock lock(dataModel);
		dataModel->processInputEvent(event);
	}

	// Tracks drag state and posts a mouse UI event.
	// 004684a0
	void DxUserInput::postMouseEvent(int eventType, const G3D::Vector2& position)
	{
		if (eventType == 3)
			dragging = true;
		else if (eventType == 4)
			dragging = false;
		G3D::Vector2int16 mousePosition(position);
		UIEvent event(
		    this, (UIEvent::EventType)eventType, mousePosition, G3D::Vector2int16(0, 0), getClientSizeInt16());
		postEvent(event);
	}

	// 004681b0

	// Reads buffered mouse data and turns it into UI events.
	// 004685b0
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
				window->PostMessage(0x4bb);
				postMouseEvent(data[i].dwData == 0x80 ? UIEvent::MOUSE_LEFT_BUTTON_DOWN : UIEvent::MOUSE_LEFT_BUTTON_UP,
				    getCursorPosition());
				break;
			case 0xd: // DIMOFS_BUTTON1
				window->PostMessage(0x4bb);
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
				postMouseEvent((int)data[i].dwData * (1.0f / 120.0f) > 0.0f ? UIEvent::MOUSE_WHEEL_FORWARD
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

	// 004689c0 (Heartbeat listener at +0x2c): poll both devices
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
	// 004690f0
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
			runService->Notifier<RunService, RunTransition>::addListener(static_cast<Listener<RunService, RunTransition>*>(this));
	}

	// release through a reference so the inlined test reloads the member
	template<class T>
	inline void releaseDxInterface(CComPtr<T>& ptr)
	{
		if (ptr)
		{
			ptr.p->Release();
			ptr.p = NULL;
		}
	}

	// Removes run service listeners and releases the input devices.
	// 00468e90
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

	// 00469070 / 00469080 (slots 2 and 3)
	void DxUserInput::setWrapMode(WrapMode mode)
	{
		wrapMode = mode;
	}

	UserInputBase::WrapMode DxUserInput::getWrapMode() const
	{
		return wrapMode;
	}

	// 00469090 (slot 4)
	void DxUserInput::centerCursor()
	{
		lastPosition = G3D::Vector2::zero();
	}

	// 004672a0: eventType +0, userInput +4, mouse position and delta zero
	// util/UIEvent.h position/size constructor writes them.
	UIEvent::UIEvent(UserInputBase* userInput, EventType eventType, G3D::Vector2int16 windowSize)
	    : eventType(eventType),
	      userInput(userInput),
	      mousePosition(0, 0),
	      mouseDelta(0, 0),
	      windowSize(windowSize)
	{
	}

	// 00467380: the client rect's origin equals its screen position, i.e. the
	// view is not offset on the screen. GetClientRect 00802d84 then ClientToScreen 00802d80 on window (+0x16c,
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

	// FUN_0046bb10 expression G3D::Rect2D(Vector2(rect.Width(), rect.Height())) (fild width, fild height, fldz),
	// returned instead of cached.
	G3D::Rect2D DxUserInput::clientRect() const
	{
		CRect rect;
		window->GetClientRect(&rect);
		return G3D::Rect2D(G3D::Vector2(rect.Width(), rect.Height()));
	}

	// 00467440: the client size as Vector2int16 (two __ftol2 0x6a17f0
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
		case WM_SETFOCUS: {
			UIEvent event(this, UIEvent::EVENT_13, getClientSizeInt16());
			postEvent(event);
		}
		break;
		case WM_KILLFOCUS: {
			UIEvent event(this, UIEvent::EVENT_12, getClientSizeInt16());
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
				G3D::Vector2 position((float)(short)(lParam & 0xffff), (float)(short)((unsigned long)lParam >> 16));
				postMouseEvent(mouseMessageToEventType((int)message), position);
				updateMouseWanted(position);
			}
			break;
		case WM_MOUSEWHEEL: {
			G3D::Vector2 position((float)(short)(lParam & 0xffff), (float)(short)((unsigned long)lParam >> 16));
			postMouseEvent(wParam > 0.0 ? 8 : 9, position);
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
				UINT virtualKey = MapVirtualKeyEx(scanCode, 1, layout);
				if (!virtualKey)
					virtualKey = sdlKeyToVirtualKey(key);
				switch (virtualKey)
				{
				case VK_SNAPSHOT:
					::PostMessage(mainFrame->m_hWnd, WM_COMMAND, MAKEWPARAM(0x80fc, 1), 0);
					break;
				default:
					if (static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd)->gameLayout)
						break;
				case VK_F1:
				case VK_F4: {
					UINT character = MapVirtualKeyEx(virtualKey, 2, layout);
					int flags = ((mod & KMOD_ALT) ? FALT : 0) | ((mod & KMOD_CTRL) ? FCONTROL : 0) |
					            ((mod & KMOD_SHIFT) ? FSHIFT : 0);
					bool handled = false;
					for (unsigned int j = 0; j < numAccelerators; ++j)
					{
						const ACCEL& accel = accelerators[j];
						bool matches = (accel.fVirt & FVIRTKEY) ? accel.key == virtualKey : accel.key == (char)character;
						if (matches && flags == (accel.fVirt & (FSHIFT | FCONTROL | FALT)))
						{
							::PostMessage(mainFrame->m_hWnd, WM_COMMAND, MAKEWPARAM(accelerators[j].cmd, 1), 0);
							handled = true;
							break;
						}
					}
					if (handled)
						continue;
				}
				}
			}
			UIEvent event(this, down ? UIEvent::KEY_DOWN : UIEvent::KEY_UP, key, mod);
			postEvent(event);
		}
	}
}

// Converts one mouse axis reading into a 2D delta.
G3D::Vector2 mouseDataToDelta(const DxDeviceObjectData& data)
{
	G3D::Vector2 result(0.0f, 0.0f);
	float value = (float)(int)data.dwData;
	if (data.dwOfs == 0)
		result.x = value;
	else
		result.y = value;
	return result;
}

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

static inline float signOf(float v)
{
	return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f);
}

// Pushes each component of a vector further from zero by a fixed amount.
G3D::Vector2 extendFromZero(const G3D::Vector2& in, int n)
{
	G3D::Vector2 out(in);
	out.x += signOf(in.x) * (float)n;
	out.y += signOf(in.y) * (float)n;
	return out;
}

// Keeps the cursor inside a screen margin and passes the overflow on as camera delta.
void wrapMouseBorder(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int margin, float f)
{
	const float kx = d.x * 0.5f;
	const float ky = 0.5f * d.y;
	const float m = (float)margin;

	RBX::Rect r(G3D::Vector2(m - kx, m - ky), G3D::Vector2(kx - m, ky - m));

	G3D::Vector2 pos(c.x, c.y);
	RBX::Rect other(pos, pos);
	r.unionWith(other);

	// INFERRED: the Rect is laid out as { Vector2 min; Vector2 max; }
	const G3D::Vector2* corners = reinterpret_cast<const G3D::Vector2*>(&r);

	G3D::Vector2 v(a.x + pos.x, a.y + pos.y);
	pos = v.clamp(corners[0], corners[1]);

	float dx = v.x - pos.x;
	float dy = v.y - pos.y;

	c.x = pos.x + dx * f;
	c.y = pos.y + dy * f;

	b.x += dx;
	b.y += dy;
}

void wrapMouseDragging(const G3D::Vector2& input, G3D::Vector2& output, G3D::Vector2& last, const G3D::Vector2& size)
{
	wrapMouseBorder(input, output, last, size, 6, 0.0f);
}

// Edge wrapping for full screen: only horizontal overflow moves the camera.
void wrapMouseFullScreen(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
	float t = a.y + c.y;
	wrapMouseBorder(a, b, c, d, 6, 0.0f);
	b.y = 0.0f;
	c.y = t;
	float v = -(d.y * 0.5f - 2.0f);
	c.y = std::max(v, c.y);
}

// Edge wrapping for windowed mode with a wider margin.
void wrapMouseWindowed(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
	float y = a.y + c.y;
	wrapMouseBorder(a, b, c, d, 20, 0.05f);
	b.y = 0.0f;
	c.y = y;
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
