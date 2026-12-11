// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
// 00432e60 hand-written: CMultiPlayerPane::initialize (body from CMultiPlayerPane.cpp)
#include "../native-headers/CMultiPlayerPane.h"
#include "../native-headers/CChatPrompt.h"


// 00432e60: create the pane and its chat view.
BOOL CMultiPlayerPane::initialize(CWnd* parent, RBX::DataModel* model) {
    if (!CWnd::Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), parent, 1002, 0)) return FALSE;
    chatPrompt = static_cast<CChatPrompt*>(RUNTIME_CLASS(CChatPrompt)->CreateObject());
    if (!chatPrompt->Create(0, 0, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1003, 0)) return FALSE;
    chatPrompt->bind(model, parent);
    ::SendMessage(chatPrompt->m_hWnd, 0x364, 0, 0);
    return TRUE;
}
