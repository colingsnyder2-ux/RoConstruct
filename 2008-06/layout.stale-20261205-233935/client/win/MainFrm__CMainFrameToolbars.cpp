// =============================================================================
// MainFrm__CMainFrameToolbars.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MainFrm__CMainFrameToolbars.cpp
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

UINT nativeHiddenCommands[26] = {
    0xe100, 0xe102, 0x8025, 0x80b7, 0xe123, 0xe120, 0x8005, 0x8010,
    0x8011, 0x805d, 0x805e, 0xe800, 0x88b9, 0xe801, 0x8042, 0x8018,
    0x800f, 0x809f, 0x80bf, 0x803d, 0x8061, 0x80a5, 0x8013, 0x8014,
    0x8047, 0xe130
};

bool CMainFrame::initializeToolbars(bool loadIcons)
{
    CXTPCommandBars* bars = GetCommandBars();
    CXTPMenuBar* menu = bars->SetMenu("Menu Bar", 0x80);
    if (!menu) return false;
    menu->SetFlags(0x1700, 0);
    CXTPToolBar* standard = bars->Add("Standard", (XTPBarPosition)0, NULL);
    if (!standard || !standard->LoadToolBar(0x80, loadIcons)) return false;
    CXTPToolBar* mouse = bars->Add("Mouse", (XTPBarPosition)0, NULL);
    if (!mouse || !mouse->LoadToolBar(0x87, loadIcons)) return false;
    CXTPToolBar* test = bars->Add("Test", (XTPBarPosition)0, NULL);
    if (!test || !test->LoadToolBar(0x89, loadIcons)) return false;
    CXTPToolBar* camera = bars->Add("Camera", (XTPBarPosition)0, NULL);
    if (!camera || !camera->LoadToolBar(0x91, loadIcons)) return false;
    CXTPToolBar* command = bars->Add("Command", (XTPBarPosition)1, NULL);
    if (!command || !command->LoadToolBar(0x96, loadIcons)) return false;
    command->EnableDocking(0x73);
    command->SetVisible(FALSE);
    DockRightOf(test, standard);
    DockRightOf(mouse, test);
    bars->HideCommands(nativeHiddenCommands, 26);
    bars->GetCommandBarsOptions()->bAlwaysShowFullMenus = TRUE;
    CXTPCommandBar::s_nExpandDelay = 0x1194;
    bars->GetCommandBarsOptions()->bToolBarAccelTips = TRUE;
    return true;
}
