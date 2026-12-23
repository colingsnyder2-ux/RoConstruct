// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template std::vector<RBX::Reflection::Value,
    std::allocator<RBX::Reflection::Value> >::~vector<RBX::Reflection::Value,
    std::allocator<RBX::Reflection::Value> >(void);
