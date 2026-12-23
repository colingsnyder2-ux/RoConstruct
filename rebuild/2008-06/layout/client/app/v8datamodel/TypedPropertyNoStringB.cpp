// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/BrickColor.h"
#include "G3D/CoordinateFrame.h"
#include "reflection/property.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		std::string TypedPropertyDescriptor<G3D::CoordinateFrame>::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		template<>
		std::string TypedPropertyDescriptor<BrickColor>::getStringValue(const DescribedBase* instance) const
		{
			return PropertyDescriptor::getStringValue(instance);
		}

		template<>
		bool TypedPropertyDescriptor<BrickColor>::setStringValue(DescribedBase* instance, const std::string& text) const
		{
			hasStringValue();
			return false;
		}

	}
}
