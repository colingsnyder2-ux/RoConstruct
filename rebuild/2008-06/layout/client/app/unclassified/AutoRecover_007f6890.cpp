// =============================================================================
// AutoRecover_007f6890.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6890.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: minimal local declarations; the real headers are not shown, so the types are reproduced here.
#include <stdlib.h>

namespace RBX
{
class Humanoid;
namespace Reflection
{
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    ~SignalDesc();
};
}
class Humanoid {
public:
    static Reflection::SignalDesc<Humanoid, void(float)> event_Climbing;
};
}

// INFERRED: the original constructor is SignalDesc<RunService,...>; the matching address 0x5dac60 is shared.
// The definition below constructs the static with the two string arguments.
RBX::Reflection::SignalDesc<RBX::Humanoid, void(float)> RBX::Humanoid::event_Climbing("Climbing", "speed");
