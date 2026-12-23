// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#include "script/ThreadRef.h"

namespace RBX
{
	namespace Lua
	{
		inline FunctionRef::FunctionRef() : ThreadRef()
		{
			functionId = 0;
		}
	}
}
