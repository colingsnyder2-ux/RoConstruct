// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "AppUnit558_2008/InstanceDescendantRemoving2008.h"
#include "v8xml/XmlElement.h"
#include <algorithm>
#include "v8datamodel/MergeBinder2008.h"  // IReferenceBinder (announceID slot 0)
#include <boost/bind.hpp>

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Notifier<RBX::Instance,RBX::DescendantAdded>::raise(RBX::DescendantAdded,
    RBX::Listener<RBX::Instance,RBX::DescendantAdded> *)const;
