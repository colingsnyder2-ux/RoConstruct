// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/enumconverter.h"
#include "util/Utilities.h"
#include <string>

namespace RBX
{
	template<>
	std::string StringConverter<const Lua::AllEnumDescriptors*>::convertToString(
	    const Lua::AllEnumDescriptors* const& value)
	{
		return "Enums";
	}

	template<>
	std::string StringConverter<const Reflection::EnumDescriptor*>::convertToString(
	    const Reflection::EnumDescriptor* const& value)
	{
		return value->name.c_str();
	}

	template<>
	std::string StringConverter<const Reflection::EnumDescriptor::Item*>::convertToString(
	    const Reflection::EnumDescriptor::Item* const& value)
	{
		return value->name.c_str();
	}
}
