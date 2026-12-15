// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/mfc-noinline-pcxstr /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 2008-06 subchat_2 recoveries (inactive). 0045bf90: CRobloxWnd::windowCommand. With the input lock held and keyboard
// acquisition suspended, it sends Alt down, PrintScreen down/up, Alt up through SendInput (the scan codes come from
// MapVirtualKeyA; the 2008 source looked up 0x2a for the PrintScreen scan code, which the bytes show).
#include <afxwin.h>
#include "CRobloxView.h"
#include "util/DxUserInput.h"

// INFERRED: the 2008 source used a flat 7-dword keyboard input record (the bytes write wVk and wScan as whole dwords).
struct RbxKeyInput { DWORD type; DWORD vk; DWORD scan; DWORD flags; DWORD time; DWORD extra; DWORD pad; };

void CRobloxWnd::windowCommand()
{
    ATL::CComCritSecLock<DxCriticalSection> lock(userInput->mutex);
    bool acquired = userInput->keyboardAcquired;
    if (acquired)
        userInput->setKeyboardWanted(false);

    RbxKeyInput in[4];
    in[0].type = 1; in[0].vk = 0x12;
    in[0].scan = MapVirtualKeyA(0x12, 0);
    in[0].flags = 0; in[0].time = 0; in[0].extra = 0; in[0].pad = 0;
    in[1].type = 1; in[1].vk = 0x2c;
    in[1].scan = MapVirtualKeyA(0x2a, 0);
    in[1].flags = 0; in[1].time = 0; in[1].extra = 0; in[1].pad = 0;
    in[2].type = 1; in[2].vk = 0x2c;
    in[2].scan = MapVirtualKeyA(0x2a, 0);
    in[2].flags = 2; in[2].time = 0; in[2].extra = 0; in[2].pad = 0;
    in[3].type = 1; in[3].vk = 0x12;
    in[3].scan = MapVirtualKeyA(0x12, 0);
    in[3].flags = 2; in[3].time = 0; in[3].extra = 0; in[3].pad = 0;
    SendInput(4, (LPINPUT)in, sizeof(RbxKeyInput));

    if (acquired)
        userInput->setKeyboardWanted(true);
}
