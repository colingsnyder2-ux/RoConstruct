// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include <G3D/CoordinateFrame.h>

namespace RBX
{
	namespace Reflection
	{
		// INFERRED: reproduce original getValue argument order for bool.
		template<>
		bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<bool>;

		// INFERRED: reproduce original getValue argument order for float.
		template<>
		bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
		template class TypedPropertyDescriptor<float>;

		// INFERRED: reproduce original getValue argument order for BrickColor.
		template<>
		bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<>
		bool TypedPropertyDescriptor<BrickColor>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<BrickColor>;

		// INFERRED: reproduce original getValue argument order for G3D::CoordinateFrame.
		template<>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(
		    const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}

		template<>
		bool TypedPropertyDescriptor<G3D::CoordinateFrame>::hasStringValue() const
		{
			return false;
		}
		template class TypedPropertyDescriptor<G3D::CoordinateFrame>;
	}
}
