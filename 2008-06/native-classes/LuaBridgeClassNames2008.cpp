// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Lua Bridge<T>::className constant-initialised statics the layout/native bridges read (data, values read from the exe):
// Bridge<shared_ptr<ThreadRef::Node>, true> 00949730 -> "shared_ptr<ThreadRef::Node>" (0x8321e0),
// Bridge<shared_ptr<DescribedBase>, false> 0095af74 -> "Object" (0x821634; LuaObjectBridgeToString.cpp reads it).
#include "LuaBridge2008/LuaBridge2008.h"
#include "script/ThreadRef.h"
#include "reflection/signal.h"
#include <boost/signals/connection.hpp>

namespace RBX { namespace Lua {
template<> const char* Bridge<boost::shared_ptr<ThreadRef::Node>, true>::className = "shared_ptr<ThreadRef::Node>";
template<> const char* Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::className = "Object";
// 0095b1e4 / 0095b1e8 (the Lua signal bridge strings): "RBXScriptSignal" 00844620, "RBXScriptConnection" 0084460c.
template<> const char* Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::className = "RBXScriptSignal";
template<> const char* Bridge<boost::signals::connection, true>::className = "RBXScriptConnection";
}}
