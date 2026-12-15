// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <afxwin.h>

// 00449550: flash the main window, show string 0xc4 and quit. INFERRED: free function, name from address.
void __stdcall sub_00449550(int, int)
{
    CWinThread* thread = AfxGetThread();
    if (thread && thread->GetMainWnd()) {
        thread = AfxGetThread();
        CWnd* wnd = thread ? thread->GetMainWnd() : 0;
        FlashWindow(wnd->m_hWnd, FALSE);
        AfxMessageBox(0xc4, 0, (UINT)-1);
    }
    AfxPostQuitMessage(0);
}
