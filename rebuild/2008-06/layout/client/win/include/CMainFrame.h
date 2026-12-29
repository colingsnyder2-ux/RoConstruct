// CMainFrame.h
// Declares CMainFrame, CBrowserFrameWnd, and LoginRenewer.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <afxwin.h>
#include <afxole.h>
#include <afxcmn.h>
#include <afxext.h>
#include <afxmt.h>
#include <XTToolkitPro.h>
#include "util/Events.h"
#include "util/boost.hpp"
#include <boost/scoped_ptr.hpp>
#include "CSelectionCaption.h"
#include "CPropGrid.h"

#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif

namespace RBX { class FillToolColor; class BrickColor; }

// Inactive base layout. Complete CMainFrame storage and virtuals remain open.
class CMainFrameBases : public CXTPMDIFrameWnd,
                        public RBX::Listener<RBX::FillToolColor, RBX::BrickColor> {};

// Consecutive original members at CMainFrame offsets 0x10c, 0x138, 0x284.
struct CMainFrameXtpComponents {
    CXTWindowPos windowPosition;
    CXTPDockingPaneManager dockingPanes;
    CXTPTabClientWnd tabClient;
};

class CDataModelPropGrid;
class CSelectionCaption;
// Consecutive owning pointers at original frame offsets 0x3a8, 0x3ac, 0x3b0.
struct CMainFramePanePointers {
    CXTSplitterWnd* splitter;
    CDataModelPropGrid* propertyGrid;
    CSelectionCaption* selectionCaption;
};
// Background thread that keeps the web login alive.
class LoginRenewer : public RBX::worker_thread {
public:
    LoginRenewer();
    ~LoginRenewer();   // 004273a0
};

class CFrameResource;
// Inactive candidate: names, pointer ownership and virtual methods remain unverified.
class CMainFrame : public CXTPMDIFrameWnd,
                   public RBX::Listener<RBX::FillToolColor, RBX::BrickColor> {
    DECLARE_DYNAMIC(CMainFrame)
public:
    DECLARE_MESSAGE_MAP()
public:
    CMainFrame();
    virtual ~CMainFrame();
    void showDockPane(int, CRect, XTPDockingPaneDirection);
    void setFullscreen(bool);
    void configureFullscreen();
    void updateMonitor();
    void restoreFullscreen();
    void showEditorChrome(bool);
    void hideEditorChrome();
    void exchangeLayout(CXTPPropExchange*, int);
    bool initializeToolbars(bool);
    virtual BOOL PreCreateWindow(CREATESTRUCT&);                    // 0042e500
    virtual void OnSetPreviewMode(BOOL, CPrintPreviewState*);       // 00430ae0
    virtual void ActivateFrame(int nCmdShow = -1);                  // 0042eee0
    afx_msg void OnActivate(UINT, CWnd*, BOOL);
    afx_msg void OnGetMinMaxInfo(MINMAXINFO*);
    afx_msg void OnActivateApp(BOOL, DWORD);
    afx_msg int OnCreate(LPCREATESTRUCT);
    afx_msg void OnClose();
    afx_msg void OnPaint();
    afx_msg void OnDestroy();
    afx_msg void OnWindowPosChanging(WINDOWPOS*);
    afx_msg LRESULT OnDockingPaneNotify(WPARAM, LPARAM);
    afx_msg int OnCreateCommandBar(LPCREATEBARSTRUCT lpCreatePopup);
    afx_msg int OnCreateControl(LPCREATECONTROLSTRUCT lpCreateControl);
    afx_msg void OnColorSelector(NMHDR*, LRESULT*);
    afx_msg void OnMoreColors(NMHDR*, LRESULT*);
    afx_msg void OnUpdateAlwaysEnable(CCmdUI*);
    afx_msg void OnUpdateColorSelector(CCmdUI*);
    afx_msg void OnUpdateIndicatorBlank(CCmdUI*);
    afx_msg void OnUpdateIndicatorVarMemory(CCmdUI*);
    afx_msg void OnUpdateIndicatorTextureMemory(CCmdUI*);
    afx_msg void OnUpdateViewGameLayout(CCmdUI*);
    afx_msg void OnUpdateViewFullScreen(CCmdUI*);
    afx_msg void OnCustomize();
    afx_msg void OnViewOutput();
    afx_msg void OnViewToolbox();
    afx_msg void OnViewExplorer();
    afx_msg void OnViewProperties();
    afx_msg void OnViewStartPage();
    afx_msg void OnLockPlayMode();
    afx_msg void OnToolsSettings();
    afx_msg void OnViewReport();
    afx_msg void OnViewGameLayout();
    afx_msg void OnViewFullScreen();
    virtual void onEvent(const RBX::FillToolColor*, RBX::BrickColor);
    boost::scoped_ptr<LoginRenewer> loginRenewer;
    bool fullscreenMode;
    bool closedFullscreen;
    bool changingResolution;
    HMONITOR monitor;
    CFrameResource* resource;
    bool gameLayout;
    bool gameLayoutLocked;
    CString text;
    CXTWindowPos windowPosition;
    CXTPDockingPaneManager dockingPanes;
    CXTPTabClientWnd tabClient;
    boost::scoped_ptr<CXTSplitterWnd> splitter;
    boost::scoped_ptr<CDataModelPropGrid> propertyGrid;
    boost::scoped_ptr<CSelectionCaption> selectionCaption;
    CXTThemeManager theme;
    CXTPStatusBar status;
// Declarations proven by closure symbols (mangled names) of the 2008-06 client.
public:
    int showFrame(int);
};

#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif

class CBrowserFrameWnd : public CXTPFrameWnd {
    DECLARE_DYNCREATE(CBrowserFrameWnd)
public:
    CBrowserFrameWnd() {}
protected:
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    DECLARE_MESSAGE_MAP()
};
