// Recovered 2008 Lua bridge class names from tools/rbxgs/Client/App/script/LuaAtomicClasses.cpp.
#include "lua/LuaBridge.h"
#include "v8datamodel/BrickColor.h"
#include "G3D/CoordinateFrame.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"

namespace RBX
{
	template<> const char* Lua::Bridge<G3D::Color3, true>::className = "Color3";
	template<> const char* Lua::Bridge<G3D::Vector3, true>::className = "Vector3";
	template<> const char* Lua::Bridge<G3D::CoordinateFrame, true>::className = "CFrame";
	template<> const char* Lua::Bridge<BrickColor, true>::className = "BrickColor";

	template<> void Lua::Bridge<G3D::Color3, true>::on_newindex(G3D::Color3&, const char* name, lua_State*)
	{
		throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
	}

	template<> void Lua::Bridge<G3D::Vector3, true>::on_newindex(G3D::Vector3&, const char* name, lua_State*)
	{
		throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
	}

	template<> void Lua::Bridge<G3D::CoordinateFrame, true>::on_newindex(G3D::CoordinateFrame&, const char* name, lua_State*)
	{
		throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
	}

	template<> void Lua::Bridge<BrickColor, true>::on_newindex(BrickColor&, const char* name, lua_State*)
	{
		throw std::runtime_error(G3D::format("%s cannot be assigned to", name));
	}
}
