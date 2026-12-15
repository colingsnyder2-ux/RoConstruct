// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/std-noinline-string
// 2008-06 native property log line 00449b00 (inactive; unit of CIDEDocManager, original name not recovered). Shape from the
// mined analog src/2008-06/00449b00.cpp: a property with a string value is written as "\t\t<category>.<name>: <value>" to the
// current Log (provider 00976b4c) with no NULL test on the returned Log, as an information entry.
#include "reflection/property.h"
#include "leaves2008/Log2008.h"
#include <G3D/format.h>

// PARKED: 225 B vs 233 B. The target evaluates getStringValue() first, then c_str() of the name, then the category, then the value
// into registers before pushing the format arguments. Rejected: inline args (225 B), named locals in that order (231 B),
// value kept in a named std::string with inline descriptor reads (227 B).
// INFERRED: name (cdecl, ConstProperty by value = descriptor + instance on the stack).
void logProperty(RBX::Reflection::ConstProperty property)
{
	if (property.getDescriptor().hasStringValue())
	{
		RBX::Log::current()->writeEntry(RBX::Log::Information,
			G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.name.c_str(), property.getDescriptor().name.name.c_str(), property.getStringValue().c_str()).c_str());
	}
}
