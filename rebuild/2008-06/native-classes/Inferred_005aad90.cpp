// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include
// INFERRED: RBX::Lua::Bridge::sub_005aad90 (placeholder name for 005aad90 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "lua/LuaBridge.h"
#include "script/ScriptContext.h"

namespace RBX { namespace Lua {

template<>
int Bridge<boost::shared_ptr<ThreadRef::Node>, 1>::sub_005aad90(lua_State* L)
{
	boost::shared_ptr<ThreadRef::Node>* p =
		(boost::shared_ptr<ThreadRef::Node>*)luaL_checkudata(L, 1, className);
	p->~shared_ptr<ThreadRef::Node>();
	return 0;
}

} }
