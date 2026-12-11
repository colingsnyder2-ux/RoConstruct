// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Resource.h"
#include "XTWndHook.h"

CXTWindowMap CXTWindowMap::m_mapHooks;

////////////////////////////////////////////////////////////////
// CXTWindowMap implementation
////////////////////////////////////////////////////////////////
CXTWindowMap::CXTWindowMap()
{

}

CXTWindowMap::~CXTWindowMap()
{

}

LRESULT CALLBACK CXTWindowMap::HookWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	// Set up MFC message state just in case anyone wants it
	// This is just like AfxCallWindowProc, but we can't use that because
	// a CXTWndHook is not a CWnd.
	MSG& curMsg = AfxGetThreadState()->m_lastSentMsg;
	MSG  oldMsg = curMsg;
	curMsg.hwnd = hWnd;
	curMsg.message = message;
	curMsg.wParam = wParam;
	curMsg.lParam = lParam;

	// Get hook object for this window. Get from hook map
	CXTWndHook* pXTWndHook = m_mapHooks.Lookup(hWnd);
	ASSERT(pXTWndHook);
	if (!pXTWndHook)
		return 0;

	LRESULT lResult;

	// Window is being destroyed: unhook all hooks (for this window)
	// and pass message to original window proc
	if (message == WM_NCDESTROY)
	{
		WNDPROC wndproc = pXTWndHook->m_pOldWndProc;
		m_mapHooks.RemoveAll(hWnd);
		lResult = ::CallWindowProc(wndproc, hWnd, message, wParam, lParam);

	}

	// pass to message hook
	else
	{
		lResult = pXTWndHook->WindowProc(message, wParam, lParam);
	}

	curMsg = oldMsg;
	return lResult;
}

void CXTWindowMap::Add(HWND hWnd, CXTWndHook* pXTWndHook)
{
	ASSERT(hWnd && ::IsWindow(hWnd));

	// Add to front of list
	pXTWndHook->m_pNextHook = Lookup(hWnd);
	SetAt(hWnd, pXTWndHook);

	// If this is the first hook added, subclass the window
	if (pXTWndHook->m_pNextHook == NULL)
	{
		pXTWndHook->m_pOldWndProc = (WNDPROC)GetWindowLongPtr(
			hWnd, GWLP_WNDPROC);
		SetWindowLongPtr(hWnd, GWLP_WNDPROC, (LONG_PTR)HookWndProc);
	}

	// just copy wndproc from next hook
	else
	{
		pXTWndHook->m_pOldWndProc = pXTWndHook->m_pNextHook->m_pOldWndProc;
	}

	ASSERT(pXTWndHook->m_pOldWndProc);
}

void CXTWindowMap::Remove(CXTWndHook* pUnHook)
{
	HWND hWnd = pUnHook->m_hWnd;
	ASSERT(hWnd && ::IsWindow(hWnd));

	CXTWndHook* pHook = Lookup(hWnd);
	ASSERT(pHook);
	if (!pHook)
		return;

	if (pHook == pUnHook)
	{
		// hook to remove is the one in the hash table: replace w/next
		if (pHook->m_pNextHook)
		{
			SetAt(hWnd, pHook->m_pNextHook);
		}

		// This is the last hook for this window: restore wnd proc
		else
		{
			RemoveKey(hWnd);
			SetWindowLongPtr(hWnd, GWLP_WNDPROC, (LONG_PTR)pHook->m_pOldWndProc);
		}
	}
	else
	{
		// Hook to remove is in the middle: just remove from linked list
		while (pHook->m_pNextHook != pUnHook)
		{
			pHook = pHook->m_pNextHook;
		}

		ASSERT(pHook && pHook->m_pNextHook == pUnHook);
		pHook->m_pNextHook = pUnHook->m_pNextHook;
	}
}

void CXTWindowMap::RemoveAll(HWND hWnd)
{
	CXTWndHook* pXTWndHook;
	while ((pXTWndHook = Lookup(hWnd)) != NULL)
	{
		pXTWndHook->HookWindow((HWND)NULL);
	}
}

CXTWndHook* CXTWindowMap::Lookup(HWND hWnd)
{
	CXTWndHook* pFound = NULL;
	if (!CMapPtrToPtr::Lookup(hWnd, (void*&)pFound))
		return NULL;
	ASSERT_KINDOF(CXTWndHook, pFound);
	return pFound;
}

IMPLEMENT_DYNAMIC(CXTWindowMap, CMapPtrToPtr)

