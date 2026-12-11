// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Common/XTPWinThemeWrapper.h"
#include "Common/XTPColorManager.h"
#include "Common/XTPDrawHelpers.h"
#include "XTThemeManager.h"
#include "XTSplitterWndTheme.h"

IMPLEMENT_THEME_FACTORY(CXTSplitterWndTheme)

/////////////////////////////////////////////////////////////////////////////
// CXTSplitterWndTheme

CXTSplitterWndTheme::CXTSplitterWndTheme()
{
}

void CXTSplitterWndTheme::RefreshMetrics()
{
	CXTThemeManagerStyle ::RefreshMetrics();

	m_clrSplitterFace = GetSysColor(COLOR_3DFACE);
	m_clrSplitterBorders = GetSysColor(COLOR_3DSHADOW);
}

