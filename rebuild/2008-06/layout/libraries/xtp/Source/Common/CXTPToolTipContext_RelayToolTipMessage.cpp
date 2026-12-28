// CXTPToolTipContext_RelayToolTipMessage.cpp
// Part of the Codejock Xtreme Toolkit.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#include "stdafx.h"
#define _XTP_EXCLUDE_HTML
#include <mshtml.h>
#include <mshtmhst.h>
#include "XTPToolTipContext.h"
#include "XTPVC80Helpers.h"
#include "XTPDrawHelpers.h"
#include "XTPColorManager.h"
#include "XTPImageManager.h"
#include "XTPOffice2007Image.h"
#include "XTPSystemHelpers.h"
#include "XTPRichRender.h"
#include "XTPResourceManager.h"
#undef THIS_FILE
#define new DEBUG_NEW
#pragma warning (disable : 4097) // typedef-name 'CXTPToolTipContextTipOfficeCtrl' used as synonym for class-name 'CRichEditToolTip'
#define WM_SYSKEYFIRST WM_SYSKEYDOWN
#define WM_SYSKEYLAST WM_SYSDEADCHAR
#define VERSION_IE5             MAKELONG(80, 5)
#define TTS_NOANIMATE           0x10
#define TTS_NOFADE              0x20
#define TTS_BALLOON             0x40
#define CS_DROPSHADOW       0x00020000
#define TTM_SETTITLEA           (WM_USER + 32)  // wParam = TTI_*, lParam = char* szTitle
#define TTM_SETTITLEW           (WM_USER + 33)  // wParam = TTI_*, lParam = wchar* szTitle
#define TTM_SETTITLE            TTM_SETTITLEW
#define TTM_SETTITLE            TTM_SETTITLEA
#define WF_TRACKINGTOOLTIPS 0x0400
#define IS_INTRESOURCE(x) (((size_t)(x) >> 16) == 0)

void CXTPToolTipContext::RelayToolTipMessage(CWnd* pToolTip, MSG* pMsg)
{
	// transate the message based on TTM_WINDOWFROMPOINT
	MSG msg = *pMsg;
	msg.hwnd = (HWND)pToolTip->SendMessage(TTM_WINDOWFROMPOINT, 0, (LPARAM)&msg.pt);
	CPoint pt = pMsg->pt;
	if (msg.message >= WM_MOUSEFIRST && msg.message <= WM_MOUSELAST)
		::ScreenToClient(msg.hwnd, &pt);
	msg.lParam = MAKELONG(pt.x, pt.y);

	// relay mouse event before deleting old tool
	pToolTip->SendMessage(TTM_RELAYEVENT, 0, (LPARAM)&msg);
}
