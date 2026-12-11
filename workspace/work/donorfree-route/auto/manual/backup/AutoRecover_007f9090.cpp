// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <stdlib.h>
#include <new>
#include <string>

// INFERRED: global std::string object being dynamically initialized (0x0097daa0)
extern "C" std::string g_0097daa0;

// INFERRED: string literal used as the initializer (0x0084daf8); contents unknown
extern "C" const char g_0084daf8[];

// INFERRED: compiler-generated atexit destructor stub for g_0097daa0
extern "C" void __cdecl fn_008014c0(void);

// INFERRED: dynamic initializer for a file-scope std::string global
extern "C" void __cdecl fn_007f9090(void)
{
    // Calls MSVCP90 basic_string<char>::basic_string(const char*) via import thunk
    new (&g_0097daa0) std::string(g_0084daf8);
    atexit(fn_008014c0);
}
