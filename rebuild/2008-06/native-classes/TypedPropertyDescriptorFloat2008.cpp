// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/part-embedded /I{headers}/engine-world
#include "reflection/property.h"

namespace RBX { namespace Reflection {
	// 00445b10: original float comparison argument order (byte-exact).
	template <>
	bool TypedPropertyDescriptor<float>::equalValues(const DescribedBase* a, const DescribedBase* b) const
	{
		return getValue(a) == getValue(b);
	}
	template class TypedPropertyDescriptor<float>;
}}
