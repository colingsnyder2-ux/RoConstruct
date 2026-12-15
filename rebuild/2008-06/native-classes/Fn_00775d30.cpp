// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/PropertyGrid
// 00775d30 protected: void __thiscall CXTMaskEditT<class CEdit>::OnKeyDown(unsigned int,unsigned int,unsigned int) as its own unit (template mode, extract_fn.py; includes from XTPPropertyGridInplaceEdit.cpp), no afx prelude.
#include "stdafx.h"
#include "Common/XTPVC80Helpers.h"
#include "Common/XTPDrawHelpers.h"
#include "XTPPropertyGridInplaceEdit.h"
#include "XTPPropertyGridInplaceButton.h"
#include "XTPPropertyGridInplaceList.h"
#include "XTPPropertyGridItem.h"
#include "XTPPropertyGrid.h"
#include "XTPPropertyGridDefines.h"
#define new DEBUG_NEW
#undef THIS_FILE
#define AFX_WNDCOMMCTL_UPDOWN_REG 0x00040

template void CXTMaskEditT<CEdit>::OnKeyDown(unsigned int,unsigned int,unsigned int);
