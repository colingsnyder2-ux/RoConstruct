// Recovered 2008 ThreadRef bridge bodies from tools/rbxgs/Client/App/script/ThreadRef.cpp.
#include "script/ThreadRef.h"
#include "G3D/format.h"
#include <stdexcept>

namespace RBX
{
	namespace Lua
	{
		template<> void ThreadRef::NodeBridge::on_newindex(ThreadRef::NodePtr&, const char* name, lua_State*)
		{
			throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
		}

		FunctionRef lua_tofunction(lua_State* L, int index)
		{
			return FunctionRef(L, index);
		}
	}
}
