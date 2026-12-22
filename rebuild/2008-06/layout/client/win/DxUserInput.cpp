// 2008-06 RBX::DxUserInput (004675e0..004690f0): DirectInput 8 keyboard/mouse input source. Inactive native unit.
// Byte-exact against the target (native-asm --obj, relocations masked): 00467530 00467550 004675e0 00467720 004677f0
// 00467a90 00467bf0 00467c50 00467cb0 00468050 004680c0 00468520 004689c0 00468a60 00468b20 00468e70 00469070 00469080
// 00469090 and the deleting destructor 004690d0.
// Close but not exact (see comments at each body): 00467670 00467ad0 00467b50 (the target multiplies by a dword 0.5f
// loaded into a register; every source form tried here makes MSVC load a qword constant and fimul one operand),
// 00467880 (target calls the imported std::string::c_str), 00467f10 (stack frame), 004684a0 (UIEvent temporaries),
// 00468e90 (472 = 472 bytes since batch 25: the redundant DirectInput test comes from the inlined by-reference release
// helper; the only remaining difference is the Stepped removeListener offset, 0x170 in the target vs 0x150 here,
// because the core util/RunStateOwner.h RunService places that Notifier at 0x150).
// 00467a00 postEvent: exact since batch 25 (through the header's func_00577460 conduit).
// Not recovered: 004681b0 processKeyboard (guarded), 004685b0 processMouse (near miss, batch 39), 00467d50, 00468b90 window message handler,
// 004690f0 constructor: recovered below, byte-identical to the target except the Stepped addListener offset (0x150 here
// vs 0x170, the native RunService header places that Notifier differently); also built here: DxCriticalSection 004328c0
// (exact). postEvent / processKeyboard (needs CMainFrame member +0x104) / processMouse / 00468b90 / 00467d50 stay open.
// (the last two lines of the old list: 004690f0 is no longer open)
#ifdef NATIVE_DXUSERINPUT_KEYBOARD_PENDING
// processKeyboard 004681b0 reads CMainFrame::state104 (+0x104) of the application main window. Included first, as
// the CMainFrame units do: the XTP headers need the windows.h min / max macros, which G3D/g3dmath.h (48, `#undef min`)
// and G3D/platform.h (NOMINMAX around windows.h) remove (batch 39: XTPVC50Helpers.h 542 C3861 'min' / 'max' gone).
#include "CMainFrame.h"
#endif
#include "util/DxUserInput.h"
#include "v8datamodel/DataModel.h"
#include "util/Object.h"
#include "v8datamodel/Workspace.h"   // processMouse 004685b0 calls Workspace::onWrapMouse 005a0220 (through /I{headers}/variants/uievent-native)

