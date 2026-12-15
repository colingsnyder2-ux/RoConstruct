// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
#include "v8datamodel/PartInstance.h"
#include <G3D/CoordinateFrame.h>

namespace RBX { namespace Reflection {
	// STOPGAP: reproduce original getValue argument order for bool.
	template <>
	bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	template class TypedPropertyDescriptor<bool>;

	// STOPGAP: reproduce original getValue argument order for float.
	template <>
	bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	template class TypedPropertyDescriptor<float>;

	// STOPGAP: reproduce original getValue argument order for BrickColor.
	template <>
	bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	// dsfix2: original vtable slot 6 for this type is `xor al,al; ret` (0060a2f0): no string form.
	template <>
	bool TypedPropertyDescriptor<BrickColor>::hasStringValue() const
	{
		return false;
	}
	template class TypedPropertyDescriptor<BrickColor>;

	// STOPGAP: reproduce original getValue argument order for G3D::CoordinateFrame.
	template <>
	bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	// dsfix2: original vtable slot 6 for this type is `xor al,al; ret` (0060a2f0): no string form.
	template <>
	bool TypedPropertyDescriptor<G3D::CoordinateFrame>::hasStringValue() const
	{
		return false;
	}
	template class TypedPropertyDescriptor<G3D::CoordinateFrame>;
}}
