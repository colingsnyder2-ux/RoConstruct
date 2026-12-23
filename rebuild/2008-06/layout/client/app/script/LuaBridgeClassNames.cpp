// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LuaBridge2008/LuaBridge2008.h"
#include "script/ThreadRef.h"
#include "reflection/signal.h"
#include <boost/signals/connection.hpp>

namespace RBX
{
	namespace Lua
	{
		template<>
		const char* Bridge<boost::shared_ptr<ThreadRef::Node>, true>::className = "shared_ptr<ThreadRef::Node>";
		template<>
		const char* Bridge<boost::shared_ptr<Reflection::DescribedBase>, false>::className = "Object";
		template<>
		const char* Bridge<boost::shared_ptr<Reflection::SignalInstance>, false>::className = "RBXScriptSignal";
		template<>
		const char* Bridge<boost::signals::connection, true>::className = "RBXScriptConnection";
	}
}
