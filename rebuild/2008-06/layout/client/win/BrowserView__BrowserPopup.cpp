// =============================================================================
// BrowserView__BrowserPopup.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/BrowserView__BrowserPopup.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CBrowserView.h"
#include <Controls/XTFunctions.h>

CBrowserView* showBrowserPopup(RECT rect, CWnd* parent, CString url, IDispatch* external)
{
    CFrameWnd* frame = new CFrameWnd;
    frame->Create(NULL, NULL, WS_OVERLAPPEDWINDOW, CRect(0, 0, 0, 0), parent, NULL, 0, NULL);
    frame->ModifyStyleEx(WS_EX_CLIENTEDGE, WS_EX_TOOLWINDOW);
    CBrowserView* view = dynamic_cast<CBrowserView*>(XTFuncCreateView(frame, const_cast<CRuntimeClass*>(&CBrowserView::classCBrowserView), NULL, NULL, AFX_WS_DEFAULT_VIEW, NULL, AFX_IDW_PANE_FIRST));
    view->external = external;
    const char* value = url;
    view->homeUrl = value;
    view->Navigate(value);
    parent->ClientToScreen(&rect);
    frame->SetWindowPos(NULL, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, SWP_NOZORDER);
    frame->InitialUpdateFrame(NULL, TRUE);
    return view;
}
