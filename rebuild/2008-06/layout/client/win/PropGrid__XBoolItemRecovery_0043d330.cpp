// =============================================================================
// PropGrid__XBoolItemRecovery_0043d330.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/PropGrid__XBoolItemRecovery_0043d330.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "PropertyGridItems.h"
#include "CPropGrid.h"

XBoolItem::XBoolItem(const RBX::Reflection::TypedPropertyDescriptor<bool>* property, CPropGrid* grid)
    : BoolItemBase(property, grid)
{
    SetCheckBoxStyle(TRUE);
}

XBoolItem::~XBoolItem()
{
}

int XBoolItem::OnDrawItemValue(CDC& dc, CRect rcValue)
{
    if (!m_bCheckBoxStyle)
        return FALSE;

    CRect rcSample(rcValue.left - 1, rcValue.CenterPoint().y - 6,
        rcValue.left - 1 + 13, rcValue.CenterPoint().y + 7);

    CXTPPropertyGridPaintManager* pPaintManager = m_pGrid->GetPaintManager();

    if (pPaintManager->m_buttonsStyle == xtpGridButtonsThemed && pPaintManager->m_themeButton.IsAppThemed())
    {
        pPaintManager->m_themeButton.DrawThemeBackground(dc, BP_CHECKBOX,
            GetReadOnly() ? (emptyValue() ? CBS_MIXEDDISABLED : GetBool() ? CBS_CHECKEDDISABLED : CBS_UNCHECKEDDISABLED) :
            (emptyValue() ? CBS_MIXEDNORMAL : GetBool() ? CBS_CHECKEDNORMAL : CBS_UNCHECKEDNORMAL),
            rcSample, 0);
    }
    else
    {
        dc.DrawFrameControl(rcSample, DFC_BUTTON, DFCS_BUTTONCHECK |
            (GetReadOnly() ? DFCS_INACTIVE : 0) | (GetBool() ? DFCS_CHECKED : 0));
    }

    return TRUE;
}
