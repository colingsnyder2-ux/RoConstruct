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

