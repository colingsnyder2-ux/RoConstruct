// CWebToolbox.h
// Declares CWebToolbox.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "CSecureHtmlView.h"
#include <atlbase.h>

class CWebToolbox : public CSecureHtmlView {
    DECLARE_DYNCREATE(CWebToolbox)
    DECLARE_MESSAGE_MAP()
public:
    CWebToolbox();
    virtual ~CWebToolbox();
    virtual void OnInitialUpdate();                                            // 0046a710
    virtual void OnActivateView(BOOL activate, CView* activateView, CView* deactiveView); // 0046a6a0
    virtual HRESULT OnGetExternal(LPDISPATCH* dispatch);                       // 0046a8e0
    virtual HRESULT OnGetHostInfo(DOCHOSTUIINFO* info);                        // 0046a680
    virtual HRESULT OnDocWindowActivate(BOOL activate);                        // 0046a640
    virtual HRESULT OnFrameWindowActivate(BOOL activate);                      // 0046a660
    void OnGetMinMaxInfo(MINMAXINFO* info);                                    // 0046a7a0
    void OnSetFocus(CWnd* oldWnd);                                             // 0046a6d0
    int OnMouseActivate(CWnd* desktopWnd, UINT hitTest, UINT message);         // 0046a6f0
    void showPage(int page);                                                   // 0046a590, called by CRobloxView 00459810
    void OnLButtonUp(UINT flags, CPoint point);                                // 0046a7c0 (folded)
    void OnActivate(UINT state, CWnd* other, BOOL minimized);                  // 0046a7c0 (folded)

    CWnd* owner;                    // +0xf8, set to &CRobloxView::window by 004596a0; receives SetFocus in every handler
    CComPtr<IDispatch> external;    // +0xfc, nulled by the constructor, released by the destructor, returned by OnGetExternal
};
