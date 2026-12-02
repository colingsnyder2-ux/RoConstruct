// =============================================================================
// CXTPGroupLine.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPGroupLine.cpp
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

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/CommandBars
#include "stdafx.h"
#include "Resource.h"
#include "Common/XTPResourceManager.h"
#include "Common/XTPDrawHelpers.h"
#include "XTPCustomizeOptionsPage.h"
#include "XTPCustomizeSheet.h"
#include "XTPToolBar.h"
#include "XTPCommandBars.h"

CXTPGroupLine::CXTPGroupLine()
{
	m_themeButton.OpenThemeData(0, L"BUTTON");
}

BEGIN_MESSAGE_MAP(CXTPGroupLine, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()

void CXTPGroupLine::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	COLORREF clrText = GetSysColor(COLOR_BTNTEXT);

	if (m_themeButton.IsAppThemeReady() &&
		FAILED(m_themeButton.GetThemeColor(BP_GROUPBOX, GBS_NORMAL, TMT_TEXTCOLOR, &clrText)))
	{
		clrText = GetSysColor(COLOR_BTNTEXT);
	}

	BOOL bRightToLeft = GetExStyle() & WS_EX_RTLREADING;

	CString strText;
	GetWindowText(strText);

	CXTPClientRect rc(this);

	CXTPFontDC font(&dc, GetFont());
	dc.SetBkMode(TRANSPARENT);
	dc.SetTextColor(clrText);

	dc.DrawText(strText, rc, DT_SINGLELINE | DT_VCENTER |
		(bRightToLeft ? DT_RIGHT | DT_RTLREADING: DT_LEFT));

	CRect rcLine(0, rc.top, 0, rc.bottom);
	dc.DrawText(strText, rcLine, DT_SINGLELINE | DT_VCENTER | DT_CALCRECT);

	if (bRightToLeft)
		rcLine.SetRect(rc.left, rc.top, rc.right -  + rcLine.Width() - 6, rc.bottom);
	else
		rcLine.SetRect(rc.left + rcLine.Width() + 6, rc.top, rc.right, rc.bottom);

	COLORREF clrLine = GetSysColor(COLOR_3DSHADOW);
	if (m_themeButton.IsAppThemeReady() &&
		SUCCEEDED(m_themeButton.GetThemeColor(BP_GROUPBOX, GBS_NORMAL, TMT_BORDERCOLORHINT, &clrLine)))
	{
		dc.FillSolidRect(rcLine.left, rcLine.CenterPoint().y, rcLine.Width(), 1, clrLine);
	}
	else
	{
		dc.FillSolidRect(rcLine.left, rcLine.CenterPoint().y, rcLine.Width(), 1, GetSysColor(COLOR_3DSHADOW));
		dc.FillSolidRect(rcLine.left, rcLine.CenterPoint().y + 1, rcLine.Width(), 1, GetSysColor(COLOR_3DHIGHLIGHT));
	}
}

