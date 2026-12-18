// 005aa860: explicit instantiation of the class the body at 005aa860 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <G3D/Color3.h>
#include "lua/LuaBridge.h"
#include <g3d/color3.h>
#include "reflection/reflection.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"

template class RBX::Lua::Bridge<G3D::Color3, true>;
template bool RBX::Lua::Bridge<G3D::Color3, true>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005aade0: explicit instantiation of the class the body at 005aade0 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include "reflection/Metadata.h"
#include "reflection/signal.h"

template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005ab790: explicit instantiation of the class the body at 005ab790 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::DescribedBase>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::DescribedBase>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);

// 005ab840: explicit instantiation of the class the body at 005ab840 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>;
template bool RBX::Lua::Bridge<boost::shared_ptr<RBX::Reflection::SignalInstance>, false>::getValue<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
template class RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>;
template bool RBX::Lua::SharedPtrBridge<RBX::Reflection::SignalInstance>::getPtr<RBX::Reflection::Value>(lua_State*, size_t, RBX::Reflection::Value&);
