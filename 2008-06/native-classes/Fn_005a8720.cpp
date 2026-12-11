// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 005a8720 hand-written: RBX::getVersion (root referrer recovery for openState 005aefa0)
// roc-sym: ?getVersion@RBX@@YAHPAUlua_State@@@Z
#include "script/ScriptContext.h"
#include "Network/API.h"

namespace RBX
{
	// 005a8720
	int getVersion(lua_State* L)
	{
		lua_pushstring(L, Network::API::version.c_str());
		return 1;
	}
}
