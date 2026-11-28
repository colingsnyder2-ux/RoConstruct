// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <new>

// INFERRED: global std::string initialized to "shadetex" at 0x97f3b4
extern "C" std::string g_0097f3b4;
// INFERRED: atexit destructor stub for g_0097f3b4
extern "C" void __cdecl fn_00801980(void);

extern "C" void fn_007f9f80()
{
    new (&g_0097f3b4) std::string("shadetex");
    atexit(fn_00801980);
}
