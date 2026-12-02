// =============================================================================
// CXTColorLum.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTColorLum.cpp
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

CXTColorLum::CXTColorLum()
{
	m_ptMousePos.y = 0;
}

CXTColorLum::~CXTColorLum()
{
}

BOOL CXTColorLum::OnEraseBkgnd(CDC* /*pDC*/)
{
	return TRUE;
}

void CXTColorLum::GetLumBarRect(CRect& rect)
{
	GetClientRect(&rect);
	rect.DeflateRect(0, 4);
	rect.right = rect.left + 14;
}

void CXTColorLum::SetColor(double nHue, double nSat)
{
	m_nHue = nHue;
	m_nSat = nSat;
	Invalidate(FALSE);
}

void CXTColorLum::SetLuminance(double l)
{
	m_nLum = l;

	CRect rcBar;
	GetLumBarRect(rcBar);

	// Set the slider position based on the current
	// luminance.
	m_ptMousePos.y = rcBar.top + rcBar.Height()-(long)((double)rcBar.Height() * l);
	Invalidate(FALSE);
}

void CXTColorLum::DrawLuminanceBar(CDC* pDC)
{
	CRect rcBar;
	GetLumBarRect(rcBar);

	int  cy = rcBar.Height();
	int  cx = rcBar.Width();

	// fill color picker bitmap
	for (int y = 0; y < cy; y++)
	{
		COLORREF clr;
		if (y == cy)
		{
			clr = RGB(0x00, 0x00, 0x00);
		}
		else if (y == 0)
		{
			clr = RGB(0xff, 0xff, 0xff);
		}
		else
		{
			clr = HLStoRGB(m_nHue, (double)((double)(cy - y)/(double)cy), m_nSat);
		}

		pDC->FillSolidRect(rcBar.left, y + rcBar.top, cx, 1, clr);
	}
}

void CXTColorLum::DrawSliderArrow(CDC* pDC)
{
	CRect rc;
	GetClientRect(&rc);
	rc.left += 17;

	int x = rc.left;
	int y = m_ptMousePos.y;

	CRect rcBar;
	GetLumBarRect(rcBar);
	y = max(rcBar.top, y);
	y = min(rcBar.bottom, y);

	CPen pen1(PS_SOLID, 1, RGB(0x00, 0x00, 0x00));
	CPen pen2(PS_SOLID, 1, GetXtremeColor(COLOR_3DSHADOW));

	CPen* pOldPen = pDC->SelectObject((m_eHasFocus == focusLumination) ? &pen1 : &pen2);

	pDC->MoveTo(x + 7, y-4);
	pDC->LineTo(x + 9, y-4);
	pDC->MoveTo(x + 5, y-3);
	pDC->LineTo(x + 9, y-3);
	pDC->MoveTo(x + 3, y-2);
	pDC->LineTo(x + 9, y-2);
	pDC->MoveTo(x + 1, y-1);
	pDC->LineTo(x + 9, y-1);
	pDC->MoveTo(x, y);
	pDC->LineTo(x + 9, y);
	pDC->MoveTo(x + 2, y + 1);
	pDC->LineTo(x + 9, y + 1);
	pDC->MoveTo(x + 4, y + 2);
	pDC->LineTo(x + 9, y + 2);
	pDC->MoveTo(x + 6, y + 3);
	pDC->LineTo(x + 9, y + 3);
	pDC->MoveTo(x + 8, y + 4);
	pDC->LineTo(x + 9, y + 4);

	if (m_eHasFocus != focusLumination)
	{
		COLORREF clr = RGB(0x00, 0x00, 0x00);
		pDC->SetPixel(x, y, clr);
		pDC->SetPixel(x + 1, y, clr);
		pDC->SetPixel(x + 1, y-1, clr);
		pDC->SetPixel(x + 2, y-1, clr);
		pDC->SetPixel(x + 3, y-2, clr);
		pDC->SetPixel(x + 4, y-2, clr);
		pDC->SetPixel(x + 5, y-3, clr);
		pDC->SetPixel(x + 6, y-3, clr);
		pDC->SetPixel(x + 7, y-4, clr);
		pDC->SetPixel(x + 8, y-4, clr);
		pDC->SetPixel(x + 8, y-3, clr);
		pDC->SetPixel(x + 8, y-2, clr);
		pDC->SetPixel(x + 8, y-1, clr);
		pDC->SetPixel(x + 8, y, clr);
		pDC->SetPixel(x + 8, y + 1, clr);
		pDC->SetPixel(x + 8, y + 2, clr);
		pDC->SetPixel(x + 8, y + 3, clr);
		pDC->SetPixel(x + 8, y + 4, clr);
		pDC->SetPixel(x + 7, y + 3, clr);
		pDC->SetPixel(x + 6, y + 3, clr);
		pDC->SetPixel(x + 5, y + 2, clr);
		pDC->SetPixel(x + 4, y + 2, clr);
		pDC->SetPixel(x + 3, y + 1, clr);
		pDC->SetPixel(x + 2, y + 1, clr);
	}

	pDC->SelectObject(pOldPen);
}

void CXTColorLum::UpdateCursorPos(CPoint point)
{
	point.x = 0;

	CRect rcBar;
	GetLumBarRect(rcBar);

	point.y = max(rcBar.top, point.y);
	point.y = min(rcBar.bottom, point.y);
	double cy = (double)rcBar.Height();

	m_nLum = double(double(cy - (point.y - rcBar.top))/cy);

	GetParent()->SendMessage(XTWM_UPDATECOLOR, 0, (LPARAM)m_hWnd);

	m_ptMousePos = point;

	Invalidate(FALSE);
}

BOOL CXTColorLum::PreTranslateMessage(MSG* pMsg)
{
	if (m_eHasFocus == focusLumination)
	{
		CRect rcBar;
		GetLumBarRect(rcBar);

		switch (pMsg->message)
		{
		case WM_KEYDOWN:
			{
				TCHAR vkey = (TCHAR)pMsg->wParam;
				switch (vkey)
				{
				case VK_UP:
					m_ptMousePos.y--;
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

void CXTColorLum::OnSetFocus(CWnd* pOldWnd)
{
	CXTColorBase::OnSetFocus(pOldWnd);
	m_eHasFocus = focusLumination;

	Invalidate(FALSE);
}

void CXTColorLum::OnKillFocus(CWnd* pNewWnd)
{
	CXTColorBase::OnKillFocus(pNewWnd);
	m_eHasFocus = focusNone;

	Invalidate(FALSE);
}

