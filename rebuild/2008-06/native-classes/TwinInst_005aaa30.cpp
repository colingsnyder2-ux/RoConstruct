// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL
// 005aaa30: explicit instantiation of the class the body at 005aaa30 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "lua/LuaBridge.h"
#include "script/ThreadRef.h"
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Lua::ThreadRef::Node>, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
// INFERRED: the exe only has Bridge<shared_ptr<Node>, true> (593be0 on_index, 005aaa30/005ab6c0 registerClass); instantiating SharedPtrBridge<Node> would add the non-existent Bridge<..., false> base members, so it is omitted.
