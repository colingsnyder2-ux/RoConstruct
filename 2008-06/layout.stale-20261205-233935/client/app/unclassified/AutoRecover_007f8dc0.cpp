// =============================================================================
// AutoRecover_007f8dc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f8dc0.cpp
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

#include <new>
#include <stdlib.h>

namespace RBX
{
class RunService;
namespace Reflection
{
template<class T, class Signature>
class SignalDesc {
public:
    SignalDesc(const char*, const char*);
};
}
}

// INFERRED: Storage type follows the constructor at 0x0064e590.
extern "C" RBX::Reflection::SignalDesc<RBX::RunService, void(float)> g_0097d878;
extern "C" void __cdecl fn_00801380();

extern "C" void __cdecl fn_007f8dc0()
{
    new (&g_0097d878) RBX::Reflection::SignalDesc<RBX::RunService, void(float)>(
        "KeyDown", "Key");
    atexit(fn_00801380);
}
