// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: a shared_ptr<DescribedBase> has no string form; the body follows the 2008 no-string-form types BrickColor /
#include "reflection/property.h"
#include <boost/shared_ptr.hpp>

namespace RBX
{
	namespace Reflection
	{
		template<>
		std::string TypedPropertyDescriptor<boost::shared_ptr<DescribedBase> >::getStringValue(
		    const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

	}
}
