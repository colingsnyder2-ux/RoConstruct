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

// Inactive layout recovery. RTTI (COL of vtables 0081757c/00817550): CUploadPlaceDialog ->
// CSaveToRobloxDialog -> CRobloxDHtmlDialog -> CDHtmlDialog, CDHtmlEventSink subobject at +0x74.
// No CRuntimeClass of its own (slot 0 is CRobloxDHtmlDialog::GetRuntimeClass 0044ee90) and no
// own message/event-sink/DHTML maps (slots reuse CSaveToRobloxDialog 004012c0/0045fe70/0045fe40).
// Constructor 0044f5c0 stores only the two vtable pointers after the base constructor and the
// scalar deleting destructor 0044f5a0 calls ~CSaveToRobloxDialog (0045fe20) directly, so the class
// adds no data members: sizeof == sizeof(CSaveToRobloxDialog) == 0x130.
class CUploadPlaceDialog : public CSaveToRobloxDialog {
public:
    CUploadPlaceDialog(IDispatch*, CWnd*);
};
