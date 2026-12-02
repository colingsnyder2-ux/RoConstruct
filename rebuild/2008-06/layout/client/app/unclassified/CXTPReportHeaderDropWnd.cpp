// =============================================================================
// CXTPReportHeaderDropWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPReportHeaderDropWnd.cpp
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

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/ReportControl
#include "stdafx.h"
#include "Common/XTPDrawHelpers.h"
#include "XTPReportDefines.h"
#include "XTPReportHeader.h"
#include "XTPReportPaintManager.h"
#include "XTPReportColumn.h"
#include "XTPReportDragDrop.h"
#include "XTPReportControl.h"
#include "XTPReportColumns.h"

CXTPReportHeaderDropWnd::CXTPReportHeaderDropWnd(COLORREF crColor)
	: m_clr(crColor)
{
	m_nHeight = 0;
}

CXTPReportHeaderDropWnd::~CXTPReportHeaderDropWnd()
{
}

BEGIN_MESSAGE_MAP(CXTPReportHeaderDropWnd, CWnd)
	//{{AFX_MSG_MAP(CXTPReportHeaderDropWnd)
	ON_WM_ERASEBKGND()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CXTPReportHeaderDropWnd message handlers

BOOL CXTPReportHeaderDropWnd::Create(int nHeight)
{
	m_nHeight = nHeight + 20;

	DWORD dwStyle = WS_POPUP | WS_DISABLED;
	DWORD dwExStyle = WS_EX_TOOLWINDOW ;

	BOOL bResult = CreateEx(dwExStyle, AfxRegisterWndClass(0, AfxGetApp()->LoadStandardCursor(IDC_ARROW)), NULL, dwStyle,
		0, 0, 12, m_nHeight,
		NULL, NULL, NULL);

	CRgn rgn1, rgn2;
	POINT ptArrow[7];

	ptArrow[0].x = 8;   ptArrow[0].y = 0;
	ptArrow[1].x = 8;   ptArrow[1].y = 4;
	ptArrow[2].x = 11;  ptArrow[2].y = 4;
	ptArrow[3].x = 6;   ptArrow[3].y = 9;
	ptArrow[4].x = 1;   ptArrow[4].y = 4;
	ptArrow[5].x = 4;   ptArrow[5].y = 4;
	ptArrow[6].x = 4;   ptArrow[6].y = 0;
	rgn1.CreatePolygonRgn(ptArrow, 7, ALTERNATE);


	ptArrow[0].x = 4;   ptArrow[0].y = m_nHeight;
	ptArrow[1].x = 4;   ptArrow[1].y = m_nHeight-4;
	ptArrow[2].x = 0;   ptArrow[2].y = m_nHeight-4;
	ptArrow[3].x = 6;   ptArrow[3].y = m_nHeight-10;
	ptArrow[4].x = 12;  ptArrow[4].y = m_nHeight-4;
	ptArrow[5].x = 8;   ptArrow[5].y = m_nHeight-4;
	ptArrow[6].x = 8;   ptArrow[6].y = m_nHeight;
	rgn2.CreatePolygonRgn(ptArrow, 7, ALTERNATE);

	m_rgn.CreateRectRgn(0, 0, 12, nHeight);
	m_rgn.CombineRgn(&rgn1, &rgn2, RGN_OR);
	SetWindowRgn(m_rgn, FALSE);

	rgn1.DeleteObject();
	rgn2.DeleteObject();

	return bResult;
}

void CXTPReportHeaderDropWnd::PostNcDestroy()
{
	m_rgn.DeleteObject();

	CWnd::PostNcDestroy();
	delete this;
}

BOOL CXTPReportHeaderDropWnd::OnEraseBkgnd(CDC* pDC)
{
	pDC->FillSolidRect(0, 0, 12, m_nHeight, m_clr);
	return TRUE;
}

void CXTPReportHeaderDropWnd::SetWindowPos(int x, int y)
{
	CWnd::SetWindowPos(&wndTop,
		x - 6, y - (m_nHeight / 2), 0, 0,
		SWP_NOSIZE | SWP_SHOWWINDOW | SWP_NOACTIVATE);
}

