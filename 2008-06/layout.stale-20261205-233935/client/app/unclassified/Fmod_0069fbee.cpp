// =============================================================================
// Fmod_0069fbee.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Fmod_0069fbee.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>
enum FMOD_RESULT { FMOD_OK = 0, FMOD_ERR_UNSUPPORTED = 38 };
namespace FMOD
{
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