// Identity-tier placeholder helpers (bodies byte-proved in Inferred_00469f50.cpp / Inferred_00469360.cpp /
// Inferred_00469c60.cpp), all cdecl: keyboard state -> SDLMod, DIK scan code -> SDLKey, SDLKey -> virtual key.
int getSDLModState(const unsigned char* keys);
int dikToSDLKey(int key);
int __cdecl sdlKeyToVirtualKey(int index);
// buffered mouse read as a delta vector (dwOfs 0 -> x, otherwise y, both from the signed dwData).
G3D::Vector2 sub_00469340(const DxDeviceObjectData& data);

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
		DxPropDword prop = { 0x14, 0x10, 0, 0, 0x800 };
		check(mouse->SetProperty((const GUID*)1, &prop));
	}

	// 004675e0: the keyboard device (GUID_SysKeyboard, c_dfDIKeyboard) with the same buffer size
	void DxUserInput::createKeyboard()
	{
		check(directInput->CreateDevice(GUID_SysKeyboard, &keyboard, NULL));
		check(keyboard->SetDataFormat(c_dfDIKeyboard));
		DxPropDword prop = { 0x14, 0x10, 0, 0, 0x800 };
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
				G3D::Vector2 offset = position - clientRect().center();
#ifdef DXUSERINPUT_HEADER_RETURNS_VECTOR2_004672E0
				// 00467670 pushes (&returnSlot esp+0xc, &offset esp+4, -10) and copies the returned eax into +0x60
				// without zeroing the slot: 004672e0 returns its Vector2 by value through the hidden pointer (header
				// proposal for util/DxUserInput.h). Measured batch 47: 168 = 168 bytes; only the frame is left (target
				// sub esp,0x20 keeps the Rect2D temporary at esp+0x14 apart from the return slot; here 0x18, shared).
				lastPosition = sub_004672e0(offset, -10);
#else
				lastPosition = sub_004672e0(offset, offset, -10);
#endif
				mouseAcquired = true;
				dragging = false;
			}
		}
	}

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

	// 00467ad0 (116 = 116 bytes; parked). The unit's /fp:fast (evidence: processMouse 004685b0 multiplies by the dword
	// reciprocal 1/120 and keeps 0.0f on the x87 stack) now loads 0.5f as a dword like the target; the only remaining
	// difference is one x87 schedule: the target finishes both multiplies (`fmulp st(1); fxch st(1)`) before the first
	// add, this build adds x first (`fxch st(2)`, then `fmulp`). Rejected: `Vector2(w, h) * 0.5f + lastPosition` and
	// `lastPosition + Vector2(w, h) * 0.5f` (118 B, `fld x; faddp st(2)`); the earlier per-component form (114 B, fimul).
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

	// 00467b50 (open). Header proposal (util/DxUserInput.h): 004672e0 returns the Vector2 by value through the hidden
	// pointer (`G3D::Vector2 sub_004672e0(const G3D::Vector2&, int)`; the target adds from the returned eax and never
	// zero-initializes the temporary). Measured with a trial-only local overload and `half = Vector2(w, h) * 0.5f`:
	// 148 = 148 bytes, one `lea edx` / `push esi` interleave left.
	G3D::Vector2 DxUserInput::getBiasedCenterPosition()
	{
		mutex.Lock();
		CRect rect;
		window->GetClientRect(&rect);
		G3D::Vector2 half((float)rect.Width() * 0.5f, (float)rect.Height() * 0.5f);
		G3D::Vector2 bias;
		sub_004672e0(bias, lastPosition, 10);
		G3D::Vector2 result = bias + half;
		mutex.Unlock();
		return result;
	}

	// 00467bf0
	G3D::Vector2 DxUserInput::getWindowCursorPosition()
	{
		CComCritSecLock<DxCriticalSection> lock(mutex);
		POINT point;
		::GetCursorPos(&point);
		window->ScreenToClient(&point);
		return G3D::Vector2((float)point.x, (float)point.y);
	}

	// 00467c50 (slot 0)
	G3D::Vector2 DxUserInput::getCursorPosition()
	{
		mutex.Lock();
		G3D::Vector2 result = mouseAcquired ? getCenteredPosition() : getWindowCursorPosition();
		mutex.Unlock();
		return result;
	}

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

	// 00468e70 (Stepped listener at +0x28)
	void DxUserInput::onEvent(const RunService*, Stepped)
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
		case 1:
			{
				std::string name(device == keyboard ? "Keyboard " : "Mouse ");
				StandardOut::singleton()->print(MESSAGE_ERROR, (name + "DI_BUFFEROVERFLOW!\n").c_str());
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

	// 00467f10: turn a raw mouse delta into the delta/position pair for the current wrap mode
	void DxUserInput::applyMouseDelta(const G3D::Vector2& input, G3D::Vector2& output)
	{
		switch (wrapMode)
		{
		case WRAP_AUTO:
			if (isMovementKeyDown() || dragging)
			{
				sub_0046a100(input, output, lastPosition, getClientSizeInt16());
			}
			else if (sub_00467d50())
			{
				sub_004692f0(input, output, lastPosition);
			}
			else if (clientOriginIsScreenOrigin())
			{
				sub_0046a130(input, output, lastPosition, getClientSizeInt16());
			}
			else
			{
				sub_0046a1b0(input, output, lastPosition, getClientSizeInt16());
			}
			break;
		case WRAP_CENTER:
			sub_00469320(input, output, lastPosition);
			break;
		}
	}

	// 00467a00: hand the event to the DataModel under its lock (DataModel::Lock 00411b40 / ~Lock 005773c0 from a
	// shared_ptr<const DataModel> copy of +0x180). The DataModel member at 00577460 has no declaration in the core
	// DataModel.h, so the call goes through the header's INFERRED conduit func_00577460 (ECX = the DataModel pointer).
	void DxUserInput::postEvent(const UIEvent& event)
	{
		DataModel::Lock lock(dataModel);
		reinterpret_cast<DxUserInput*>(dataModel.get())->func_00577460(event);
	}

	// 004684a0: mouse button 3 / 4 toggle the drag flag, then the event goes to the DataModel.
	// The target stores the zero mouseDelta words straight into the event (no Vector2int16 temporary) after the
	// UIEvent(userInput, eventType, Vector2int16 position, Vector2int16 size) : ..., mouseDelta(0, 0), windowSize(size).
	// The core util/UIEvent2008.h does not declare that constructor (proposal to its owner). Measured in batch 39 with
	// a scratch copy of util/UIEvent2008.h holding it (not kept): postMouseEvent 004684a0 and its two inlined copies in
	// processMouse 004685b0 are then byte-identical (both exact, with CWnd::PostMessage 004112a0 and the processMouse
	// EH handler 007c36e1). Until the header has it, the five-argument constructor with a Vector2int16(0, 0)
	// temporary is used (121 B against 113: the temporary is materialized before the window-size call).
	// 004684a0 is this body; processMouse 004685b0 is defined further below.
	void DxUserInput::postMouseEvent(int eventType, const G3D::Vector2& position)
	{
		if (eventType == 3)
			dragging = true;
		else if (eventType == 4)
			dragging = false;
		G3D::Vector2int16 mousePosition(position);
#ifdef UIEVENT_HEADER_DECLARES_POSITION_SIZE_CTOR
		UIEvent event(this, (UIEvent::EventType)eventType, mousePosition, getClientSizeInt16());
#else
		UIEvent event(this, (UIEvent::EventType)eventType, mousePosition, G3D::Vector2int16(0, 0), getClientSizeInt16());
#endif
		postEvent(event);
	}

	// 004681b0 (called only by the Heartbeat poll 004689c0, which the header names
	// processKeyboard): drain the buffered keyboard data under the DataModel lock. While the main frame exists, a key
	// press whose virtual key (MapVirtualKeyEx type 1, else sdlKeyToVirtualKey) is PrintScreen posts WM_COMMAND 0x80fc; for
	// F1, F4, or any key while CMainFrame::state104 is clear, a matching ACCEL entry (type 2 character for non-FVIRTKEY
	// entries, FSHIFT/FCONTROL/FALT from the SDLMod bits) is posted to the frame as WM_COMMAND instead of a key event.
	// PENDING (NATIVE_DXUSERINPUT_KEYBOARD_PENDING): the XTP min / max failure is fixed by including CMainFrame.h first
	// (top of this unit, batch 39). The only remaining blocker is the core util/MarshaledListener.h, which closes
	// namespace RBX before the MarshaledListener template (the stray `}` at line 19; proposal to its owner). Batch 39
	// measured once against a scratch copy of the header tree with that line removed: the unit compiles (101 rows,
	// no baseline exact lost) and this body is 723 B against 738, the same as the earlier stand-in measurement. Measured with a cast stand-in for the state104 read (trial only, not
	// kept): 723 vs 738 bytes, same frame (0xa040). Remaining diff: the target walks the DIDEVICEOBJECTDATA array
	// through &data[i].dwData (`mov ebx,[eax]; mov ebp,[eax-4]`, this build uses the element base), keeps the virtual
	// key in a stack slot for the accelerator compare (`cmp eax,[esp+0x14]`), and places the PrintScreen post out of
	// line after the return. Rejected: a materialized `same` bool / BYTE flags / char character (714 B, frame
	// 0xa03c), `accel.key == vk : accel.key == (char)ch` ternary of comparisons (756 B, sete), a found-index loop
	// (759 B), and `if (vk != VK_SNAPSHOT) {...} else post` (723 B, more diff lines).
#ifdef NATIVE_DXUSERINPUT_KEYBOARD_PENDING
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
			bool down = (data[i].dwData & 0x80) != 0;
			UINT scanCode = data[i].dwOfs;
			SDLMod mod = (SDLMod)getSDLModState(keyState);
			SDLKey key = (SDLKey)dikToSDLKey(scanCode);
			if (down && mainFrame)
			{
				static HKL layout = GetKeyboardLayout(0);
				UINT virtualKey = MapVirtualKeyEx(scanCode, 1, layout);
				if (!virtualKey)
					virtualKey = sdlKeyToVirtualKey(key);
				if (virtualKey == VK_SNAPSHOT)
					::PostMessage(mainFrame->m_hWnd, WM_COMMAND, MAKEWPARAM(0x80fc, 1), 0);
				else if (virtualKey == VK_F1 || virtualKey == VK_F4 || !static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd)->state104)
				{
					UINT character = MapVirtualKeyEx(virtualKey, 2, layout);
					int flags = ((mod & KMOD_ALT) ? FALT : 0) | ((mod & KMOD_CTRL) ? FCONTROL : 0) | ((mod & KMOD_SHIFT) ? FSHIFT : 0);
					bool handled = false;
					for (unsigned int j = 0; j < numAccelerators; ++j)
					{
						const ACCEL& accel = accelerators[j];
						if (accel.key == ((accel.fVirt & FVIRTKEY) ? virtualKey : (char)character)
							&& (accel.fVirt & (FSHIFT | FCONTROL | FALT)) == flags)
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
			UIEvent event(this, down ? UIEvent::KEY_DOWN : UIEvent::KEY_UP, key, mod);
			postEvent(event);
		}
	}
#endif

	// 004685b0 (header name processMouse, called only by the Heartbeat poll
	// 004689c0): drain up to 0x800 buffered DirectInput mouse records (readDeviceData 00467880 on the mouse at +0x178;
	// a failed read clears mouseAcquired +0x192) and dispatch on DIDEVICEOBJECTDATA::dwOfs through the jump table at
	// 00468990: DIMOFS_X / DIMOFS_Y (0 / 4) accumulate the wrapped delta (00469340, applyMouseDelta 00467f10), DIMOFS_Z
	// (8) posts MOUSE_WHEEL_FORWARD / BACKWARD by the sign of dwData * (1 / 120.0f) (float 0081c3e4), DIMOFS_BUTTON0 /
	// BUTTON1 (0xc / 0xd) post message 0x4bb to the client window (+0x16c, m_hWnd +0x20) and a left / right button
	// down (dwData 0x80) or up event (postMouseEvent 004684a0). Afterwards, under the DataModel lock, a non-zero delta
	// goes to Workspace::onWrapMouse 005a0220 (workspace +0x204) and posts MOUSE_DELTA then MOUSE_MOVE; a move without
	// delta posts MOUSE_MOVE only.
	// Batch 39: no longer guarded. v8datamodel/Workspace.h (onWrapMouse 005a0220) now compiles here through the
	// include-path profile /I{headers}/variants/uievent-native, whose util/UIEvent.h forwards to util/UIEvent2008.h, so the
	// target reloads the window pointer into eax as the inline afxwin.inl body does). Remaining difference
	// (1050 B against 1026): only the two inlined postMouseEvent copies after the loop, which materialize the
	// Vector2int16(0, 0) delta temporary (see 004684a0 above: the core util/UIEvent2008.h lacks the
	// position / size constructor); with that constructor in a scratch header copy this body is byte-identical.
	// Rejected earlier: the source case order X/Y, Z, BUTTON0, BUTTON1 (1022 B, button tails merged, qword constants
	// before /fp:fast).
	// 004685b0 is this body (processMouse; postMouseEvent is 004684a0 above).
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
				postMouseEvent(data[i].dwData == 0x80 ? UIEvent::MOUSE_RIGHT_BUTTON_DOWN : UIEvent::MOUSE_RIGHT_BUTTON_UP,
							   getCursorPosition());
				break;
			case 0:   // DIMOFS_X
			case 4:   // DIMOFS_Y
				moved = true;
				applyMouseDelta(sub_00469340(data[i]), delta);
				break;
			case 8:   // DIMOFS_Z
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
			runService->Notifier<RunService, Heartbeat>::addListener(static_cast<Listener<RunService, Heartbeat>*>(this));
		if (runService)
			runService->Notifier<RunService, Stepped>::addListener(static_cast<Listener<RunService, Stepped>*>(this));
	}

	// INFERRED helper (no address: always inlined): release through a reference so the inlined test reloads the
	// member, which is what keeps the target's second test of +0x174 after the caller's own check.
	template<class T> inline void releaseDxInterface(CComPtr<T>& ptr)
	{
		if (ptr)
		{
			ptr.p->Release();
			ptr.p = NULL;
		}
	}

	// 00468e90
	DxUserInput::~DxUserInput()
	{
		if (runService)
			runService->Notifier<RunService, Heartbeat>::removeListener(static_cast<Listener<RunService, Heartbeat>*>(this));
		if (runService)
			runService->Notifier<RunService, Stepped>::removeListener(static_cast<Listener<RunService, Stepped>*>(this));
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
		// The target tests +0x174 twice (`cmp [esi+0x174],0` then reload/test) with no call in between.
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
}

