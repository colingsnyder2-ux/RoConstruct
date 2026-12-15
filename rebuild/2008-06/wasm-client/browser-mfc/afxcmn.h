#pragma once
#include "afxwin.h"
class CTreeCtrl : public CWnd { public: HTREEITEM InsertItem(LPCTSTR, HTREEITEM=nullptr, HTREEITEM=nullptr){return nullptr;} BOOL DeleteAllItems(){return TRUE;} };
class CTreeView : public CView { public: CTreeCtrl m_tree; CTreeCtrl& GetTreeCtrl(){return m_tree;} void OnDraw(CDC*) override {} };
class CListCtrl : public CWnd {};
class CListView : public CView { public: void OnDraw(CDC*) override {} };
class CEdit : public CWnd {};
class CRichEditCtrl : public CWnd {};
class CButton : public CWnd {};
class CComboBox : public CWnd {};
class CStatic : public CWnd {};
class CImageList : public CObject {};
class CToolTipCtrl : public CWnd {};

enum { NM_FIRST = 0, NM_CLICK = -2, NM_DBLCLK = -3, NM_RCLICK = -5 };

struct TVITEM { UINT mask; HTREEITEM hItem; UINT state; UINT stateMask; LPSTR pszText; int cchTextMax; int iImage; int iSelectedImage; int cChildren; LPARAM lParam; };
struct NMTVDISPINFO { NMHDR hdr; TVITEM item; };
inline void DDX_Control(CDataExchange*, int, CWnd&) {}
