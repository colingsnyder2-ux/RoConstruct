// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
#include "../native-headers/CRobloxView.h"
#include "../native-headers/Network/Players.h"
#include "../native-headers/v8datamodel/DataModel.h"

// onEvent (00459d60) lives in CRobloxViewRecovery.cpp; this unit holds updateReflector only.

// 0045a140: shows the reflector pane while a client is present and super-safe mode is off.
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
                reflector.initialize(this, const_cast<RBX::DataModel*>(getDataModel().get()));
            else
                reflector.DestroyWindow();
            layout();
        }
    }
    return 0;
}
