// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include "util/Name.h" // INFERRED: header path for RBX::Name, not verified

extern "C" void fn_00401a00(); // tail-call target at 0x401a00, no args

namespace RBX {
extern char* sRunService;

// INFERRED: the body is a single tail jump to 0x401a00 (probably Name::doDeclare with the sRunService name)
template<> void Name::callDoDeclare<&sRunService>()
{
    fn_00401a00();
}
}
