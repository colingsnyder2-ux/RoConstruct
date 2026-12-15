// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
#include "v8datamodel/PartInstance.h"
#include <G3D/CoordinateFrame.h>

namespace RBX { namespace Reflection {
	// STOPGAP: reproduce target argument order for bool.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_Bool(TypedPropertyDescriptor<bool>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<bool>::equalValues(a, b);
	}

	// STOPGAP: reproduce target argument order for float.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_Float(TypedPropertyDescriptor<float>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<float>::equalValues(a, b);
	}

	// STOPGAP: reproduce target argument order for BrickColor.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_BrickColor(TypedPropertyDescriptor<BrickColor>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<BrickColor>::equalValues(a, b);
	}

	// STOPGAP: reproduce target argument order for G3D::CoordinateFrame.
	template <>
	__declspec(noinline) bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	static __declspec(noinline) bool keep_CoordinateFrame(TypedPropertyDescriptor<G3D::CoordinateFrame>* self, const DescribedBase* a, const DescribedBase* b)
	{
		return self->TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(a, b);
	}
}}