// 2008-06 004672a0..00467497: the out-of-line RBX::UIEvent window-size constructor and three DxUserInput client-rect
// helpers. Every caller (DxUserInput 00467ad0 / 00467f10 / 004684a0 / 00468b90) calls them out of line, so they come
// from a translation unit other than DxUserInput.cpp (defined there, /Ob2 would expand them into those callers).
// Formerly this file held a analog of 004672a0 (a volatile-field struct named CSettingsDialog); it is replaced
// by the real constructor, identified from util/UIEvent2008.h (0x14-byte event, windowSize +0x10) and its callers.

namespace RBX
{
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
}

#include <G3D/Vector2.h>

void __cdecl f(G3D::Vector2* result, const int* input)
{
    result->x = 0.0f;
    if (input[0] == 0) {
        result->y = 0.0f;
        result->x = (float)input[1];
    } else {
        result->y = 0.0f;
        result->y = (float)input[1];
    }
}

// INFERRED: sub_004692f0 (placeholder name for 004692f0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "util/Name.h"
#include <afxwin.h>
#include "util/Events.h"
#include "v8tree/Verb.h"
#include "util/standardout.h"

void sub_004692f0(const G3D::Vector2& input, G3D::Vector2& first, G3D::Vector2& second)
{
    const G3D::Vector2& zero = G3D::Vector2::zero();
    first.x = zero.x;
    first.y = zero.y;
    second.x = input.x + second.x;
    second.y = input.y + second.y;
}

