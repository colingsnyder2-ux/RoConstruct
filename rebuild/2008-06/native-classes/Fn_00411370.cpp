// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-browser /I{headers}/std-noinline-string
// 00411370 hand-written: CChatPrompt::PreCreateWindow (registry mislabels it CEditView::PreCreateWindow; it calls CEditView::PreCreateWindow 0x6a0c74)
#include "CChatPrompt.h"
#include <XTToolkitPro.h>

BOOL CChatPrompt::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CEditView::PreCreateWindow(cs))
        return FALSE;
    cs.style &= ~(WS_VSCROLL | WS_HSCROLL | ES_AUTOHSCROLL);
    cs.style |= WS_DISABLED;
    return TRUE;
}
