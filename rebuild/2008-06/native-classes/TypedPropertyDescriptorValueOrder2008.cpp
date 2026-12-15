// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
#include "v8datamodel/PartInstance.h"
#include <G3D/CoordinateFrame.h>

namespace RBX { namespace Reflection {
	// STOPGAP: match target value-comparison evaluation order.
	template <>
	bool TypedPropertyDescriptor<BrickColor>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	template class TypedPropertyDescriptor<BrickColor>;

	// STOPGAP: match target value-comparison evaluation order.
	template <>
	bool TypedPropertyDescriptor<G3D::CoordinateFrame>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	template class TypedPropertyDescriptor<G3D::CoordinateFrame>;
}}