// 00469320: real name from the identity registry; body byte-proved against the native headers (named lane)

struct DxUserInput;

void __cdecl Add(struct DxUserInput* a, struct DxUserInput* b)
{
	float* pa = reinterpret_cast<float*>(a);
	float* pb = reinterpret_cast<float*>(b);
	pb[0] += pa[0];
	pb[1] += pa[1];
}

// INFERRED: dikToSDLKey (INFERRED name for 00469360 from its body)

int dikToSDLKey(int key)
{
    static bool initialized = false;
    static int table[256];
    if (!initialized)
    {
        for (int i = 0; i < 256; ++i)
            table[i] = 0;
        table[1] = 0x1b;
        table[2] = '1'; table[3] = '2'; table[4] = '3'; table[5] = '4'; table[6] = '5';
        table[7] = '6'; table[8] = '7'; table[9] = '8'; table[10] = '9'; table[11] = '0';
        table[12] = '-'; table[13] = '='; table[14] = 8; table[15] = 9;
        table[16] = 'q'; table[17] = 'w'; table[18] = 'e'; table[19] = 'r'; table[20] = 't';
        table[21] = 'y'; table[22] = 'u'; table[23] = 'i'; table[24] = 'o'; table[25] = 'p';
        table[26] = '['; table[27] = ']'; table[28] = 0xd; table[29] = 0x132;
        table[30] = 'a'; table[31] = 's'; table[32] = 'd'; table[33] = 'f'; table[34] = 'g';
        table[35] = 'h'; table[36] = 'j'; table[37] = 'k'; table[38] = 'l';
        table[39] = ';'; table[40] = '\''; table[41] = '`'; table[42] = 0x130;
        table[43] = '\\'; table[86] = '\\';
        table[44] = 'z'; table[45] = 'x'; table[46] = 'c'; table[47] = 'v'; table[48] = 'b';
        table[49] = 'n'; table[50] = 'm'; table[51] = ','; table[52] = '.'; table[53] = '/';
        table[54] = 0x12f; table[55] = 0x10c; table[56] = 0x134; table[57] = ' '; table[58] = 0x12d;
        table[59] = 0x11a; table[60] = 0x11b; table[61] = 0x11c; table[62] = 0x11d; table[63] = 0x11e;
        table[64] = 0x11f; table[65] = 0x120; table[66] = 0x121; table[67] = 0x122; table[68] = 0x123;
        table[69] = 0x12c; table[70] = 0x12e;
        table[71] = 0x107; table[72] = 0x108; table[73] = 0x109; table[74] = 0x10d;
        table[75] = 0x104; table[76] = 0x105; table[77] = 0x106; table[78] = 0x10e;
        table[79] = 0x101; table[80] = 0x102; table[81] = 0x103; table[82] = 0x100; table[83] = 0x10a;
        table[87] = 0x124; table[88] = 0x125;
        table[100] = 0x126; table[101] = 0x127; table[102] = 0x128;
        table[141] = 0x110; table[156] = 0x10f; table[157] = 0x131;
        table[181] = 0x10b; table[183] = 0x13d; table[184] = 0x133;
        table[197] = 0x13; table[199] = 0x116; table[200] = 0x111; table[201] = 0x118;
        table[203] = 0x114; table[205] = 0x113; table[207] = 0x117; table[208] = 0x112;
        table[209] = 0x119; table[210] = 0x115; table[211] = 0x7f;
        table[219] = 0x136; table[220] = 0x135; table[221] = 0x13f;
        initialized = true;
    }
    return table[key];
}

