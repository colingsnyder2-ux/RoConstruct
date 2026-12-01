// =============================================================================
// CRobloxView__CRobloxViewRecovery_00459d60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CRobloxView__CRobloxViewRecovery_00459d60.cpp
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
