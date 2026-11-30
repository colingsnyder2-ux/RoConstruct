// =============================================================================
// CRobloxViewRecovery_00459d60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CRobloxViewRecovery_00459d60.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CRobloxView.h"
#include "Network/Players.h"
#include "v8datamodel/DataModel.h"

// INFERRED: local flag layout and the inlined find<Players>(const Instance*) null check (00491d50); byte-proved (IDENTICAL).
LRESULT CRobloxView::updateReflector(WPARAM, LPARAM)
{
    if (m_hWnd) {
        RBX::DataModel::Lock lock(owner_170);
        bool show = false;
        RBX::Network::Players* players = RBX::ServiceProvider::find<RBX::Network::Players>(getDataModel().get());
        if (players) {
            if (RBX::Network::Players::clientIsPresent(getDataModel().get(), true) && !players->superSafeOn())
                show = true;
        }
        bool shown = reflector.m_hWnd != 0;
        if (show != shown) {
            if (show)
                reflector.create(this, getDataModel().get());
            else
                reflector.DestroyWindow();
            layout();
        }
    }
    return 0;
}