// INFERRED: sdlKeyToDIK (INFERRED name for 004697e0 from its body)

int sdlKeyToDIK(int key)
{
	static int table[323];
	static bool initialized;
	if (!initialized)
	{
		for (int i = 0; i < 323; ++i)
			table[i] = 0;
		table[27] = 0x01;
		table[49] = 0x02;
		table[50] = 0x03;
		table[51] = 0x04;
		table[52] = 0x05;
		table[53] = 0x06;
		table[54] = 0x07;
		table[55] = 0x08;
		table[56] = 0x09;
		table[57] = 0x0a;
		table[48] = 0x0b;
		table[45] = 0x0c;
		table[61] = 0x0d;
		table[8] = 0x0e;
		table[9] = 0x0f;
		table[113] = 0x10;
		table[119] = 0x11;
		table[101] = 0x12;
		table[114] = 0x13;
		table[116] = 0x14;
		table[121] = 0x15;
		table[117] = 0x16;
		table[105] = 0x17;
		table[111] = 0x18;
		table[112] = 0x19;
		table[91] = 0x1a;
		table[93] = 0x1b;
		table[13] = 0x1c;
		table[306] = 0x1d;
		table[97] = 0x1e;
		table[115] = 0x1f;
		table[100] = 0x20;
		table[102] = 0x21;
		table[103] = 0x22;
		table[104] = 0x23;
		table[106] = 0x24;
		table[107] = 0x25;
		table[108] = 0x26;
		table[59] = 0x27;
		table[39] = 0x28;
		table[96] = 0x29;
		table[304] = 0x2a;
		table[92] = 0x56;
		table[122] = 0x2c;
		table[120] = 0x2d;
		table[99] = 0x2e;
		table[118] = 0x2f;
		table[98] = 0x30;
		table[110] = 0x31;
		table[109] = 0x32;
		table[44] = 0x33;
		table[46] = 0x34;
		table[47] = 0x35;
		table[303] = 0x36;
		table[268] = 0x37;
		table[308] = 0x38;
		table[32] = 0x39;
		table[301] = 0x3a;
		table[282] = 0x3b;
		table[283] = 0x3c;
		table[284] = 0x3d;
		table[285] = 0x3e;
		table[286] = 0x3f;
		table[287] = 0x40;
		table[288] = 0x41;
		table[289] = 0x42;
		table[290] = 0x43;
		table[291] = 0x44;
		table[300] = 0x45;
		table[302] = 0x46;
		table[263] = 0x47;
		table[264] = 0x48;
		table[265] = 0x49;
		table[269] = 0x4a;
		table[260] = 0x4b;
		initialized = true;
		table[261] = 0x4c;
		table[262] = 0x4d;
		table[270] = 0x4e;
		table[257] = 0x4f;
		table[258] = 0x50;
		table[259] = 0x51;
		table[256] = 0x52;
		table[266] = 0x53;
		table[292] = 0x57;
		table[293] = 0x58;
		table[294] = 0x64;
		table[295] = 0x65;
		table[296] = 0x66;
		table[272] = 0x8d;
		table[271] = 0x9c;
		table[305] = 0x9d;
		table[267] = 0xb5;
		table[317] = 0xb7;
		table[307] = 0xb8;
		table[19] = 0xc5;
		table[278] = 0xc7;
		table[273] = 0xc8;
		table[280] = 0xc9;
		table[276] = 0xcb;
		table[275] = 0xcd;
		table[279] = 0xcf;
		table[274] = 0xd0;
		table[281] = 0xd1;
		table[277] = 0xd2;
		table[127] = 0xd3;
		table[310] = 0xdb;
		table[309] = 0xdc;
		table[319] = 0xdd;
	}
	return table[key];
}

