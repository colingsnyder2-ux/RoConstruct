// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/mfc-noinline-comctl /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/DockingPane
// hand-written 006e5490 CXTPDockingPaneManager::OnCreatePane: verbatim upstream xtp-11.2.2 body from XTPDockingPaneManager.cpp as its own unit
#include "stdafx.h"
#include "Common/XTPColorManager.h"
#include "Common/XTPDrawHelpers.h"
#include "Common/XTPImageManager.h"
#include "Common/XTPToolTipContext.h"
#include "Common/XTPPropExchange.h"
#include "TabManager/XTPTabManager.h"
#include "XTPDockingPaneManager.h"
#include "XTPDockingPaneLayout.h"
#include "XTPDockingPaneBase.h"
#include "XTPDockingPane.h"
#include "XTPDockingPaneSplitterContainer.h"
#include "XTPDockingPaneTabbedContainer.h"
#include "XTPDockingPaneMiniWnd.h"
#include "XTPDockingPanePaintManager.h"
#include "XTPDockingPaneLayout.h"
#include "XTPDockingPaneAutoHidePanel.h"
#include "XTPDockingPaneContext.h"
#include "XTPDockingPaneKeyboardHook.h"

CXTPDockingPaneBase* CXTPDockingPaneManager::OnCreatePane(XTPDockingPaneType type, CXTPDockingPaneLayout* pLayout)
{
	CXTPDockingPaneBase* pPane = NULL;
	switch (type)
	{
		case xtpPaneTypeDockingPane:
			pPane = new CXTPDockingPane(pLayout);
			break;

		case xtpPaneTypeSplitterContainer:
			pPane = new CXTPDockingPaneSplitterContainer(pLayout);
			break;

		case xtpPaneTypeTabbedContainer:
			pPane = new CXTPDockingPaneTabbedContainer(pLayout);
			break;

		case xtpPaneTypeClient:
			pPane = new CXTPDockingPaneClientContainer(pLayout);
			break;

		case xtpPaneTypeMiniWnd:
			pPane = new CXTPDockingPaneMiniWnd(pLayout);
			break;

		case xtpPaneTypeAutoHidePanel:
			pPane = new CXTPDockingPaneAutoHidePanel(pLayout);
			break;
	}
	ASSERT(pPane);
	return pPane;
}
