#define NOMINMAX
#include <map>
#include <vector>
#include <list>
#include <set>
#include <string>
#include <boost/shared_ptr.hpp>
#include "PropertyGridItems.h"
#include "reflection/Metadata.h"
#include "reflection/property.h"
namespace RBX { namespace Reflection {} using namespace Reflection; }
namespace RBX {
template<class T, class GridItem, class Descriptor>
void XItem<T, GridItem, Descriptor>::applyValue(const T& value)
{
    try {
        std::vector<boost::shared_ptr<RBX::Instance> > instances;
        // grid->groups' end iterator is read once, before the loop (0043eb1e).
        const RBX::SelectionGroup::iterator groupEnd = grid->groups.end();
        // The classes end iterator is read before begin (0043eb2a: [this + 0x134] first).
        const std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator end = classes.end();
        for (std::vector<const RBX::Reflection::ClassDescriptor*>::const_iterator it = classes.begin(); it != end; ++it) {
            const RBX::Reflection::ClassDescriptor* descriptor = *it;
            RBX::SelectionGroup& groups = grid->groups;
            RBX::SelectionGroup::iterator found = groups.find(descriptor);
            if (found != groupEnd) {
                for (std::vector<boost::shared_ptr<RBX::Instance> >::iterator i = found->second.begin(), iend = found->second.end(); i != iend; ++i)
                    instances.push_back(*i);
            }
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
}
template class XItem<G3D::Color3,CXTPPropertyGridItemColor,RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >;
