// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 RBX::Name::lookup(const char*) 00554290 (inactive): null -> getNullName() (call_once inlined: flag 00973a2c,
// init 00554160, cache 009739d0), else lookup(std::string(sName)) 00554180. Companion of NameNull.cpp (same getNullName body).
#include "util/Name.h"
#include <boost/thread/once.hpp>

static const RBX::Name* nullName;
static void initNullName() {
    nullName = &RBX::Name::declare("", 0);
}

namespace RBX {
// dedup: RBX::Name::getNullName defined in client_app_util_Name.cpp.obj





// dedup: RBX::Name::lookup defined in client_app_util_Name.cpp.obj





}
