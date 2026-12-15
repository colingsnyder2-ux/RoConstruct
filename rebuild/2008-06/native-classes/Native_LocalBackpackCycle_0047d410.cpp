// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /DNATIVE_LOCAL_BACKPACK_PENDING
// 2008-06 LocalBackpack::cycleUp/cycleDown: empty bodies (target 0047d410 is a single `ret`; processAccelerators 00575890 calls it for ']' and '[').
#include "LocalBackpack2008/LocalBackpack2008.h"
#include "v8datamodel/Backpack.h"
#include "Network/Players.h"

namespace RBX {
void LocalBackpack::cycleUp() {}
void LocalBackpack::cycleDown() {}
}
