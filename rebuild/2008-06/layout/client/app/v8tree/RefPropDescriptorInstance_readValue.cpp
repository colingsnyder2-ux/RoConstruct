// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/MergeBinder2008.h"
#include "v8tree/Instance.h"
#include "util/Name.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		void RefPropDescriptor<Instance, Instance>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			binder.announceIDREF(element, instance, this);
		}

	}
}
