#include "CRobloxView.h"
#include <algorithm>

// Helpers in the browser-view unit: 004060d0 builds the site address, 0040e160 appends a path,
// 0040f050 opens the popup window for it.
CString applicationBaseUrl();
class CBrowserView;
CBrowserView* showBrowserPopup(RECT, CWnd*, CString, IDispatch*);

// 00459570: help popup, centred in the client area with a 12 pixel margin.
// 0040f050 takes a trailing int (0); 004060d0 takes none.
void CRobloxView::showHelp() {
    RECT client;
    ::GetClientRect(window.m_hWnd, &client);
    ::InflateRect(&client, -12, -12);
    client.right = (client.right - client.left) / 2;
    int height = client.bottom - client.top;
    client.bottom = std::min(480, height) - client.top;
    showBrowserPopup(client, &window, applicationBaseUrl() + "/Game/Help.aspx", NULL);
}

#include "Network/Players.h"
#include "v8datamodel/DataModel.h"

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
