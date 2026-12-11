// =============================================================================
// DxUserInputRecovery_00467ad0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/DxUserInputRecovery_00467ad0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#ifdef NATIVE_DXUSERINPUT_TOOLBOX_PENDING
#include <afxwin.h>
#include "util/Events.h"
using namespace RBX; // MarshaledListener.h names Listener<> unqualified at global scope
#include "CMainFrame.h"
#endif
#include "util/DxUserInput.h"
#include "util/standardout.h"
#ifdef NATIVE_DXUSERINPUT_TOOLBOX_PENDING
#include "v8datamodel/DataModel.h"
#include "v8tree/Verb.h"
#endif

namespace RBX
{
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
			}
			return false;
		}
		return true;
	}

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
				UIEvent event(this, UIEvent::EVENT_13, sub_00467440());
				postEvent(event);
			}
			break;
		case WM_KILLFOCUS:
			{
				UIEvent event(this, UIEvent::EVENT_12, sub_00467440());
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
				postMouseEvent(sub_00469f00((int)message), position);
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
		if (mainFrame->state104 && sub_004306c0())
		{
			DataModel::Lock lock(sub_004306c0());
			if (Verb* verb = sub_004306c0()->getVerb("ToggleToolbox"))
				return verb->isEnabled();
		}
		return true;
	}
#endif
}
