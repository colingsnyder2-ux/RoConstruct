// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Resource.h"
#include "XTWndHook.h"

/////////////////////////////////////////////////////////////////////////////
// CXTWndHook implementation
/////////////////////////////////////////////////////////////////////////////
CXTWndHook::CXTWndHook()
{
	m_pNextHook = NULL;
	m_pOldWndProc = NULL;
	m_hWnd = NULL;
}

CXTWndHook::~CXTWndHook()
{
	if (IsWindowHooked())
	{
		HookWindow((HWND)NULL);
	}
}

LRESULT CXTWndHook::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return m_pNextHook ? m_pNextHook->WindowProc(message, wParam, lParam) :
		::CallWindowProc(m_pOldWndProc, m_hWnd, message, wParam, lParam);
}

LRESULT CXTWndHook::Default()
{
	// MFC stores current MSG in thread state
	MSG& curMsg = AfxGetThreadState()->m_lastSentMsg;
	// Note: must explicitly call CXTWndHook::WindowProc to avoid infinite
	// recursion on virtual function
	return CXTWndHook::WindowProc(curMsg.message, curMsg.wParam, curMsg.lParam);
}