// INFERRED: sdlKeyToVirtualKey (INFERRED name for 00469c60 from its body)

int __cdecl sdlKeyToVirtualKey(int index)
{
    static int keyMap[0x143];
    static bool initialized = false;

    if (!initialized)
    {
        for (int i = 0; i < 0x143; ++i)
            keyMap[i] = 0;
        keyMap[0xd] = 0xd;
        keyMap[0x10f] = 0xd;
        keyMap[0x13c] = 0x2a;
        keyMap[0x13d] = 0x2c;
        keyMap[0x1b] = 0x1b;
        keyMap[0x8] = 0x8;
        keyMap[0x9] = 0x9;
        keyMap[0x132] = 0xa2;
        keyMap[0x130] = 0xa0;
        keyMap[0x5c] = 0xe2;
        keyMap[0x12f] = 0xa1;
        keyMap[0x10c] = 0x6a;
        keyMap[0x134] = 0xa4;
        keyMap[0x20] = 0x20;
        keyMap[0x12d] = 0x14;
        keyMap[0x11a] = 0x70;
        keyMap[0x11b] = 0x71;
        keyMap[0x11c] = 0x72;
        keyMap[0x11d] = 0x73;
        keyMap[0x11e] = 0x74;
        keyMap[0x11f] = 0x75;
        keyMap[0x120] = 0x76;
        keyMap[0x121] = 0x77;
        keyMap[0x122] = 0x78;
        keyMap[0x123] = 0x79;
        keyMap[0x12c] = 0x90;
        keyMap[0x12e] = 0x91;
        keyMap[0x107] = 0x67;
        keyMap[0x108] = 0x68;
        keyMap[0x109] = 0x69;
        keyMap[0x10d] = 0x6d;
        keyMap[0x104] = 0x64;
        keyMap[0x105] = 0x65;
        keyMap[0x106] = 0x66;
        keyMap[0x10e] = 0x6b;
        keyMap[0x101] = 0x61;
        keyMap[0x102] = 0x62;
        keyMap[0x103] = 0x63;
        keyMap[0x100] = 0x60;
        keyMap[0x10a] = 0x6e;
        keyMap[0x124] = 0x7a;
        keyMap[0x125] = 0x7b;
        keyMap[0x126] = 0x7c;
        keyMap[0x127] = 0x7d;
        keyMap[0x128] = 0x7e;
        keyMap[0x131] = 0xa3;
        keyMap[0x10b] = 0x6f;
        keyMap[0x133] = 0xa5;
        keyMap[0x116] = 0x24;
        keyMap[0x111] = 0x26;
        keyMap[0x118] = 0x21;
        keyMap[0x114] = 0x25;
        keyMap[0x113] = 0x27;
        keyMap[0x117] = 0x23;
        keyMap[0x112] = 0x28;
        keyMap[0x119] = 0x22;
        keyMap[0x115] = 0x2d;
        keyMap[0x7f] = 0x2e;
        keyMap[0x136] = 0x5b;
        keyMap[0x135] = 0x5c;
        keyMap[0x13f] = 0x5d;
        initialized = true;
    }
    return keyMap[index];
}

