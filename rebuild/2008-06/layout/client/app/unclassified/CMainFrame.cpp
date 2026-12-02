// =============================================================================
// CMainFrame.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CMainFrame.cpp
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

#include "CMainFrame.h"
#include "CRobloxApp.h"

void CMainFrame::handle_42ecf0()
{
    static_cast<CRobloxApp*>(AfxGetApp())->initializeEmptyDocument();
}

BOOL CMainFrame::showFrame(int command)
{
    windowPosition.LoadWindowPos(this, "CMainFrameV2", NULL);
    if (command) command = windowPosition.showCmd;
    return ShowWindow(command) != FALSE;
}

void CMainFrame::OnSetPreviewMode(BOOL bPreview, CPrintPreviewState* pState)
{
    GetCommandBars()->OnSetPreviewMode(bPreview);
    int flag = 0;
    if (bPreview == 0)
        flag = (state104 == 0);
    tabClient.ShowWorkspace(flag);
    dockingPanes.OnSetPreviewMode(bPreview);
    if (GetCommandBars() != 0)
        GetCommandBars()->OnSetPreviewMode(bPreview);
    CFrameWnd::OnSetPreviewMode(bPreview, pState);
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CXTPMDIFrameWnd::PreCreateWindow(cs))
        return FALSE;

    AfxGetModuleState();
    cs.lpszClass = AfxRegisterWndClass(0, 0, 0,
        LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(128), RT_GROUP_ICON),
                 MAKEINTRESOURCE(128)));
    return TRUE;
}
