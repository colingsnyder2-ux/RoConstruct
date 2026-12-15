// STOPGAP: storage for exe global objects whose constructors/destructors already exist as dynamic initializers
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// The initializers (AutoRecover_007f8fb0/8ff0/9090/9f80 strings, 007f26a0 CoordinateFrame; VARs are zero-initialised = default ctor)
// construct these in place and register their own atexit destructors. A real global here would construct and destroy them a second
// time (double free at exit), so this TU defines RAW zeroed storage (.bss) and aliases the mangled global names to it.
#include <string>
#include <G3D/CoordinateFrame.h>
#include <G3D/VAR.h>

extern "C" { char raw_g_0097dad4[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097dad4@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097dad4")
extern "C" { char raw_g_0097da68[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097da68@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097da68")
extern "C" { char raw_g_0097daa0[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097daa0@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097daa0")
extern "C" { char raw_g_0097f3b4[sizeof(std::string)]; }
#pragma comment(linker, "/alternatename:?g_0097f3b4@@3V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@A=_raw_g_0097f3b4")
extern "C" { char raw_g_0097386c[sizeof(G3D::CoordinateFrame)]; }
#pragma comment(linker, "/alternatename:?g_0097386c@@3VCoordinateFrame@G3D@@A=_raw_g_0097386c")
extern "C" { char raw_g_973908[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973908@@3VVAR@G3D@@A=_raw_g_973908")
extern "C" { char raw_g_973960[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973960@@3VVAR@G3D@@A=_raw_g_973960")
extern "C" { char raw_g_973940[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_973940@@3VVAR@G3D@@A=_raw_g_973940")
extern "C" { char raw_g_9738d0[sizeof(G3D::VAR)]; }
#pragma comment(linker, "/alternatename:?g_9738d0@@3VVAR@G3D@@A=_raw_g_9738d0")
