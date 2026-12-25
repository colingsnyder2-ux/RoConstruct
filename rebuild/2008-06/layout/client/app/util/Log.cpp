// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <windows.h>
#include "reflection/property.h"
#include "leaves2008/Log2008.h"
#include <G3D/format.h>

double getLocalTimeOfDay()
{
	SYSTEMTIME time;
	GetLocalTime(&time);
	return (time.wHour * 60 + time.wMinute) * 60 + time.wMilliseconds * 0.001f;
}

// PARKED: 225 B vs 233 B. The target evaluates getStringValue() first, then c_str() of the name, then the category, then the value
// into registers before pushing the format arguments. Rejected: inline args (225 B), named locals in that order (231 B),
// value kept in a named std::string with inline descriptor reads (227 B).
// INFERRED: name (cdecl, ConstProperty by value = descriptor + instance on the stack).
void logProperty(RBX::Reflection::ConstProperty property)
{
	if (property.getDescriptor().hasStringValue())
	{
		RBX::Log::current()->writeEntry(
		    RBX::Log::Information, G3D::format("\t\t%s.%s: %s", property.getDescriptor().category.name.c_str(),
		                               property.getDescriptor().name.name.c_str(), property.getStringValue().c_str())
		                               .c_str());
	}
}
