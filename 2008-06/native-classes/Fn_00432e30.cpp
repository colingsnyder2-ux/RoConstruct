// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 00432e30 hand-written class unit: CMultiPlayerPane ctor/dtor/vtable/RTTI, IMPLEMENT_DYNAMIC data, message map and OnDestroy.
// initialize 00432e60 and OnSize 00432f20 stay their own Fn units (both exact).
#include "../native-headers/CMultiPlayerPane.h"
#include "../native-headers/CChatPrompt.h"

IMPLEMENT_DYNAMIC(CMultiPlayerPane, CWnd)

CMultiPlayerPane::CMultiPlayerPane() : chatPrompt(0) {}
CMultiPlayerPane::~CMultiPlayerPane() {}

BEGIN_MESSAGE_MAP(CMultiPlayerPane, CWnd)
    ON_WM_SIZE()
    ON_WM_DESTROY()
END_MESSAGE_MAP()

void CMultiPlayerPane::OnDestroy() {
    chatPrompt = 0;
    CWnd::OnDestroy();
}
