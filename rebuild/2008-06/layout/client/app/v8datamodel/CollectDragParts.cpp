// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include <boost/weak_ptr.hpp>
#include <vector>

namespace RBX
{
void collectDragParts(const std::vector<Instance*>& instances, std::vector<boost::weak_ptr<PartInstance> >& parts)
{
    for (unsigned i = 0; i < instances.size(); ++i)
        PartInstance::findParts(instances[i], parts);
}
}

template class std::vector<RBX::Instance *,std::allocator<RBX::Instance *> >;
