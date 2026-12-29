// CRobloxDHtmlDialog.h
// Declares CRobloxDHtmlDialog, CAboutRobloxDialog, CSaveToRobloxDialog, and CUploadPlaceDialog.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <afxwin.h>
#include <afxdisp.h>
#include <afxdhtml.h>
#include <string>

class CRobloxDHtmlDialog : public CDHtmlDialog {
    DECLARE_DYNAMIC(CRobloxDHtmlDialog)
    DECLARE_EVENTSINK_MAP()
public:
    std::string url;
    CRobloxDHtmlDialog(UINT, UINT, CWnd* = NULL);
    CRobloxDHtmlDialog(UINT, const char*, CWnd* = NULL);
    virtual BOOL OnInitDialog();
    virtual BOOL IsExternalDispatchSafe();
    void BeforeNavigate2(LPDISPATCH, VARIANT*, VARIANT*, VARIANT*, VARIANT*, VARIANT*, BOOL*);
    void WindowClosing(BOOL, BOOL*);
};

class CAboutRobloxDialog : public CRobloxDHtmlDialog {
    DECLARE_DYNCREATE(CAboutRobloxDialog)
    DECLARE_MESSAGE_MAP()
    DECLARE_DHTML_EVENT_MAP()
public:
    CAboutRobloxDialog(CWnd* = NULL);
    virtual ~CAboutRobloxDialog();
    virtual BOOL OnInitDialog();
    virtual void OnDocumentComplete(LPDISPATCH, LPCTSTR);
    virtual void DoDataExchange(CDataExchange*);
    HRESULT OnClickedButtonOK(IHTMLElement*);
};

class CSaveToRobloxDialog : public CRobloxDHtmlDialog {
    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
    DECLARE_DHTML_EVENT_MAP()
public:
    CSaveToRobloxDialog(IDispatch*, const char*, CWnd*);
    virtual ~CSaveToRobloxDialog();
    void WindowClosing(BOOL, VARIANT_BOOL*);
};

class CPublishAsPlaceDialog : public CSaveToRobloxDialog {
public:
    CPublishAsPlaceDialog(IDispatch*, CWnd*);
};

class CSaveModelToRobloxDialog : public CSaveToRobloxDialog {
public:
    CSaveModelToRobloxDialog(IDispatch*, CWnd*);
};

class CUploadPlaceDialog : public CSaveToRobloxDialog {
public:
    CUploadPlaceDialog(IDispatch*, CWnd*);
};
