// =============================================================================
// CXTColorPopup.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTColorPopup.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Common/XTPDrawHelpers.h"
#include "Common/XTPWinThemeWrapper.h"
#include "Common/XTPColorManager.h"
#include "Common/XTPSystemHelpers.h"
#include "Resource.h"
#include "XTDefines.h"
#include "XTGlobal.h"
#include "XTColorSelectorCtrl.h"
#include "XTWndShadow.h"
#include "XTColorPopup.h"
#include "XTColorSelectorCtrlTheme.h"

CXTColorPopup::CXTColorPopup(BOOL bAutoDelete/*= FALSE*/, LPARAM callerParam /*= 0*/)
: m_callerParam(callerParam)
{
	m_bAutoDelete = bAutoDelete;
	m_bDisplayShadow = TRUE;
}

CXTColorPopup::~CXTColorPopup()
{

}

BEGIN_MESSAGE_MAP(CXTColorPopup, CXTColorSelectorCtrl)
	//{{AFX_MSG_MAP(CXTColorPopup)
	ON_WM_ACTIVATE()
	ON_WM_DESTROY()
	ON_WM_CREATE()
	ON_WM_KILLFOCUS()
	ON_WM_LBUTTONDOWN()
	ON_WM_NCPAINT()
	ON_WM_NCCALCSIZE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CXTColorPopup message handlers

BOOL CXTColorPopup::Create(CRect& rect, CWnd* pParentWnd, DWORD dwPopup, COLORREF clrColor,
	COLORREF clrDefault/*= CLR_DEFAULT*/)
{
	BOOL bOfficeTheme = GetTheme()->GetTheme() != xtThemeDefault;

	if (bOfficeTheme)
	{
		SetBorders(4, 4, 6, 6);
	}
	else
	{
		SetBorders(4, 4, 10, 10);
	}

	m_rcExclude = rect;

#ifdef _XTP_INCLUDE_CONTROLBARS
	if (bOfficeTheme && DYNAMIC_DOWNCAST(CXTToolBar, pParentWnd)) rect.bottom--;
#endif

	return CXTColorSelectorCtrl::Create(rect, pParentWnd, dwPopup | WS_POPUP, clrColor, clrDefault);
}

void CXTColorPopup::PostNcDestroy()
{
	CXTPMouseMonitor::SetupHook(NULL);

	if (m_bAutoDelete)
	{
		delete this;
	}
}

void CXTColorPopup::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CWnd::OnActivate(nState, pWndOther, bMinimized);

	// If we lose activation (other than to the color dialog) post
	// a close message...

	if (nState == WA_INACTIVE && !IsColorDlgVisible())
	{
		PostMessage(WM_CLOSE);
	}
}

void CXTColorPopup::OnDestroy()
{
	CWnd::OnDestroy();

	// Inform the parent that we are closing up.
	m_pParentWnd->SendMessage(CPN_XT_CLOSEUP,
		(WPARAM)m_clrColor, m_callerParam);

#ifdef _XTP_INCLUDE_CONTROLBARS
	CXTCoolMenu::m_iMenuBarAlign = 0;
	if (DYNAMIC_DOWNCAST(CXTToolBar, m_pParentWnd))
	{
		int iIndex = ((CXTToolBar*)m_pParentWnd)->CommandToIndex((UINT)m_callerParam);
		((CXTToolBar*)m_pParentWnd)->SetDroppedItem(iIndex, false);
		m_pParentWnd->Invalidate(FALSE);
	}
#endif
}

