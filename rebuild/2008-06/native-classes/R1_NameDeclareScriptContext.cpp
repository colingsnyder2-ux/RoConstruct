// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R1 native: 0042ced0 Name::doDeclare<sScriptContext>() (101 B, function-local static + EH frame).
#include "LuaHtmlBinder2008/LuaHtmlBinder2008.h"
#include "script/ScriptContext.h"
#include "util/Name.h"
template const RBX::Name& RBX::Name::doDeclare<RBX::sScriptContext>();
