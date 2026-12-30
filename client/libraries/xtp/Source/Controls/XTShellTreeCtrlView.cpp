// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "Common/XTPSystemHelpers.h"
#include "XTDefines.h"
#include "XTGlobal.h"
#include "XTVC50Helpers.h"
#include "XTShellPidl.h"
#include "XTShellSettings.h"
#include "XTTreeBase.h"
#include "XTShellTreeBase.h"
#include "XTShellTreeCtrlView.h"

IMPLEMENT_DYNAMIC(CXTShellTreeCtrl, CTreeCtrl)

CXTShellTreeCtrl::CXTShellTreeCtrl()
{
	m_pListCtrl = NULL;
	m_bAutoInit = TRUE;
	m_pTreeCtrl = (CTreeCtrl_Friendly*)this;
}

CXTShellTreeCtrl::~CXTShellTreeCtrl()
{
}

BEGIN_MESSAGE_MAP(CXTShellTreeCtrl, CTreeCtrl)
	ON_SHELLTREE_REFLECT()
	ON_MESSAGE(XTWM_SHELL_NOTIFY, OnUpdateShell)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CXTShellTreeCtrl message handlers

void CXTShellTreeCtrl::SelectionChanged(HTREEITEM hItem, CString strFolderPath)
{
	if (hItem != NULL && !m_bTunneling)
	{
		CWnd* pWndNotify = (CWnd*)m_pListCtrl;
		if (!::IsWindow(pWndNotify->GetSafeHwnd()))
		{
			pWndNotify = GetOwner();
		}

		// notify list control of selection change.
		if (::IsWindow(pWndNotify->GetSafeHwnd()))
		{
			pWndNotify->SendMessage(XTWM_SHELL_NOTIFY,
				(WPARAM)SHN_XT_TREESELCHANGE,
				(LPARAM)(CObject*)GetItemData(hItem));
		}
	}
	CXTShellTreeBase::SelectionChanged(hItem, strFolderPath);
}

LRESULT CXTShellTreeCtrl::OnUpdateShell(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	// Update selection of tree view to the
	case SHN_XT_SELECTCHILD:
		{
			XT_LVITEMDATA*  lplvid = (XT_LVITEMDATA*)lParam;
			ASSERT(lplvid != NULL);

			LockWindowUpdate();
			if (!FindTreeItem(GetSelectedItem(), lplvid, FALSE) && m_pListCtrl != NULL)
			{
				// The folder was not found so we send back a message
				// to the listview to execute the itemid
				m_pListCtrl->SendMessage(XTWM_SHELL_NOTIFY,
					(WPARAM)SHN_XT_NOFOLDER,
					(LPARAM)(CObject*)lplvid);
			}
			UnlockWindowUpdate();
		}
		break;

	default:
		break;
	}

	return 0;
}

bool CXTShellTreeCtrl::Init()
{
	if (!CXTShellTreeCtrlBase::Init())
		return false;

	if (m_bAutoInit)
	{
		DWORD dwStyle = (TVS_HASBUTTONS | TVS_HASLINES | TVS_LINESATROOT);

		if (XTOSVersionInfo()->IsWinXPOrGreater())
			dwStyle = (TVS_HASBUTTONS | TVS_SINGLEEXPAND | TVS_TRACKSELECT | TVS_SHOWSELALWAYS);

		if (InitializeTree(dwStyle))
		{
			PopulateTreeView();
		}

		// make the parent of the selected item visible if found.
		HTREEITEM hItem = GetSelectedItem();
		HTREEITEM hItemParent = GetParentItem(hItem);

		EnsureVisible(hItemParent ? hItemParent : hItem);
	}

	return true;
}

void CXTShellTreeCtrl::AssociateList(CWnd* pWnd)
{
	ASSERT_VALID(pWnd); // must be a valid window.

	if (::IsWindow(pWnd->GetSafeHwnd()))
	{
		m_pListCtrl = pWnd;

		// make sure list gets updated.
		m_pListCtrl->SendMessage(XTWM_SHELL_NOTIFY,
			(WPARAM)SHN_XT_TREESELCHANGE,
			(LPARAM)(CObject*)GetItemData(GetSelectedItem()));
	}
}

void CXTShellTreeCtrl::AssociateCombo(CWnd* pWnd)
{
	CXTShellTreeBase::AssociateCombo(pWnd);

	if (::IsWindow(pWnd->GetSafeHwnd()))
	{
		CString strSelectedPath;
		GetSelectedFolderPath(strSelectedPath);

		// make sure list gets updated.
		CXTShellTreeBase::SelectionChanged(
			GetSelectedItem(), strSelectedPath);
	}
}

