// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// 00435eb0 CClassTreeView::OnInitialUpdate hand-written (body from CClassTreeView.cpp)
// PARKED: 63.53; original calls std::for_each<bind_t> out-of-line (0x434ed0), ours inlines it; needs for_each noinline overlay
#include "CClassTreeView.h"
#include "reflection/object.h"
#include "reflection/enumconverter.h"
#include "reflection/Metadata.h"
#include "AuthoringSettings.h"
#include <boost/bind.hpp>
#include <algorithm>

void CClassTreeView::OnInitialUpdate()
{
    CXTTreeView::OnInitialUpdate();
    boost::recursive_mutex::scoped_lock lock(RBX::Reflection::sync());
    addClass(&RBX::Reflection::ClassDescriptor::rootDescriptor());
    std::for_each(RBX::Reflection::EnumDescriptor::enumsBegin(), RBX::Reflection::EnumDescriptor::enumsEnd(),
                  boost::bind(&CClassTreeView::addEnum, this, _1));
    TVSORTCB sort;
    sort.hParent = TVI_ROOT;
    sort.lpfnCompare = compareItems;
    GetTreeCtrl().SortChildrenCB(&sort);
}
