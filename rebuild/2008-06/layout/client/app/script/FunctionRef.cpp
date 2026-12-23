// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "script/ThreadRef.h"

namespace RBX
{
	namespace Lua
	{
		inline FunctionRef::FunctionRef()
			: ThreadRef()
		{
			functionId = 0;
		}
	}
}
