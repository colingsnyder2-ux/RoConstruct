// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// STOPGAP, NOT BYTE-EXACT (never census): StringConverter<const Lua::AllEnumDescriptors*>, <const EnumDescriptor*> and
// <const EnumDescriptor::Item*>::convertToString. The 2008 exe has no such functions (the Enums / Enum / EnumItem bridges'
// __tostring thunks inline the strings, see AppUnit5A8_2008ScriptContext.cpp: "Enums" literal 00834370 and the descriptor name);
// the mined pre-4475 analog Bridge::on_tostring objects call them, so they get defined symbols with the same output.
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/enumconverter.h"
#include "util/Utilities.h"
#include <string>

namespace RBX
{
	template<>
	std::string StringConverter<const Lua::AllEnumDescriptors*>::convertToString(const Lua::AllEnumDescriptors* const& value)
	{
		return "Enums";
	}

	template<>
	std::string StringConverter<const Reflection::EnumDescriptor*>::convertToString(const Reflection::EnumDescriptor* const& value)
	{
		return value->name.c_str();
	}

	template<>
	std::string StringConverter<const Reflection::EnumDescriptor::Item*>::convertToString(const Reflection::EnumDescriptor::Item* const& value)
	{
		return value->name.c_str();
	}
}
