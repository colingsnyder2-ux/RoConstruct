// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// 0043ead0 XItem::applyValue instantiation hand-written unit (template body from PropertyGridItems2008.cpp)
#include "PropertyGridItems2008.h"
#include <stdio.h>
#include "util/Utilities.h"
#include "v8tree/Instance.h"
#include "DataModelLockInline.h" // out-of-line Lock bodies come from Fn_0043f1c0.obj
#include <algorithm>
#include <boost/bind.hpp>
namespace RBX {
void recordCameraHistory(const char* name, const Instance* context);
}
template<class T, class GridItem, class Descriptor>
void XItem<T, GridItem, Descriptor>::applyValue(const T& value)
{
    try {
        std::vector<boost::shared_ptr<RBX::Instance> > instances;
        // grid->groups' end iterator is read once, before the loop (0043eb1e).
        const RBX::SelectionGroup::iterator groupEnd = grid->groups.end();
        // The classes end iterator is read before begin (0043eb2a: [this + 0x134] first).
        const std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator end = classes.end();
        for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(); it != end;) {
            const RBX::Reflection::ClassDescriptor* descriptor = *it;
            RBX::SelectionGroup& groups = grid->groups;
            RBX::SelectionGroup::iterator found = groups.find(descriptor);
            if (found != groupEnd) {
                for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = found->second.begin(), iend = found->second.end(); i != iend; ++i)
                    instances.push_back(*i);
            }
            ++it;
        }
        std::for_each(instances.begin(), instances.end(),
                      boost::bind(&XItem::writeValue, this, boost::bind(&boost::shared_ptr<RBX::Instance>::get, _1), value));
        if (grid->dataModel) {
            RBX::DataModel::Lock lock(grid->dataModel);
            RBX::recordCameraHistory(descriptor->name.c_str(), grid->dataModel);
            grid->dataModel->setDirty(true);
        }
    } catch (std::exception& e) {
        AfxMessageBox(e.what());
    }
}

template void XItem<bool, CXTPPropertyGridItemBool, RBX::Reflection::TypedPropertyDescriptor<bool> >::applyValue(const bool&);
