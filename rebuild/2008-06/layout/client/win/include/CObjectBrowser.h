// CObjectBrowser.h
// Declares CObjectBrowser, CReflectionTreeView, CClassTreeView, CMemberTreeView, and CDeclarationView.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <XTToolkitPro.h>
#include <afxwin.h>
#include <afxext.h>
#include <afxhtml.h>
#include <atlbase.h>
#include <mshtml.h>

#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif

namespace RBX {
namespace Reflection {
namespace Metadata {
class Item;
}
}
}

class __declspec(novtable) CReflectionTreeView : public CXTTreeView {
protected:
    // Original 00433ef0, shared by both views: strike-out font for items whose metadata sets
    // +0x131, italic for +0x132. Name provisional. Takes the Item base: CClassTreeView passes the
    // class metadata, CMemberTreeView the Member metadata of properties, functions and events.
    void setItemStyle(HTREEITEM item, const RBX::Reflection::Metadata::Item* metadata);
};

namespace RBX {
namespace Reflection {
class Descriptor;
class ClassDescriptor;
class EnumDescriptor;
class PropertyDescriptor;
class FunctionDescriptor;
class SignalDescriptor;
}
}

class CDeclarationView;

class CMemberTreeView : public CReflectionTreeView {
    DECLARE_DYNCREATE(CMemberTreeView)
    DECLARE_MESSAGE_MAP()
public:
    CMemberTreeView();                                      // 00433670
    virtual ~CMemberTreeView();                             // 004336e0
    virtual void OnInitialUpdate();                         // 004334f0 (shared body)

    int OnCreate(LPCREATESTRUCT cs);                        // 00433e30 (identical to CClassTreeView's)
    void OnSelChanged(NMHDR* nm, LRESULT* result);          // 00435e70

    void showClass(const RBX::Reflection::ClassDescriptor* descriptor);  // 00435c80; name provisional
    void showEnum(const RBX::Reflection::EnumDescriptor* descriptor);    // 00435180; name provisional
    void addProperty(const RBX::Reflection::PropertyDescriptor* descriptor);  // 004352a0; name provisional
    void addFunction(const RBX::Reflection::FunctionDescriptor* descriptor);  // 00435680; name provisional
    void addSignal(const RBX::Reflection::SignalDescriptor* descriptor);      // 004353e0; name provisional
    void addEnumItem(const RBX::Reflection::Descriptor* item);               // 00433ea0; name provisional

    CImageList images;                                      // +0xa0, bitmap resource 0xc4
    bool showInherited;                                     // +0xa8, 1 after construction; name provisional
    const RBX::Reflection::Descriptor* current;             // +0xac, class or enum shown; name provisional
    CDeclarationView* declarationView;                      // +0xb0
};

namespace RBX {
namespace Reflection {
namespace Metadata {
}
}
}

class CDeclarationView : public CHtmlView {
    DECLARE_DYNCREATE(CDeclarationView)
    DECLARE_MESSAGE_MAP()
public:
    CDeclarationView();                                       // 00434500
    virtual ~CDeclarationView();                              // 00434570 (deleting 00434620)
    virtual void OnInitialUpdate();                           // 00434550 (vtable slot 91)
    virtual void OnDocumentComplete(LPCTSTR url);             // 004346b0 (vtable slot 127)

    void showDescriptor(const RBX::Reflection::Descriptor* descriptor);  // 00435860; name provisional
    void setContent(const RBX::Reflection::Metadata::Item* item, const char* declarationText,
                    const char* ownerName);                   // 00434020; name provisional

    CComQIPtr<IHTMLDocument2> document;                       // +0xf4
    CComQIPtr<IHTMLElement> declaration;                      // +0xf8, element "Declaration"
    CComQIPtr<IHTMLElement> ownerDiv;                         // +0xfc, element "OwnerDiv"
    CComQIPtr<IHTMLElement> owner;                            // +0x100, element "Owner"
    CComQIPtr<IHTMLElement> summaryDiv;                       // +0x104, element "SummaryDiv"
    CComQIPtr<IHTMLElement> summary;                          // +0x108, element "Summary"
    CComQIPtr<IHTMLElement> deprecatedElement;                // +0x10c, element "DeprecatedElement"
    CComQIPtr<IHTMLElement> preliminaryElement;               // +0x110, element "PreliminaryElement"
};

namespace RBX {
namespace Reflection {
}
}

class CClassTreeView : public CReflectionTreeView {
    DECLARE_DYNCREATE(CClassTreeView)
    DECLARE_MESSAGE_MAP()
public:
    CClassTreeView();                                       // 004338d0
    virtual ~CClassTreeView();                              // 004333b0
    virtual void OnInitialUpdate();                         // 00435eb0

    int OnCreate(LPCREATESTRUCT cs);                        // 00433e30
    void OnSelChanged(NMHDR* nm, LRESULT* result);          // 00435fa0

    void addClass(const RBX::Reflection::ClassDescriptor* descriptor);  // 00434ff0
    void addEnum(const RBX::Reflection::EnumDescriptor* descriptor);    // 00433d00
    static int CALLBACK compareItems(LPARAM item1, LPARAM item2, LPARAM data);  // 004335d0

    CImageList images;                                      // +0xa0, bitmap resource 0xc4
    CMemberTreeView* memberView;                            // +0xa8
    CDeclarationView* declarationView;                      // +0xac
};

class CObjectBrowser : public CView {
    DECLARE_DYNCREATE(CObjectBrowser)
    DECLARE_MESSAGE_MAP()
public:
    CObjectBrowser();                                         // 00433420
    virtual ~CObjectBrowser();                                // 00433480 (deleting 004339b0)
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);           // slot 27, 00463910 (fold, shared with CScriptEditor)
    virtual void OnInitialUpdate();                           // slot 91, 004334f0
    virtual void OnDraw(CDC* pDC);                            // slot 95, 0070bdf0 (empty body, shared `ret 4` fold)

    afx_msg int OnCreate(LPCREATESTRUCT cs);                  // 00433b80
    afx_msg void OnSize(UINT nType, int cx, int cy);          // 004339d0

    CXTSplitterWnd classSplitter;                             // +0x58, 1x2: class tree | memberSplitter
    CXTSplitterWnd memberSplitter;                            // +0x170, 2x1: member tree over declaration view
};
