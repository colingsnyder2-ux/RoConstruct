// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/dxinput /I{headers}/variants/uievent-native
// 2008-06 RBX::DxUserInput::processKeyboard 004681b0 (738 B): drain buffered keyboard data under the DataModel lock.
// While the main frame exists, a key press whose virtual key (MapVirtualKeyEx type 1, else sub_00469c60) is PrintScreen
// posts WM_COMMAND 0x80fc (and the key event is still posted); for F1, F4, or any key while the main window flag
// (+0x104, CMainFrame::state104) is clear, a matching ACCEL entry is posted to the frame as WM_COMMAND instead of a key
// event. Body split out of DxUserInput.cpp (where it is guarded); same helpers (00469f50 00469360 00469c60).
// INFERRED: CMainFrame.h is not included (XTP/MarshaledListener chain does not compile here); the +0x104 flag is read
// through a layout view.
#include "util/DxUserInput.h"
// STATUS: near miss, 724 B vs 738 (accelerator loop now matches the target; the target lays the PrintScreen post and the accelerator block out of line after ret, reads dwData/dwOfs through a &data[i].dwData induction pointer, and keeps the virtual key in a stack slot with ebp reused as the ACCEL pointer). Rejected: switch forms, inlined multi-return helper, do/while, goto, by-reference match helper, volatile vk.
#include "v8datamodel/DataModel.h"

int sub_00469f50(const unsigned char* keys);
int sub_00469360(int key);
int __cdecl sub_00469c60(int index);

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
			SDLMod mod = (SDLMod)sub_00469f50(keyState);
			SDLKey key = (SDLKey)sub_00469360(scanCode);
			if (down && mainFrame)
			{
				static HKL layout = GetKeyboardLayout(0);
				UINT virtualKey = MapVirtualKeyEx(scanCode, 1, layout);
				if (!virtualKey)
					virtualKey = sub_00469c60(key);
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
