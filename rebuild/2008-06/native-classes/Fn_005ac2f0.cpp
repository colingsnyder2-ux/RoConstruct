// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 005ac2f0 hand-written: LuaArguments::pushTable<vector<shared_ptr<Instance>>::const_iterator> (class decl + instantiation from TwinInst_005a9c70.cpp)
#include "lua/LuaBridge.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include "reflection/function.h"
#include "script/LuaAtomicClasses.h"
#include "script/ThreadRef.h"
#include "v8tree/Instance.h"
#include "util/ContentProvider.h"
#include "lua.h"
namespace RBX
{
	namespace Lua
	{
		// INFERRED: unit-local declaration; layout and members copied from LuaBridge2008/LuaArguments2008.h (vtable
		// 00844174: size() 0061a5f0, get(int, Value&) 0061bcb0; offset +0xc, L +0x10).
		class LuaArguments : public Reflection::FunctionDescriptor::Arguments
		{
		private:
			const int offset;
			lua_State* L;

		public:
			LuaArguments(lua_State* L, int offset)
				: offset(offset),
				  L(L)
			{
			}
			virtual size_t size() const;
			virtual void get(int index, Reflection::Value& value) const;

		public:
			static bool get(lua_State* L, int luaIndex, Reflection::Value& value, bool nested); // 005ad380
			static int push(const Reflection::Value& value, lua_State* const L);                // 005aba50

			// Donor script/LuaArguments.h pushTable: lua_createtable 00612570, push 005aba50 per element,
			// lua_rawseti(L, -2, ++i) 00612780, return 1.
			template<typename T>
			static int pushTable(T first, T last, lua_State* const L)
			{
				lua_createtable(L, last - first, 0);

				int i = 0;
				for (; first != last; first++)
				{
					push(*first, L);
					lua_rawseti(L, -2, ++i);
				}

				return 1;
			}
		};
	}
}
template int RBX::Lua::LuaArguments::pushTable<std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator>(
	std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator, std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator,
	lua_State* const);
