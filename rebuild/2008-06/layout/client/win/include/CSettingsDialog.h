// CSettingsDialog.h
// Declares CSettingsDialog.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "CSelectionPropGrid.h"
#include "CInstanceExplorer.h"

// CRuntimeClass 0081bdac (DYNCREATE, size 0x3cc == CInstanceExplorer, create 00466b90: the implicit constructor
// inlined as CInstanceExplorer 00421940 plus the three vtables 0081bdf4/0081bde0/0081bdcc). No members and no
// destructor of its own: vtable slot 1 and both thunk slots equal CInstanceExplorer's (00421c90/004219d0/004219e0).
// RTTI vtables 0081bde0/0081bdcc replace only Listener::onEvent, both by 00466d40 (identical-COMDAT fold).
class CSettingsExplorer : public CInstanceExplorer {
    DECLARE_DYNCREATE(CSettingsExplorer)
public:
    virtual void onEvent(const RBX::Instance* source, RBX::DescendantAdded event);    // 00466d40
    virtual void onEvent(const RBX::Instance* source, RBX::DescendantRemoving event); // 00466d40
};
#include "CSettingsPropGrid.h"

// Inactive layout recovery. CRuntimeClass 0081bd90 (DYNCREATE, size 0x3d4, base getter 0041f9b0 ->
// CDialog::GetThisClass). Constructor 00466e10 (CDialog(122, parent); CXTSplitterWnd 00708c50 at
// +0x74; +0x18c = 0; CSettingsPropGrid at +0x190) and destructor 00466ca0 (~CSelectionPropGrid on
// +0x190, ~CXTSplitterWnd 00708280 on +0x74, ~CDialog). OnInitDialog 00467030 stores the
// GetPane(0,0) explorer pointer at +0x18c. Message map 0081c120: BN_CLICKED 1002 -> 00466c00.
class CSettingsDialog : public CDialog {
    DECLARE_DYNCREATE(CSettingsDialog)
    DECLARE_MESSAGE_MAP()
public:
    CSettingsDialog(CWnd* parent = NULL);
    virtual ~CSettingsDialog();
    virtual BOOL OnInitDialog();
    afx_msg void OnResetSettings();

    CXTSplitterWnd splitter;          // +0x74
    CSettingsExplorer* explorer;      // +0x18c
    CSettingsPropGrid propGrid;       // +0x190
};
