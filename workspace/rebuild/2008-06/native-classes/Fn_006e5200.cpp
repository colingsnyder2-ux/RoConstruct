// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/DockingPane
// hand-written 006e5200 CThreadLocal<CXTPDockingPaneKeyboardHook>::CreateObject: explicit instantiation (afxtls_.h template) with the keyboard-hook unit includes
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

template CNoTrackObject* CThreadLocal<CXTPDockingPaneKeyboardHook>::CreateObject();
