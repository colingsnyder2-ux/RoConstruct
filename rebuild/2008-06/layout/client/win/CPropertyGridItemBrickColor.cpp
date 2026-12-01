// =============================================================================
// PropGrid__CPropertyGridItemBrickColor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/PropGrid__CPropertyGridItemBrickColor.cpp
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

#include "CPropertyGridItemBrickColor.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/Color3uint8.h>

CString CPropertyGridItemBrickColor::brickColorName(COLORREF clr)
{
    const float scale = 1.0f / 255.0f;
    RBX::BrickColor color = RBX::BrickColor::closest(G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale,
                                                                 GetBValue(clr) * scale));
    return color.name().c_str();
}

void CPropertyGridItemBrickColor::SetColor(COLORREF clr)
{
    m_clrValue = clr;
    CXTPPropertyGridItem::SetValue(brickColorName(clr));
}

CPropertyGridItemBrickColor::CPropertyGridItemBrickColor(CString strCaption, COLORREF clr)
    : CXTPPropertyGridItemColor(strCaption, clr)
{
    m_nFlags = xtpGridItemHasComboButton;
    SetColor(clr);
    m_strDefaultValue = m_strValue;
}

COLORREF CPropertyGridItemBrickColor::brickColorRef(CString strName)
{
    G3D::Color3uint8 color = RBX::BrickColor::parse(strName).color3uint8();
    return RGB(color.r, color.g, color.b);
}

void CPropertyGridItemBrickColor::SetValue(CString strValue)
{
    if (strValue != _T("")) {
        SetColor(brickColorRef(strValue));
    } else {
        m_clrValue = (COLORREF)-1;
        CXTPPropertyGridItem::SetValue(_T(""));
    }
}

void CPropertyGridItemBrickColor::OnInplaceButtonDown(CXTPPropertyGridInplaceButton* pButton)
{
    if (m_pGrid->SendNotifyMessage(XTP_PGN_INPLACEBUTTONDOWN, (LPARAM)pButton) == TRUE)
        return;
    if (!OnRequestEdit())
        return;

    CRect rcItem = GetItemRect();
    m_pGrid->ClientToScreen(&rcItem);
    rcItem.left = rcItem.right - 158;

    CXTPPopupBar* pPopup = CXTPPopupToolBar::CreatePopupToolBar(0);  // 006ee720 (CreateObject of CXTPPopupToolBar 0097e038)
    CRobloxControlColorSelector* pSelector = new CRobloxControlColorSelector;
    pPopup->GetControls()->Add(pSelector, 0);
    if (GetValue() != _T(""))
        pSelector->SetColor(GetColor());

    if (CXTPCommandBars::TrackPopupMenu(pPopup, TPM_RIGHTALIGN | TPM_NONOTIFY, rcItem.right, rcItem.bottom,
                                        AfxGetMainWnd()) && pSelector->m_bColorPicked)
        OnValueChanged(brickColorName(pSelector->GetColor()));
    pPopup->InternalRelease();
}
