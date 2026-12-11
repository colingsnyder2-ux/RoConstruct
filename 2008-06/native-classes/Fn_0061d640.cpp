// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 0061d640 Bridge<BrickColor,1>::on_index hand-written own unit; body from LuaBridge2008Atomic.cpp
#include "LuaBridge2008/LuaBridge2008.h"
#include "G3D/Quat.h"
#include "lua.h"
#include <float.h>
#include <limits>

using namespace RBX;
using namespace RBX::Lua;

template<>
int BrickColorBridge::on_index(const BrickColor& object, const char* name, lua_State* L)
{
    if (strcmp(name, "number") == 0)
    {
        lua_pushinteger(L, object.number);
        return 1;
    }

    if (strcmp(name, "Number") == 0)
    {
        lua_pushinteger(L, object.number);
        return 1;
    }

    if (strcmp(name, "Color") == 0)
    {
        Color3Bridge::pushNewObject(L, object.color3());
        return 1;
    }

    if (strcmp(name, "r") == 0)
    {
        lua_pushnumber(L, object.color3().r);
        return 1;
    }

    if (strcmp(name, "g") == 0)
    {
        lua_pushnumber(L, object.color3().g);
        return 1;
    }

    if (strcmp(name, "b") == 0)
    {
        lua_pushnumber(L, object.color3().b);
        return 1;
    }

    if (strcmp(name, "name") == 0)
    {
        lua_pushstring(L, object.name().c_str());
        return 1;
    }

    if (strcmp(name, "Name") == 0)
    {
        lua_pushstring(L, object.name().c_str());
        return 1;
    }

    throw std::runtime_error(G3D::format("%s is not a valid member", name));
}

