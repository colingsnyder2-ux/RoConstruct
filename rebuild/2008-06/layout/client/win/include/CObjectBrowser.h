// CObjectBrowser.h
// Declares CObjectBrowser.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#ifndef _XTP_EXCLUDE_CALENDAR
#define _XTP_EXCLUDE_CALENDAR // only the one Calendar TU needs xtp_wm_* initializers
#endif
#include <XTToolkitPro.h>

namespace RBX {
namespace Reflection {
namespace Metadata {
class Item;
}
}
}

// Inactive layout recovery. RTTI of the CClassTreeView and CMemberTreeView vtables lists
// .?AVCReflectionTreeView@@ between the view and CXTTreeView, but the binary has no vtable for it
// and both constructors (004338d0, 00433670) store the most-derived vptrs immediately after the
// CXTTreeView constructor 006dbcd0, with no intermediate vptr store and no member construction:
// it is a vtable-less (novtable) layer with no data (the views' own members start at +0xa0 =
// sizeof(CXTTreeView)). Not an MFC runtime class: both CRuntimeClass base getters (00433650)
// return CXTTreeView.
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

// Inactive layout recovery from CRuntimeClass 0081253c (size 0xb4, CreateObject 00433db0 allocating 0xb4,
// base getter 00433650 -> CXTTreeView), RTTI vtables 008129b4 (offset 0; CMemberTreeView :
// CReflectionTreeView : CXTTreeView : CXTTreeViewBase) and 0081292c (CXTTreeBase at +0x60), the
// constructor 00433670 (CXTTreeView 006dbcd0, CImageList ctor at +0xa0, byte +0xa8 = 1, +0xac = 0) and
// the destructor 004336e0 (~CImageList +0xa0, ~CXTTreeView 006dbd00). +0xb0 is not initialised by the
// constructor; the selection handler 00435e70 null-tests it and passes the selected item's descriptor
// to the declaration view's 00435860. The member adders compare a member's owner with +0xac unless
// +0xa8 is set; showClass 00435c80 and showEnum 00435180 store their argument at +0xac.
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
    // void sub_00435860(const RBX::Reflection::Descriptor* descriptor);        // 00435860; PARKED: binary evidence shows this is CDeclarationView::showDescriptor (RTTI, call graph from OnSelChanged 00435e70, CDeclarationView.h declaration). CDeclarationView.cpp implementation is byte-exact matched.

    CImageList images;                                      // +0xa0, bitmap resource 0xc4
    bool showInherited;                                     // +0xa8, 1 after construction; name provisional
    const RBX::Reflection::Descriptor* current;             // +0xac, class or enum shown; name provisional
    CDeclarationView* declarationView;                      // +0xb0
};
#include <afxwin.h>
#include <afxext.h>
#include <afxhtml.h>
#include <atlbase.h>
#include <mshtml.h>

namespace RBX {
namespace Reflection {
class Descriptor;
namespace Metadata {
class Item;
}
}
}

// Inactive layout recovery: the third pane of the object browser.
// CRuntimeClass 008124e8 (name "CDeclarationView", size 0x114, schema 0xffff, CreateObject 00434640 allocating
// 0x114, base getter 00433370 -> CHtmlView::GetThisClass import); RTTI vtable 00812bc4 (CDeclarationView :
// CHtmlView, single inheritance, offset 0). CHtmlView (mfc90) is 0xf4, so the class adds 0x20 bytes.
// Constructor 00434500: CHtmlView::CHtmlView, vtable, then eight dwords +0xf4..+0x110 = 0 (no EH frame: the
// members' constructors are throw()). Destructor 00434570: Release() through vtable slot 2 of each non-null
// pointer from +0x110 down to +0xf4, then CHtmlView::~CHtmlView (reverse declaration order of eight ATL smart
// pointers). OnDocumentComplete 004346b0 QIs GetHtmlDocument() into +0xf4 with IID 0081056c and each element
// from document->get_all()->item(name) into +0xf8..+0x110 with IID 00812b54; 00434020 calls IHTMLElement
// put_innerHTML (vtable +0xe4) and get_style (+0x40) -> IHTMLStyle put_display (+0x20c) through them.
// Element names (from the item() string arguments) give the member names.
// Message map 00812558: base CHtmlView::GetThisMessageMap import, no entries.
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
class Descriptor;
class ClassDescriptor;
class EnumDescriptor;
}
}

// Inactive layout recovery from CRuntimeClass 00812504 (size 0xb0, CreateObject 00433fc0, base
// getter 00433650 -> CXTTreeView), RTTI vtables 008125ec (offset 0; CClassTreeView :
// CReflectionTreeView : CXTTreeView : CXTTreeViewBase) and 00812564 (CXTTreeBase at
// +0x60, from DECLATE_TREE_BASE(CXTTreeViewBase, CTreeView, CXTTreeBase)), the constructor 004338d0
// (CXTTreeView 006dbcd0, CImageList ctor at +0xa0, +0xa8 = 0) and the destructor 004333b0
// (~CImageList +0xa0, ~CXTTreeView 006dbd00). +0xac is not initialised by the constructor; the
// selection handler 00435fa0 null-tests it and calls the declaration view's 00435860 through it,
// as it calls the member view's 00435c80/00435180 through +0xa8.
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

// Inactive layout recovery: the object browser view hosting the three reflection panes.
// CRuntimeClass 00812520 (name "CObjectBrowser" 008124a8, size 0x288, schema 0xffff, CreateObject 00433950
// allocating 0x288, base getter 006c4cb0 = jmp CView::GetThisClass import, an identical-COMDAT fold);
// RTTI vtable 00812794 (101 slots; CObjectBrowser : CView, single inheritance, offset 0). CView (mfc90) is 0x58.
// Constructor 00433420: CView::CView, vtable, then CXTSplitterWnd::CXTSplitterWnd (00708c50) on +0x58 and +0x170
// (EH states 0, 1); destructor 00433480: CXTSplitterWnd::~CXTSplitterWnd (00708280) on +0x170 then +0x58, then
// CView::~CView. 0x170 - 0x58 = 0x288 - 0x170 = 0x118 = sizeof(CXTSplitterWnd) (XTP 11.2.2).
// OnCreate 00433b80: +0x58 is CreateStatic'd 1x2 on the view (pane 0,0 = CClassTreeView 00812504), +0x170 is
// CreateStatic'd 2x1 inside its pane (0,1) (CMemberTreeView 0081253c over CDeclarationView 008124e8); the panes
// are then linked through CClassTreeView +0xa8/+0xac and CMemberTreeView +0xb0. Member names provisional.
// Message map 00812b64: base CView::GetThisMessageMap import; WM_SIZE (sig 0x19 AfxSig_vwii) 004339d0,
// WM_CREATE (sig 0xd AfxSig_is) 00433b80.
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
