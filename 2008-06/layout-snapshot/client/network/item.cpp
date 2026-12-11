// =============================================================================
// item__Sub_00449550.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/item__Sub_00449550.cpp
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
