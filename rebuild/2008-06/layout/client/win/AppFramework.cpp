// =============================================================================
// AppFramework.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/AppFramework.cpp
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

namespace RBX { const char* get_thread_name(); }
#include "CRobloxApp.h"
#include "CMainFrame.h"

BOOL CRobloxApp::initializeFramework(bool fullscreen)
{
    if (m_pMainWnd) {
        if (!m_pMainWnd->IsWindowVisible())
            static_cast<CMainFrame*>(m_pMainWnd)->showFrame(m_nCmdShow);
        return m_pMainWnd->m_hWnd != NULL;
    }
    CMainFrame* frame = new CMainFrame;
    if (!frame) return FALSE;
    if (!frame->LoadFrame(0x80, WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, NULL, NULL))
        return FALSE;
    if (fullscreen) frame->hideEditorChrome();
    else frame->showEditorChrome(false);
    frame->DragAcceptFiles();
    frame->showFrame(m_nCmdShow);
    m_pMainWnd = frame;
    if (!m_atomApp && !m_atomSystemTopic) EnableShellOpen();
    return TRUE;
}
