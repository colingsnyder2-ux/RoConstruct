// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/part-embedded /I{headers}/engine-world
#include "reflection/property.h"

namespace RBX { namespace Reflection {
	// STOPGAP: match original bool comparison evaluation order at 0040a5c0.
	template <>
	bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	template class TypedPropertyDescriptor<bool>;
}}
