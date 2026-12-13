// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 005e0690 = RBX::Name::declare<sLighting>() (call_once 00557330 on callDoDeclare<sLighting> 004ac310 then the static).
#include <boost/thread/once.hpp>
#include "util/Name.h"
namespace RBX { extern char sLighting[]; }
template const RBX::Name& RBX::Name::declare<RBX::sLighting>();
