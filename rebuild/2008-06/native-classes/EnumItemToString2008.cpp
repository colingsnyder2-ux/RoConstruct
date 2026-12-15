// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /DNATIVE_LUABRIDGE_PENDING
// Inactive 2008-06 native recovery: EnumItem bridge __tostring (005a85b0 typed body, 005a8b90 lua_CFunction thunk).
// Same body as AppUnit5A8_2008ScriptContext.cpp; kept separate so it can precede ScriptContextRecovery_005aefa0.obj
// in link order (first COMDAT wins) and replace the generic StringConverter-based inline instantiation.
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "G3D/format.h"
#include "lua.h"

using namespace RBX;
using namespace RBX::Lua;
using namespace RBX::Reflection;

namespace RBX { namespace Lua {
template<>
int Bridge<EnumDescriptorItemPtr, false>::on_tostring(const EnumDescriptorItemPtr& object, lua_State* L)
{
    std::string name = G3D::format("Enum.%s.%s", object->owner.name.c_str(), object->name.c_str());
    lua_pushstring(L, name.c_str());
    return 1;
}

template int Bridge<EnumDescriptorItemPtr, false>::on_tostring(lua_State*);
}}
