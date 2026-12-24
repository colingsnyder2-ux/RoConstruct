// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/thread/once.hpp>
#include "util/RunStateOwner.h"
#include "util/Object.inl"
#include "v8tree/Service.inl"

namespace RBX
{
	template RunService* ServiceProvider::create<RunService>() const;
}
