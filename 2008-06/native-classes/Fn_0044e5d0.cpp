// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0044e5d0 void __cdecl std::_Uninit_fill_n<struct CRobloxControlColorSelector::CColorInfo *,unsigned int,struct CRobloxControlColorSelector::CColorInfo,class std::allocator<struct CRobloxControlColorSelector::CColorInfo> >(struct CRobloxControlColorSelector::CColorInfo *,unsigned int,struct CRobloxControlColorSelector::CColorInfo const &,class std::allocator<struct CRobloxControlColorSelector::CColorInfo> &,struct std::_Nonscalar_ptr_iterator_tag,struct std::_Range_checked_iterator_tag) as its own unit (template mode, extract_fn.py; includes from Roblox.cpp), no afx prelude.
#include <stddef.h>
#include "AppLeaves2008/DHTMLWindowService2008.h"
#include "AppLeaves2008/IDEDocManager2008.h"
#include "CRobloxDHtmlDialog.h"
#include "util/Http.h"
#include <exdispid.h>
#include <afxpriv.h>
#include <stdexcept>
#include "AppLeaves2008/RbxDocTemplates2008.h"
#include "CRobloxApp.h"
#include "CRobloxCommandLineInfo.h"
#include "util/standardout.h"
#include <stdlib.h>
#include <string>
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/Color3uint8.h>
#include <algorithm>
#include <ostream>

template void std::_Uninit_fill_n<CRobloxControlColorSelector::CColorInfo *,unsigned int,CRobloxControlColorSelector::CColorInfo,std::allocator<CRobloxControlColorSelector::CColorInfo> >(CRobloxControlColorSelector::CColorInfo *,unsigned int,CRobloxControlColorSelector::CColorInfo const &,std::allocator<CRobloxControlColorSelector::CColorInfo> &,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
