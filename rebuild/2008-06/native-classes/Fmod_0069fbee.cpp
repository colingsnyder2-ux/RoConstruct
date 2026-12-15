// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0069fbee: the original is an import thunk (jmp [IAT]) to fmodex.dll's System::set3DSettings; fmodex.def lacks
// that export, so forward to the C API (FMOD_System_Set3DSettings) resolved at run time.
#include <windows.h>
enum FMOD_RESULT { FMOD_OK = 0, FMOD_ERR_UNSUPPORTED = 38 };
namespace FMOD {
class System {
public:
    FMOD_RESULT __stdcall set3DSettings(float dopplerscale, float distancefactor, float rolloffscale);
};
FMOD_RESULT __stdcall System::set3DSettings(float d, float f, float r)
{
    typedef FMOD_RESULT (__stdcall *Fn)(void*, float, float, float);
    static Fn fn = (Fn)GetProcAddress(GetModuleHandleA("fmodex.dll"), "FMOD_System_Set3DSettings");
    return fn ? fn(this, d, f, r) : FMOD_ERR_UNSUPPORTED;
}
}
