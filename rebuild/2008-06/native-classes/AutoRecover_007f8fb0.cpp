// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <string>
#include <new>
#include <stdlib.h>

// INFERRED: global std::string at 0x97da68 literal fixed from the exe initializer; storage defined elsewhere
extern std::string g_0097dad4;

// INFERRED: atexit destructor stub for g_0097dad4 at 0x801470
// std::string dtor is the MSVCP90 import (/MD): explicit destructor call -> tail jmp [__imp_??1basic_string].
// 00801450 = mov ecx,g_0097dad4 ; jmp [0x802468]
extern "C" void __cdecl fn_00801450(void) { g_0097dad4.~basic_string(); }

extern "C" void __cdecl fn_007f8fb0(void)
{
    new (&g_0097dad4) std::string("c01adorn");
    atexit(fn_00801450);
}
