// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_AFXDLL /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Controls
#include "stdafx.h"
#include "XTTreeCtrlView.h"

CXTTreeCtrl::~CXTTreeCtrl()
{
}

IMPLEMENT_DYNAMIC(CXTTreeCtrl, CTreeCtrl)

BEGIN_MESSAGE_MAP(CXTTreeCtrl, CTreeCtrl)
	//{{AFX_MSG_MAP(CXTTreeCtrl)
	ON_TREECTRL_REFLECT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CXTTreeCtrl message handlers

