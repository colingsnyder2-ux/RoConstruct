// =============================================================================
// AutoRecover_007f6910.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6910.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
template<class C, class S>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    char pad[64]; // INFERRED: size unknown
};
}
}

typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> StrafingDesc;

// INFERRED: global signal descriptor at 0x97a348
extern StrafingDesc g_0097a348;

// INFERRED: atexit destructor thunk for g_0097a348 at 0x7ff500
extern "C" void __cdecl fn_007ff500(void);

extern "C" void __cdecl fn_007f6910(void)
{
    new (&g_0097a348) StrafingDesc("Strafing", "active");
    atexit(fn_007ff500);
}