// INFERRED: mouseMessageToEventType (INFERRED name for 00469f00 from its body)

int __cdecl mouseMessageToEventType(int code)
{
    switch (code)
    {
    case 512:
        return 5;
    case 513:
        return 3;
    case 514:
        return 1;
    case 515:
        return 4;
    case 516:
        return 2;
    case 517:
        return 0;
    default:
        return 0;
    }
}

// INFERRED: getSDLModState (INFERRED name for 00469f50 from its body)

int getSDLModState(const unsigned char* keys)
{
    int result = 0;
    if (keys[0x2a] & 0x80)
        result = 1;
    if (keys[0x36] & 0x80)
        result |= 2;
    if (keys[0x1d] & 0x80)
        result |= 0x40;
    if (keys[0x9d] & 0x80)
        result |= 0x80;
    if (keys[0x38] & 0x80)
        result |= 0x100;
    if (keys[0x38] & 0x80)
        result |= 0x200;
    return result;
}

// 0046a1b0 (caller DxUserInput::applyMouseDelta 00467f10): sub_0046a010 with
// count 20 (0x14) and 0.05f (0081c430), then the vertical delta is dropped and the position keeps a.y + c.y.

void __cdecl sub_0046a010(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int n, float f); // 0046a010 (Inferred_0046a100.cpp)

