// =============================================================================
// CXTColorWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTColorWnd.cpp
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
#include "Resource.h"
#include "Common/XTPDrawHelpers.h"
#include "Common/XTPColorManager.h"
#include "Common/XTPSystemHelpers.h"
#include "XTNotify.h"
#include "XTColorRef.h"
#include "XTColorDialog.h"
#include "XTColorPageCustom.h"
#define DEFAULT_LUMINANCE 0.50f

CXTColorWnd::CXTColorWnd()
{
}

CXTColorWnd::~CXTColorWnd()
{
}

BOOL CXTColorWnd::OnEraseBkgnd(CDC* /*pDC*/)
{
	return TRUE;
}

void CXTColorWnd::UpdateCursorPos(CPoint point)
{
	CRect rcClient;
	GetClientRect(rcClient);

	if (point.y < 0) point.y = 0;
	if (point.x < 0) point.x = 0;
	if (point.y > rcClient.bottom) point.y = rcClient.bottom;
	if (point.x > rcClient.right) point.x = rcClient.right;
	m_ptMousePos = point;

	m_nHue = (double)point.x / (double)rcClient.Width();
	m_nSat = (double)(rcClient.Height() - point.y) / (double)rcClient.Height();

	GetParent()->SendMessage(XTWM_UPDATECOLOR, 0, (LPARAM)m_hWnd);

	Invalidate(FALSE);
}

BOOL CXTColorWnd::PreTranslateMessage(MSG* pMsg)
{
	if (m_eHasFocus == focusColorWheel)
	{
		switch (pMsg->message)
		{
		case WM_KEYDOWN:
			{
				CRect rect;
				GetClientRect(&rect);

				TCHAR vkey = (TCHAR)pMsg->wParam;
				switch (vkey)
				{
				case VK_LEFT:
					m_ptMousePos.x--;
					UpdateCursorPos(m_ptMousePos);
					return TRUE;

				case VK_UP:
					m_ptMousePos.y--;
					UpdateCursorPos(m_ptMousePos);
					return TRUE;

				case VK_RIGHT:
					m_ptMousePos.x++;
					UpdateCursorPos(m_ptMousePos);
					return TRUE;

				case VK_DOWN:
					m_ptMousePos.y++;
					UpdateCursorPos(m_ptMousePos);
					return TRUE;
				case VK_RETURN:
				case VK_SPACE:
					CPropertyPage* pParentPage = (CPropertyPage*)GetParent();
					ASSERT_VALID(pParentPage);

					CPropertySheet* pParentSheet = (CPropertySheet*)pParentPage->GetParent();
					ASSERT_VALID(pParentSheet);

					pParentSheet->EndDialog(IDOK);
					break;
				}
			}
			break;
		}
	}

	return CStatic::PreTranslateMessage(pMsg);
}

void CXTColorWnd::DrawCrossHair(CDC* pDC)
{
	int x = m_ptMousePos.x;
	int y = m_ptMousePos.y;

	CPen pen1(PS_SOLID, 1, RGB(0xff, 0xff, 0xff));
	CPen pen2(PS_SOLID, 1, RGB(0x00, 0x00, 0x00));

	CPen* pOldPen = pDC->SelectObject((m_eHasFocus == focusColorWheel) ? &pen1 : &pen2);

	pDC->MoveTo(x-5, y-1);
	pDC->LineTo(x-10, y-1);
	pDC->MoveTo(x-5, y);
	pDC->LineTo(x-10, y);
	pDC->MoveTo(x-5, y + 1);
	pDC->LineTo(x-10, y + 1);

	pDC->MoveTo(x + 5, y-1);
	pDC->LineTo(x + 10, y-1);
	pDC->MoveTo(x + 5, y);
	pDC->LineTo(x + 10, y);
	pDC->MoveTo(x + 5, y + 1);
	pDC->LineTo(x + 10, y + 1);

	pDC->MoveTo(x-1, y-5);
	pDC->LineTo(x-1, y-10);
	pDC->MoveTo(x, y-5);
	pDC->LineTo(x, y-10);
	pDC->MoveTo(x + 1, y-5);
	pDC->LineTo(x + 1, y-10);

	pDC->MoveTo(x-1, y + 5);
	pDC->LineTo(x-1, y + 10);
	pDC->MoveTo(x, y + 5);
	pDC->LineTo(x, y + 10);
	pDC->MoveTo(x + 1, y + 5);
	pDC->LineTo(x + 1, y + 10);

	pDC->SelectObject(pOldPen);
}

void CXTColorWnd::SetColor(double nHue, double nSat)
{
	SetHue(nHue);
	SetSaturation(nSat);
}

void CXTColorWnd::SetHue(double h)
{
	m_nHue = h;
	CRect rc;
	GetClientRect(&rc);
	m_ptMousePos.x = (long)((double)rc.Width() * h);
	Invalidate(FALSE);
}

void CXTColorWnd::SetSaturation(double s)
{
	m_nSat = s;
	CRect rc;
	GetClientRect(&rc);
	m_ptMousePos.y = rc.Height()-(long)((double)rc.Height() * s);
	Invalidate(FALSE);
}

void CXTColorWnd::OnSetFocus(CWnd* pOldWnd)
{
	CXTColorBase::OnSetFocus(pOldWnd);
	m_eHasFocus = focusColorWheel;

	Invalidate(FALSE);
}

void CXTColorWnd::OnKillFocus(CWnd* pNewWnd)
{
	CXTColorBase::OnKillFocus(pNewWnd);
	m_eHasFocus = focusNone;

	Invalidate(FALSE);
}

