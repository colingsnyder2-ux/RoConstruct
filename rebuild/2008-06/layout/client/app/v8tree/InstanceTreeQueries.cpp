// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8tree/Instance.h"
#include "reflection/reflection.h"

namespace RBX
{
#ifdef INSTANCE_HEADER_DECLARES_TREE_QUERY_WRAPPERS
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isDescendentOf(
		&Instance::isDescendentOf2, "IsDescendantOf", "ancestor", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<Instance, bool(boost::shared_ptr<Instance>), 1> func_isAncestorOf(
		&Instance::isAncestorOf2, "IsAncestorOf", "descendent", Reflection::FunctionDescriptor::AnyCaller);
#endif
}
