// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/reflection.h"
#include "v8tree/Instance.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* instance) const
		{
			return getset->getValue(instance); // as RefPropDescriptorMembers.cpp; no unit emitted the <Instance, Instance> getValue
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template Instance* RefPropDescriptor<Instance, Instance>::getValue(const DescribedBase*) const;
		template bool RefPropDescriptor<Instance, Instance>::equalValues(const DescribedBase*, const DescribedBase*) const;
	}
}
