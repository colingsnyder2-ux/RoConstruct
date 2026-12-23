// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: same accessor pattern as EnumPropDescriptor in reflection.h (every typed descriptor forwards to its
#include "reflection/reflection.h"

namespace RBX
{
	namespace Reflection
	{
		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::isReadOnly() const
		{
			return getset->isReadOnly();
		}

		template<typename Class, typename ReturnType>
		ReturnType* RefPropDescriptor<Class, ReturnType>::getValue(const DescribedBase* instance) const
		{
			return getset->getValue(instance);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setValue(DescribedBase* instance, ReturnType* value) const
		{
			getset->setValue(instance, value);
		}

		template<typename Class, typename ReturnType>
		bool RefPropDescriptor<Class, ReturnType>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<typename Class, typename ReturnType>
		DescribedBase* RefPropDescriptor<Class, ReturnType>::getRefValue(const DescribedBase* instance) const
		{
			return getValue(instance);
		}

		template<typename Class, typename ReturnType>
		void RefPropDescriptor<Class, ReturnType>::setRefValue(DescribedBase* instance, DescribedBase* value) const
		{
			setValue(instance, dynamic_cast<ReturnType*>(value));
		}
	}
}
