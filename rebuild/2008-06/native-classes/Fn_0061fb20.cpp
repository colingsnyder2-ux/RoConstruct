// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 0061fb20 pushArgs hand-written (unit-local static from LuaBridge2008Signal.cpp) (static in the unit; non-static here only so the symbol is emitted standalone; link-note for owner)
// PARKED: exact only via a non-original keep variable / linkage change / header-call swap (not 1:1, owner audit 12-06). Needs the original referrer (address-taking unit) instead.
#include "LuaBridge2008/LuaSignalBridge2008.h"
#include "G3D/format.h"
#include "util/standardout.h"

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;
size_t pushArgs(lua_State* L, const Arguments& arguments)
{
    Arguments::const_iterator iter = arguments.begin();
    Arguments::const_iterator end = arguments.end();

    for (; iter != end; iter++)
    {
        const type_info& argType = iter->type();

        if (argType == typeid(std::string))
        {
            lua_pushstring(L, boost::any_cast<std::string>(*iter).c_str());
        }
        else if (argType == typeid(int))
        {
            lua_pushinteger(L, boost::any_cast<int>(*iter));
        }
        else if (argType == typeid(size_t))
        {
            lua_pushinteger(L, boost::any_cast<size_t>(*iter));
        }
        else if (argType == typeid(float))
        {
            lua_pushnumber(L, boost::any_cast<float>(*iter));
        }
        else if (argType == typeid(double))
        {
            lua_pushnumber(L, boost::any_cast<double>(*iter));
        }
        else if (argType == typeid(bool))
        {
            lua_pushboolean(L,boost::any_cast<bool>(*iter));
        }
        else if (argType == typeid(boost::shared_ptr<Instance>))
        {
            ObjectBridge::push(L, boost::any_cast<boost::shared_ptr<Instance>>(*iter));
        }
        else if (argType == typeid(const Reflection::PropertyDescriptor*))
        {
            lua_pushstring(L, boost::any_cast<const Reflection::PropertyDescriptor*>(*iter)->name.c_str());
        }
        else if (argType == typeid(const char*))
        {
            lua_pushstring(L, boost::any_cast<const char*>(*iter));
        }
        else
        {
            // 2008: the unknown argument type's name is taken (unused) and nil is pushed in its place
            // (lua_pushnil 006121e0 at 0061fe48).
            argType.name();
            lua_pushnil(L);
        }
    }

    return arguments.size();
}

