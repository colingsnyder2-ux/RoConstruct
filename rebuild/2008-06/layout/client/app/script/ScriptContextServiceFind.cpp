// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "v8tree/Service.h"
#include "script/ScriptContext.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

extern template boost::shared_ptr<RBX::Instance>::~shared_ptr();

namespace RBX
{
	template ScriptContext* ServiceProvider::find<ScriptContext>() const; // 0042de90
}
