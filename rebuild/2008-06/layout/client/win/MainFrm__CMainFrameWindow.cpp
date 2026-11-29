// =============================================================================
// MainFrm__CMainFrameWindow.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/MainFrm__CMainFrameWindow.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CMainFrame.h"

extern bool nativeLockA, nativeLockB, nativeLockC;

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& create)
{
    if (!CMDIFrameWnd::PreCreateWindow(create)) return FALSE;
    AfxGetModuleState();
    create.lpszClass = AfxRegisterWndClass(
        0,
        0,
        0,
        ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(0x80), RT_GROUP_ICON), MAKEINTRESOURCE(0x80)));
    return TRUE;
}

void CMainFrame::OnSetPreviewMode(BOOL preview, CPrintPreviewState* state)
{
    GetCommandBars()->OnSetPreviewMode(preview);
    tabClient.ShowWorkspace(preview ? FALSE : !state104);
    dockingPanes.OnSetPreviewMode(preview);
    if (GetCommandBars()) GetCommandBars()->OnSetPreviewMode(preview);
    CMDIFrameWnd::OnSetPreviewMode(preview, state);
}

void CMainFrame::handle_430bd0()
{
    if (!nativeLockC) {
        state105 = true;
        hideEditorChrome();
    }
}
