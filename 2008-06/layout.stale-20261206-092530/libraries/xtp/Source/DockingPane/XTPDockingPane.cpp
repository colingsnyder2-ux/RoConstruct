// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/DockingPane
#include "stdafx.h"
#include "Common/XTPVC80Helpers.h"
#include "TabManager/XTPTabManager.h"
#include "Common/XTPPropExchange.h"
#include "XTPDockingPaneLayout.h"
#include "XTPDockingPaneBase.h"
#include "XTPDockingPaneSplitterContainer.h"
#include "XTPDockingPaneTabbedContainer.h"
#include "XTPDockingPane.h"
#include "XTPDockingPaneMiniWnd.h"
#include "XTPDockingPaneManager.h"
#include "XTPDockingPaneAutoHidePanel.h"

BOOL CXTPDockingPane::DoPropExchange(CXTPPropExchange* pPX)
{
	CXTPDockingPaneBase::DoPropExchange(pPX);

	PX_String(pPX, _T("Title"), m_strTitle);
	PX_Int(pPX, _T("ID"), m_nID, 0);

	PX_Int(pPX, _T("IconID"), m_nIconID, -1);
	PX_ULong(pPX, _T("Options"), m_dwOptions, 0);

	int nIndex = 0;
	CXTPPaneIndexToPaneMap* pMap = (CXTPPaneIndexToPaneMap*)pPX->m_dwData;

	if (!pPX->IsLoading())
	{
		XTP_DOCKINGPANE_INFO* pInfo = m_pLayout->FindPane(this);
		ASSERT(pInfo);
		if (pInfo)
		{

			nIndex = pInfo->pDockingHolder ? pInfo->pDockingHolder->m_nIndex : 0;
			PX_Int(pPX, _T("DockingHolder"), nIndex, 0);
			nIndex = pInfo->pFloatingHolder ? pInfo->pFloatingHolder->m_nIndex : 0;
			PX_Int(pPX, _T("FloatingHolder"), nIndex, 0);
			nIndex = pInfo->pLastHolder ? pInfo->pLastHolder->m_nIndex : 0;
			PX_Int(pPX, _T("LastHolder"), nIndex, 0);
		}
	}
	else
	{
		XTP_DOCKINGPANE_INFO info (this);

		PX_Int(pPX, _T("DockingHolder"), nIndex, 0);
		if (nIndex) info.pDockingHolder = (CXTPDockingPaneBase*)(*pMap)[nIndex];
		PX_Int(pPX, _T("FloatingHolder"), nIndex, 0);
		if (nIndex) info.pFloatingHolder = (CXTPDockingPaneBase*)(*pMap)[nIndex];
		PX_Int(pPX, _T("LastHolder"), nIndex, 0);
		if (nIndex) info.pLastHolder = (CXTPDockingPaneBase*)(*pMap)[nIndex];
		m_pLayout->m_lstPanes.AddTail(info);

	}

	PX_Long(pPX, _T("MinTrackX"), m_ptMinTrackSize.x, 0);
	PX_Long(pPX, _T("MinTrackY"), m_ptMinTrackSize.y, 0);
	PX_Long(pPX, _T("MaxTrackX"), m_ptMaxTrackSize.x, 32000);
	PX_Long(pPX, _T("MaxTrackY"), m_ptMaxTrackSize.y, 32000);

	if (pPX->GetSchema() > _XTP_SCHEMA_97)
	{
		PX_DWord(pPX, _T("TabColor"), (DWORD&)m_clrItemTab, COLORREF_NULL);
		PX_Int(pPX, _T("HelpId"), m_nIDHelp, 0);

		DWORD dwData = (DWORD)m_dwData;
		PX_DWord(pPX, _T("Tag"), dwData, 0);
		if (pPX->IsLoading()) m_dwData = dwData;
	}

	return m_nID > 0;
}

