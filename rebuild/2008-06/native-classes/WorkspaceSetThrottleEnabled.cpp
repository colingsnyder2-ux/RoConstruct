// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Workspace::setThrottleEnabled (Lua "SetPhysicsThrottleEnabled", BoundFuncDesc 005a4860): the 2008 body is empty. The exe
// binds the shared empty `ret 4` stub 0070bdf0 (ICF with CRobloxWnd::setActive), so this body is byte-identical to it.
#include "v8datamodel/Workspace.h"

namespace RBX {
void __declspec(noinline) Workspace::setThrottleEnabled(bool)
{
}
}
