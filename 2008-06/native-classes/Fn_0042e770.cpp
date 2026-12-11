// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_DLL /D_LIB /D_XTP_STATICLINK /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/CommandBars
// 0042e770 public: virtual class ATL::CStringT<char,class StrTraitMFC_DLL<char,class ATL::ChTraitsCRT<char> > > __thiscall CXTPControl::GetDescription(void)const  as its own unit (template mode, extract_fn.py; includes from XTPControl.cpp), no afx prelude.
#include "stdafx.h"
#include "Resource.h"
#include "Common/Resource.h"
#include "Common/XTPResourceManager.h"
#include "Common/XTPImageManager.h"
#include "XTPControl.h"
#include "XTPControls.h"
#include "XTPMouseManager.h"
#include "XTPCommandBar.h"
#include "XTPPaintManager.h"
#include "XTPToolbar.h"
#include "XTPCommandBars.h"
#include "XTPPopupBar.h"
#include "XTPCustomizeTools.h"
#include "XTPSoundManager.h"
#define new DEBUG_NEW
#undef THIS_FILE
#define STATE_SYSTEM_HASPOPUP   (0x40000000)

template ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char> > > CXTPControl::GetDescription(void)const;
