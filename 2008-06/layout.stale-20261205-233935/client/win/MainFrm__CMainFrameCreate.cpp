// =============================================================================
// MainFrm__CMainFrameCreate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MainFrm__CMainFrameCreate.cpp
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
#include "LoginRenewer.h"
#include "MyXTPCommandBars.h"

void InitializeAllIcons(CXTPImageManager*);
UINT nativeStatusIndicators[] = {0, 0xbb, 0xbe, 0xd1, 0xbc, 0xbd};

int CMainFrame::OnCreate(LPCREATESTRUCT create)
{
    if (CMDIFrameWnd::OnCreate(create) == -1) return -1;
    if (!status.Create(this, 0x50008200, 0xe801)) return 0;
    if (!status.SetIndicators(nativeStatusIndicators, 6)) return 0;
    if (!InitCommandBars(const_cast<CRuntimeClass*>(&MyXTPCommandBars::classMyXTPCommandBars))) return -1;
    theme.SetTheme((XTThemeStyle)2);
    CXTPPaintManager::SetTheme((XTPPaintTheme)4);
    dockingPanes.InstallDockingPanes(this, true);
    dockingPanes.SetTheme((XTPDockingPanePaintTheme)9);
    tabClient.Attach(this, FALSE);
    tabClient.GetPaintManager()->m_bShowIcons = FALSE;
    tabClient.EnableToolTips((XTPTabToolTipBehaviour)1);
    CXTPCommandBars* bars = GetCommandBars();
    if (!bars) return 0;
    bars->GetImageManager()->SetIcons(0x91, xtpImageNormal);
    dockingPanes.SetAlphaDockingContext(TRUE);
    dockingPanes.SetShowDockingContextStickers(TRUE);
    bars->GetCommandBarsOptions()->ShowKeyboardCues((XTPKeyboardCuesShow)2);
    bars->GetToolTipContext()->SetStyle((XTPToolTipStyle)2);
    XTPImageManager()->InternalAddRef();
    bars->SetImageManager(XTPImageManager());
    XTPImageManager()->SetIcons(0x91, xtpImageNormal);
    state104 = true;
    showEditorChrome(true);
    InitializeAllIcons(XTPImageManager());
    updateMonitor();
    if (AfxGetApp()->GetProfileInt("Settings", "fullscreen", 0) == 1) setFullscreen(true);
    ::PostMessageA(m_hWnd, WM_COMMAND, 0x8101, 0);
    keepAlive.reset(new LoginRenewer());
    return 0;
}
