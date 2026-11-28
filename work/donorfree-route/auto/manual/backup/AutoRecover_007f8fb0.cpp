// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <new>
#include <stdlib.h>

// INFERRED: global std::string at 0x97dad4 (dynamically initialized to "c01adorn")
extern "C" std::string g_0097dad4;

// INFERRED: atexit destructor stub at 0x801450 (destroys g_0097dad4)
extern "C" void __cdecl fn_00801450(void);

extern "C" void __cdecl fn_007f8fb0(void)
{
    new (&g_0097dad4) std::string("c01adorn");
    atexit(fn_00801450);
}
