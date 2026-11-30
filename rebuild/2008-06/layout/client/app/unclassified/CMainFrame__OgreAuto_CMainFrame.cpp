// =============================================================================
// CMainFrame__OgreAuto_CMainFrame.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CMainFrame__OgreAuto_CMainFrame.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CMainFrame.h"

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
