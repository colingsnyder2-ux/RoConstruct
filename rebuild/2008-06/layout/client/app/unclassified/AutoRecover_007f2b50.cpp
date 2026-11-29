// =============================================================================
// AutoRecover_007f2b50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f2b50.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdlib.h>

namespace RBX
{
class RunService;
namespace Reflection
{
template<class C, class Sig> class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    char data[0x40];
};
}
}

typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> DescendantAddedDesc;

// INFERRED: global signal descriptor at 0x973e40, constructed by static initializer
extern DescendantAddedDesc g_00973e40;

extern "C" void fn_007fca80();

// INFERRED: the original is the static-initializer for a global with a constructor
// and an atexit-registered destructor; the callee is declared as a plain function.
extern "C" void fn_007f2b50()
{
    // INFERRED: call the constructor directly on the global, no EH frame needed
    DescendantAddedDesc* p = &g_00973e40;
    p->DescendantAddedDesc::SignalDesc("DescendantAdded", "descendant");
    atexit(fn_007fca80);
}
