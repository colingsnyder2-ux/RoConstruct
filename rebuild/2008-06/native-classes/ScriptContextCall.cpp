// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/boost-function-pod-vtable
// 2008-06 native RBX::ScriptContext::call(FunctionRef, ValueCollection) 005af830 (inactive). Sibling of
// executeInNewThread 005b0480 (ScriptContext2008State.cpp): same two bound closures, then the closure overload of call
// 005aed40 (pushArguments 005abf90 through function_obj vtable 008345ac, readResults 005ad6d0 through 008345b4).
#include "script/Script.h"
#include "script/ScriptContext.h"
#include "script/ThreadRef.h"
#include "LuaBridge2008/LuaArguments2008.h"
#include "boost/bind.hpp"
#include "lua/lua.hpp"

using namespace RBX;

namespace RBX
{
	void sub_005ad6d0(std::auto_ptr<std::vector<Reflection::Value> >& values, lua_State* L, unsigned int count);
}

// 005abf90 (same body as the static in ScriptContext2008State.cpp)
static size_t pushArguments(const Reflection::ValueCollection& arguments, lua_State* thread)
{
	size_t result = 0;
	for (Reflection::ValueCollection::const_iterator it = arguments.begin(), end = arguments.end(); it != end; ++it)
		result += Lua::LuaArguments2008::push(*it, thread);

	return result;
}

std::auto_ptr<Reflection::ValueCollection> ScriptContext::call(const Lua::FunctionRef& function, const Reflection::ValueCollection& arguments)
{
	std::auto_ptr<Reflection::ValueCollection> result;
	call(
		function,
		boost::bind(&pushArguments, boost::cref(arguments), _1),
		boost::bind(&sub_005ad6d0, boost::ref(result), _1, _2)
	);
	return result;
}
