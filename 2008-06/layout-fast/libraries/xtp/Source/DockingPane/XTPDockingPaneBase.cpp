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

BOOL CXTPDockingPaneBase::DoPropExchange(CXTPPropExchange* pPX)
{
	PX_Long(pPX, _T("DockingCX"), m_szDocking.cx, 0);
	PX_Long(pPX, _T("DockingCY"), m_szDocking.cy, 0);

	return TRUE;
}

