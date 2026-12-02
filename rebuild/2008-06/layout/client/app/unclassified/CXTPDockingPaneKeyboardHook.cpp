// =============================================================================
// CXTPDockingPaneKeyboardHook.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CXTPDockingPaneKeyboardHook.cpp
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

// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/DockingPane
#include "stdafx.h"
#include "Common/XTPResourceManager.h"
#include "Common/XTPDrawHelpers.h"
#include "Common/Resource.h"
#include "Resource.h"
#include "TabManager/XTPTabPaintManager.h"
#include "TabManager/XTPTabManager.h"
#include "XTPDockingPaneKeyboardHook.h"
#include "XTPDockingPane.h"
#include "XTPDockingPanePaintManager.h"
#include "XTPDockingPaneManager.h"
#include "XTPDockingPaneMiniWnd.h"

CThreadLocal<CXTPDockingPaneKeyboardHook> CXTPDockingPaneKeyboardHook::_xtpKeyboardThreadState;

CXTPDockingPaneKeyboardHook::CXTPDockingPaneKeyboardHook()
{
	m_pWindowSelect = 0;

	m_hHookKeyboard = 0;

#ifdef _AFXDLL
	m_pModuleState = 0;
#endif
}

CXTPDockingPaneKeyboardHook::~CXTPDockingPaneKeyboardHook()
{
	ASSERT(m_mapSites.IsEmpty());
	ASSERT(m_hHookKeyboard == 0);
}

