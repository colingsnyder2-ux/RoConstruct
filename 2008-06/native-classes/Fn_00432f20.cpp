// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00432f20 CMultiPlayerPane::OnSize hand-written from CMultiPlayerPane.cpp
#include "../native-headers/CMultiPlayerPane.h"
#include "../native-headers/CChatPrompt.h"

void CMultiPlayerPane::OnSize(UINT type, int width, int height) {
    if (type != SIZE_MINIMIZED && chatPrompt)
        chatPrompt->MoveWindow(0, 0, width, height, TRUE);
    Default();
}
