// =============================================================================
// MainFrm__CMainFrameColor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/MainFrm__CMainFrameColor.cpp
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
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include "v8datamodel/ToolsPart.h"
#include <G3D/Color3uint8.h>

IMPLEMENT_DYNAMIC(CMainFrame, CXTPMDIFrameWnd)

void CMainFrame::onEvent(const RBX::FillToolColor*, RBX::BrickColor color)
{
    G3D::Color3uint8 rgb(color.color3());
    unsigned long value = (((unsigned long)rgb.b << 8) | rgb.g) << 8;
    value |= rgb.r;
    CXTPControlPopupColor* popup = static_cast<CXTPControlPopupColor*>(
        GetCommandBars()->FindControl(xtpControlPopup, 0x8040, TRUE, TRUE));
    if (popup) popup->SetColor(value);
}

void CMainFrame::handle_4300d0(CCmdUI* ui)
{
    if (ui->m_pOther) {
        CXTPControls* controls = ((CXTPToolBar*)ui->m_pOther)->GetControls();
        int index = (int)ui->m_nIndex;
        CRobloxControlColorSelector* control = index >= 0 && index < controls->GetCount()
            ? (CRobloxControlColorSelector*)controls->GetAt(index) : NULL;
        G3D::Color3uint8 color(RBX::FillTool::color.get().color3());
        unsigned long value = (((unsigned long)color.b << 8) | color.g) << 8;
        value |= color.r;
        control->SetColor(value);
    }
    ui->Enable(TRUE);
}

template class CArray<CXTPControl *,CXTPControl *>;