CXTPDockingPaneManager* CXTPDockingPaneKeyboardHook::FindFocusedManager()
{
	HWND hWnd = GetFocus();
	while (hWnd)
	{
		CXTPDockingPaneManager* pManager = Lookup(hWnd);
		if (pManager)
		{
			if (!pManager->GetSite()->IsWindowEnabled())
				return FALSE;

			return pManager;
		}

		LONG dwStyle = ::GetWindowLong(hWnd, GWL_STYLE);

		if (dwStyle & WS_CHILD)
		{
			hWnd = ::GetParent(hWnd);
		}
		else if (::GetWindowLong(hWnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)
		{
			CXTPDockingPaneMiniWnd* pMinWnd = DYNAMIC_DOWNCAST(CXTPDockingPaneMiniWnd,
				CWnd::FromHandle(hWnd));

			if (pMinWnd != NULL)
				return pMinWnd->GetDockingPaneManager();

			return NULL;
		}
		else return NULL;
	}
	return NULL;
}

LRESULT CALLBACK CXTPDockingPaneKeyboardHook::KeyboardProc(int code, WPARAM wParam, LPARAM lParam)
{
	CXTPDockingPaneKeyboardHook* pKeyboardManager = GetThreadState();

	if (code != HC_ACTION)
		return CallNextHookEx(pKeyboardManager->m_hHookKeyboard, code, wParam, lParam);

	if ((!(HIWORD(lParam) & KF_UP)))
	{
		if (wParam == VK_TAB && GetKeyState(VK_CONTROL) < 0 && !(HIWORD(lParam) & KF_ALTDOWN))
		{
			SAFE_MANAGE_STATE(pKeyboardManager->m_pModuleState);

			CXTPDockingPaneWindowSelect*& pWindowSelect = pKeyboardManager->m_pWindowSelect;

			if (pWindowSelect)
			{
				pWindowSelect->OnKeyDown(VK_TAB, 0, 0);
				return TRUE;
			}

			CXTPDockingPaneManager* pManager = pKeyboardManager->FindFocusedManager();
			if (pManager && (pManager->IsKeyboardNavigateEnabled() & xtpPaneKeyboardUseCtrlTab))
			{
				pWindowSelect = (CXTPDockingPaneWindowSelect*)pManager->GetKeyboardWindowSelectClass()->CreateObject();
				pWindowSelect->m_pManager = pManager;
				pWindowSelect->m_bActivatePanes = FALSE;

				BOOL bResult = pWindowSelect->DoModal();

				delete pWindowSelect;
				pWindowSelect = 0;

				if (bResult)
					return TRUE;
			}
		}

		if ((HIWORD(lParam) & KF_ALTDOWN) && (wParam == VK_F7) && GetKeyState(VK_CONTROL) >= 0)
		{
			SAFE_MANAGE_STATE(pKeyboardManager->m_pModuleState);

			CXTPDockingPaneWindowSelect*& pWindowSelect = pKeyboardManager->m_pWindowSelect;

			if (pWindowSelect)
			{
				pWindowSelect->OnKeyDown(VK_TAB, 0, 0);
				return TRUE;
			}

			CXTPDockingPaneManager* pManager = pKeyboardManager->FindFocusedManager();
			if (pManager && (pManager->IsKeyboardNavigateEnabled() & xtpPaneKeyboardUseAltF7))
			{
				pWindowSelect = (CXTPDockingPaneWindowSelect*)pManager->GetKeyboardWindowSelectClass()->CreateObject();
				pWindowSelect->m_pManager = pManager;
				pWindowSelect->m_bActivatePanes = TRUE;

				BOOL bResult = pWindowSelect->DoModal();

				delete pWindowSelect;
				pWindowSelect = 0;

				if (bResult)
					return TRUE;
			}
		}

		if ((HIWORD(lParam) & KF_ALTDOWN) && (wParam == VK_F6) && GetKeyState(VK_CONTROL) >= 0) // Alt + F6
		{
			SAFE_MANAGE_STATE(pKeyboardManager->m_pModuleState);

			CXTPDockingPaneManager* pManager = pKeyboardManager->FindFocusedManager();
			if (pManager && (pManager->IsKeyboardNavigateEnabled() & xtpPaneKeyboardUseAltF6))
			{
				pManager->PostMessage(WM_SYSCOMMAND,
					(UINT)(GetKeyState(VK_SHIFT) >= 0 ? SC_NEXTWINDOW : SC_PREVWINDOW), 0);
				return TRUE;
			}
		}

		if ((HIWORD(lParam) & KF_ALTDOWN) && ((wParam == 0xBD || wParam == VK_SUBTRACT)) &&
			GetKeyState(VK_CONTROL) >= 0 && GetKeyState(VK_SHIFT) >= 0) //  Alt + '-'
		{
			SAFE_MANAGE_STATE(pKeyboardManager->m_pModuleState);

			CXTPDockingPaneManager* pManager = pKeyboardManager->FindFocusedManager();
			if (pManager && (pManager->IsKeyboardNavigateEnabled() & xtpPaneKeyboardUseAltMinus))
			{
				CXTPDockingPane* pPane = pManager->GetActivePane();
				if (pPane)
				{
					if (!pPane->IsClosed() && !pPane->IsHidden())
						pManager->PostMessage(WM_SYSCOMMAND, SC_KEYMENU, MAKELONG(TEXT('-'), 0));
					return TRUE;
				}
			}
		}
	}

	return CallNextHookEx(pKeyboardManager->m_hHookKeyboard, code, wParam, lParam);
}

CXTPDockingPaneManager* CXTPDockingPaneKeyboardHook::Lookup(HWND hSite) const
{
	CXTPDockingPaneManager* pManager = NULL;
	if (m_mapSites.Lookup(hSite, pManager))
		return pManager;

	return NULL;
}

void CXTPDockingPaneKeyboardHook::SetupKeyboardHook(CXTPDockingPaneManager* pManager, BOOL bSetup)
{
	if (!pManager->GetSite())
		return;

	if (bSetup)
	{
		if (Lookup(pManager->GetSite()->GetSafeHwnd()))
			return;

		if (m_hHookKeyboard == 0)
		{
			m_hHookKeyboard = SetWindowsHookEx(WH_KEYBOARD, KeyboardProc, AfxGetInstanceHandle(), GetCurrentThreadId());
		}


#ifdef _AFXDLL
		m_pModuleState = AfxGetModuleState();
#endif

		m_mapSites.SetAt(pManager->GetSite()->GetSafeHwnd(), pManager);
	}
	else
	{
		if (Lookup(pManager->GetSite()->GetSafeHwnd()))
		{
			m_mapSites.RemoveKey(pManager->GetSite()->GetSafeHwnd());
		}

		if (m_hHookKeyboard && m_mapSites.IsEmpty())
		{
			UnhookWindowsHookEx(m_hHookKeyboard);
			m_hHookKeyboard = 0;
		}
	}
}

