// =============================================================================
// CRobloxViewRecovery.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CRobloxViewRecovery.cpp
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
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "Network/Players.h"

void CRobloxView::showToolbox(bool show, bool notify)
{
    bool shown = slot_1d8 != 0;   // INFERRED: bool local keeps the compare in dl (004596b5), no movzx
    if (show == shown) return;
    if (show) {
        slot_1d8 = static_cast<CWebToolbox*>(CWebToolbox::GetThisClass()->CreateObject());
        slot_1d8->external = RobloxDocument()->workspace;
        slot_1d8->owner = &window;
        CRect rect(0, 0, 0, 0);
        if (!slot_1d8->Create(0, 0, WS_CHILD | WS_VISIBLE, rect, this, 0x413, 0)) {
            slot_1d8 = 0;
            return;
        }
        if (notify) ::SendMessageA(slot_1d8->m_hWnd, 0x364, 0, 0);
    } else {
        slot_1d8->DestroyWindow();
        slot_1d8 = 0;
    }
    layout();
}

void CRobloxView::onEvent(const RBX::ServiceProvider*, RBX::ServiceRemoving event)
{
    if (event.service->getClassName() == "NetworkClient")
        ::PostMessageA(m_hWnd, 0x46c, 0, 0);
    if (event.service->getClassName() == "NetworkClient" || event.service->getClassName() == "Players")
        ::PostMessageA(m_hWnd, 0x46b, 0, 0);
    if (event.service->getClassName() == "Players") {
        RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>* listener = this;
        RBX::Network::Players* players = static_cast<RBX::Network::Players*>(event.service.get());
        if (players) players->RBX::Notifier<RBX::Network::Players, RBX::SuperSafeChanged>::removeListener(listener);
    }
}
