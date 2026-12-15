// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// RefPropDescriptor<Instance, Instance>::equalValues (live undef from OneBuildLayoutInstance / v8tree Instance descriptors):
// the one RefPropDescriptor instance whose equalValues no unit emitted. Body as in RefPropDescriptorMembers.cpp
// (getValue(a) == getValue(b), the donor reflection.h inline body).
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
