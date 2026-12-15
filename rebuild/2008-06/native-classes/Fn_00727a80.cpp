// native-flags: /O2 /Ob1 /GS /EHsc /MD /D_DLL /D_LIB /D_XTP_STATICLINK /D_WIN32_WINNT=0x0400 /D_WIN32_IE=0x0400 /DWINVER=0x0400 /I{headers}/../../../work/native-client/xtp-shadow /I{headers}/../../../tools/libs/xtp-11.2.2/Source /FICommon/XTPDLLExports.h /FIXTToolkitPro.h /I{headers}/../../../tools/libs/xtp-11.2.2/Source/Ribbon
// 00727a80 class ATL::CStringT<char,class StrTraitMFC_DLL<char,class ATL::ChTraitsCRT<char> > > __cdecl GetColorName(enum XTPRibbonTabContextColor) as its own unit (template mode, extract_fn.py; includes from XTPRibbonTheme.cpp), no afx prelude.
#include "stdafx.h"
#include "Common/XTPImageManager.h"
#include "Common/XTPVC80Helpers.h"
#include "Common/XTPOffice2007Image.h"
#include "Common/XTPResourceManager.h"
#include "TabManager/XTPTabManager.h"
#include "TabManager/XTPTabPaintManager.h"
#include "CommandBars/XTPOffice2007Theme.h"
#include "CommandBars/XTPOffice2007FrameHook.h"
#include "CommandBars/XTPControlPopup.h"
#include "CommandBars/XTPControlComboBox.h"
#include "CommandBars/XTPControlEdit.h"
#include "CommandBars/XTPCommandBar.h"
#include "CommandBars/XTPPopupBar.h"
#include "CommandBars/XTPStatusBar.h"
#include "CommandBars/XTPCommandBars.h"
#include "XTPRibbonGroup.h"
#include "XTPRibbonBar.h"
#include "XTPRibbonTheme.h"
#include "XTPRibbonTab.h"
#undef THIS_FILE
#define new DEBUG_NEW
#define XTP_DTT_GLOWSIZE        (1UL << 11)     // iGlowSize has been specified
#define XTP_DTT_COMPOSITED      (1UL << 13)     // Draws text with antialiased alpha (needs a DIB section)

template ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char> > > GetColorName(XTPRibbonTabContextColor);
