// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/member.h"
#include "reflection/property.h"
#include "util/Name.h"

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template std::_Vector_const_iterator<RBX::Reflection::PropertyDescriptor *,
    std::allocator<RBX::Reflection::PropertyDescriptor *> > RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::findDescriptor(RBX::Name const &)const;