void sub_0046a1b0(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
	float y = a.y + c.y;
	sub_0046a010(a, b, c, d, 20, 0.05f);
	b.y = 0.0f;
	c.y = y;
}

// ---- merged from DxUserInput_mouseDeltaFilter.cpp ----
// INFERRED: signature spelled as DxUserInput.h declares it (callers 00467f10..: input, output, last, size); the four cdecl stack
// dwords are identical to the former (int, int, int, int) spelling, only the decorated name differed (one-build link: unresolved).
void __cdecl sub_0046a010(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d, int n, float f); // 0046a010 (Inferred_0046a010.cpp)

void __cdecl sub_0046a100(const G3D::Vector2& a, G3D::Vector2& b, G3D::Vector2& c, const G3D::Vector2& d)
{
    sub_0046a010(a, b, c, d, 6, 0.0f);
}

// ---- merged from DxUserInput_processMessage.cpp ----
#ifdef NATIVE_DXUSERINPUT_TOOLBOX_PENDING
#endif

namespace RBX
{

	// tl: RBX::DxUserInput::readDeviceData defined in layout/client/win/DxUserInput.cpp (LNK4006 dup cut)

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
				UIEvent event(this, UIEvent::EVENT_13, getClientSizeInt16());
				postEvent(event);
			}
			break;
			case WM_KILLFOCUS:
			{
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
			case WM_MOUSEWHEEL:
			{
				G3D::Vector2 position((float)(short)(lParam & 0xffff), (float)(short)((unsigned long)lParam >> 16));
				postMouseEvent(wParam > 0.0 ? 8 : 9, position);
			}
			break;
			case WM_ENTERMENULOOP:
			case WM_ENTERSIZEMOVE:
			return;
		}
	}

#ifdef NATIVE_DXUSERINPUT_TOOLBOX_PENDING
	bool DxUserInput::isToolboxEnabled()
	{
		CMainFrame* mainFrame = static_cast<CMainFrame*>(AfxGetApp()->m_pMainWnd);
		if (mainFrame->state104 && getActiveDocDataModel())
		{
			DataModel::Lock lock(getActiveDocDataModel());
			if (Verb* verb = getActiveDocDataModel()->getVerb("ToggleToolbox"))
				return verb->isEnabled();
		}
		return true;
	}
#endif
}
