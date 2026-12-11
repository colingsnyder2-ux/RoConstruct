// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Common/XTPWinThemeWrapper.h"
#include "Common/XTPDrawHelpers.h"
#include "Resource.h"
#include "XTDefines.h"
#include "XTUtil.h"
#include "XTGlobal.h"
#include "XTButton.h"
#include "XTThemeManager.h"
#include "XTButtonTheme.h"
#include "XTCaptionTheme.h"
#include "XTCaption.h"
#include "XTCaptionPopupWnd.h"

IMPLEMENT_THEME_HOST(CXTCaptionButton)
IMPLEMENT_THEME_REFRESH(CXTCaptionButton, CXTButton)

CXTCaptionButton::CXTCaptionButton()
: CXTButton(GetThemeFactoryClass())
, m_pCaption(NULL)
{
}

DWORD CXTCaptionButton::SetXButtonStyle(DWORD /*dwxStyle*/, BOOL bRedraw/*= TRUE*/)
{
	DWORD dwOldStyle = m_dwxStyle;

	CXTCaption* pCaption = DYNAMIC_DOWNCAST(CXTCaption, GetSafeHwnd() ? GetParent() : 0);
	if (pCaption)
	{
		// set the button font and colors.
		SetColorFace(pCaption->m_clrFace);
		SetColorText(pCaption->m_clrText);
		SetColorShadow(GetXtremeColor(COLOR_3DDKSHADOW));

		// set the button font to match caption font.
		SetFont(pCaption->GetFont());

		// Redraw the button.
		if (bRedraw)
			Invalidate();
	}

	return dwOldStyle;
}

