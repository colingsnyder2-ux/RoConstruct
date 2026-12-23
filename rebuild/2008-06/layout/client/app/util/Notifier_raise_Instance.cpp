// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/XmlElement.h"
#include <algorithm>
#include "v8datamodel/MergeBinder2008.h" // IReferenceBinder (announceID slot 0)
#include <boost/bind.hpp>

template void RBX::Notifier<RBX::Instance, RBX::DescendantAdded>::raise(
    RBX::DescendantAdded, RBX::Listener<RBX::Instance, RBX::DescendantAdded>*) const;
