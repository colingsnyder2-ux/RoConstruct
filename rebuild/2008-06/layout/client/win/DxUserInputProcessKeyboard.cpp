// =============================================================================
// DxUserInputProcessKeyboard.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DxUserInputProcessKeyboard.cpp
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

// INFERRED: CMainFrame.h is not included (XTP/MarshaledListener chain does not compile here); the +0x104 flag is read
#include "util/DxUserInput.h"
// STATUS: near miss, 724 B vs 738 (accelerator loop now matches the target; the target lays the PrintScreen post and the accelerator block out of line after ret, reads dwData/dwOfs through a &data[i].dwData induction pointer, and keeps the virtual key in a stack slot with ebp reused as the ACCEL pointer). Rejected: switch forms, inlined multi-return helper, do/while, goto, by-reference match helper, volatile vk.
#include "v8datamodel/DataModel.h"

int getSDLModState(const unsigned char* keys);
int dikToSDLKey(int key);
int __cdecl sdlKeyToVirtualKey(int index);

struct MainFrameFlagView
{
	char pad[0x104];
	bool state104;   // CMainFrame::state104
};

namespace RBX
{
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
				else if (virtualKey == VK_F1 || virtualKey == VK_F4 || !reinterpret_cast<MainFrameFlagView*>(AfxGetApp()->m_pMainWnd)->state104)
				{
					UINT character = MapVirtualKeyEx(virtualKey, 2, layout);
					int flags = ((mod & KMOD_ALT) ? FALT : 0) | ((mod & KMOD_CTRL) ? FCONTROL : 0) | ((mod & KMOD_SHIFT) ? FSHIFT : 0);
					bool handled = false;
					for (unsigned int j = 0; j < numAccelerators; ++j)
					{
						const ACCEL& accel = accelerators[j];
						if (accel.fVirt & FVIRTKEY)
						{
							if (accel.key != virtualKey)
								continue;
						}
						else if (accel.key != (char)character)
							continue;
						if (flags == (accel.fVirt & (FSHIFT | FCONTROL | FALT)))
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
}
