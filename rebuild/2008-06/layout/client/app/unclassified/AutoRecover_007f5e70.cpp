// =============================================================================
// AutoRecover_007f5e70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f5e70.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: Hopper.cpp defines a static SignalDesc for RunService with signature void(float);

namespace RBX
{
class RunService;
namespace Reflection
{
template<class C, class Sig>
class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    ~SignalDesc();
};
}
}

// INFERRED: the constructor is defined elsewhere, so only the template declaration is given.
// The destructor registered through atexit is the function at 0x7fefb0.

namespace RBX
{
namespace Reflection
{
template<> SignalDesc<RunService, void(float)>::SignalDesc(const char* name, const char* arg);
}
}

namespace RBX
{
static Reflection::SignalDesc<RunService, void(float)> desc_Selected("Selected", "mouse");
}
