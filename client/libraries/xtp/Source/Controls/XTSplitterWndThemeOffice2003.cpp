// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Common/XTPWinThemeWrapper.h"
#include "Common/XTPColorManager.h"
#include "Common/XTPDrawHelpers.h"
#include "XTThemeManager.h"
#include "XTSplitterWndTheme.h"

void CXTSplitterWndThemeOffice2003::RefreshMetrics()
{
	CXTSplitterWndThemeOfficeXP::RefreshMetrics();

	if (!XTPColorManager()->IsLunaColorsDisabled())
	{
		XTPCurrentSystemTheme systemTheme = XTPColorManager()->GetCurrentSystemTheme();

		switch (systemTheme)
		{
		case xtpSystemThemeBlue:
		case xtpSystemThemeRoyale:
		case xtpSystemThemeAero:
			m_clrSplitterFace = RGB(216, 231, 252);
			m_clrSplitterBorders = RGB(158, 190, 245);
			break;

		case xtpSystemThemeOlive:
			m_clrSplitterFace = RGB(226, 231, 191);
			m_clrSplitterBorders = RGB(171, 192, 138);
			break;

		case xtpSystemThemeSilver:
			m_clrSplitterFace = RGB(223, 223, 234);
			m_clrSplitterBorders = RGB(177, 176, 195);
			break;
		}

	}
}