int CXTColorPopup::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CXTColorSelectorCtrl::OnCreate(lpCreateStruct) == -1)
		return -1;

	BOOL bOfficeTheme = GetTheme()->GetTheme() != xtThemeDefault;

	if (bOfficeTheme)
	{
		ModifyStyle(WS_DLGFRAME | WS_THICKFRAME | WS_BORDER, 0, SWP_FRAMECHANGED);
		ModifyStyleEx(WS_EX_STATICEDGE | WS_EX_WINDOWEDGE | WS_EX_DLGMODALFRAME, 0, SWP_FRAMECHANGED);
	}
	else
	{
		ModifyStyle(0, WS_DLGFRAME, SWP_FRAMECHANGED);
	}

	if (bOfficeTheme && XTAuxData().bMenuShadows && m_bDisplayShadow)
	{
		XTShadowsManager()->SetShadow(m_hWnd, m_rcExclude);

#ifdef _XTP_INCLUDE_CONTROLBARS
		if (CXTCoolMenu::m_iMenuBarAlign && !m_rcExclude.IsRectEmpty())
			XTShadowsManager()->SetShadow(m_rcExclude, m_hWnd);
#endif
	}

	CXTPWindowRect rcWindow(this);
	CRect rcWork = XTPMultiMonitor()->GetWorkArea(rcWindow);

	bool bMoveWindow = false;
	CSize size = rcWindow.Size();

	// move right
	if (rcWindow.left < rcWork.left)
	{
		rcWindow.left = rcWork.left;
		rcWindow.right = rcWindow.left + size.cx;
		bMoveWindow = true;
	}

	// move left
	else if (rcWindow.right > rcWork.right)
	{
		rcWindow.right = rcWork.right;
		rcWindow.left = rcWindow.right - size.cx;
		bMoveWindow = true;
	}

	// move up
	if (rcWindow.bottom > rcWork.bottom)
	{
		rcWindow.bottom = rcWork.bottom;
		rcWindow.top = rcWindow.bottom - size.cy;
		bMoveWindow = true;
	}

	if (bMoveWindow)
	{
		MoveWindow(&rcWindow);
	}

	CXTPMouseMonitor::SetupHook(this);

	m_pParentWnd->SendMessage(CPN_XT_DROPDOWN,
		(WPARAM)m_clrColor, m_callerParam);

	return 0;
}

// Adds a window to send color picker notifications to.
void CXTColorPopup::AddListener(HWND hwndListener)
{
	m_listeners.Add(hwndListener);
}

void CXTColorPopup::EndSelection(int nCurSel)
{
	CXTPMouseMonitor::SetupHook(NULL);

	OnEndSelection(nCurSel, m_callerParam);

	PostMessage(WM_CLOSE);

}

void CXTColorPopup::OnKillFocus(CWnd* pNewWnd)
{
	CWnd::OnKillFocus(pNewWnd);

	if (!m_pColorDlg)
	{
		EndSelection(-1);
	}
}

void CXTColorPopup::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rc;
	GetClientRect(&rc);

	if (!rc.PtInRect(point) && !IsColorDlgVisible())
	{
		EndSelection(-1);
		return;
	}
	CXTColorSelectorCtrl::OnLButtonDown(nFlags, point);
}

void CXTColorPopup::OnNcPaint()
{
	BOOL bOfficeTheme = GetTheme()->GetTheme() != xtThemeDefault;

	if (bOfficeTheme)
	{
		CWindowDC dc(this);
		const COLORREF clrFrame = GetXtremeColor(XPCOLOR_MENUBAR_BORDER);
		CRect rc;
		GetWindowRect(&rc);
		int cx = rc.Width(); // for right border is exclusive
		int cy = rc.Height() ; // see above
		dc.Draw3dRect(0, 0, cx, cy, clrFrame, clrFrame);

	#ifdef _XTP_INCLUDE_CONTROLBARS
		if (!m_rcExclude.IsRectEmpty())
			::DrawAdjacentBorder(&dc, GetXtremeColor(XPCOLOR_TOOLBAR_FACE), m_rcExclude, rc);
	#endif

	}
	else
	{
		Default();
	}
}

void CXTColorPopup::OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS FAR* lpncsp)
{
	BOOL bOfficeTheme = GetTheme()->GetTheme() != xtThemeDefault;

	if (bOfficeTheme)
	{
		// adjust non-client area for border space
		lpncsp->rgrc[0].left += 1;
		lpncsp->rgrc[0].top += 1;
		lpncsp->rgrc[0].right += -1;
		lpncsp->rgrc[0].bottom += -1;
	}
	else
	{
		CWnd::OnNcCalcSize(bCalcValidRects, lpncsp);
	}
}

