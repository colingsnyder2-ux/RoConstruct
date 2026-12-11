// =============================================================================
// AutoRecover_007f5e70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f5e70.cpp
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

// INFERRED: Hopper.cpp defines a static SignalDesc for RunService with signature void(float);

namespace RBX
{
class RunService;
namespace Reflection
{
template<class C, class Sig>
class SignalDesc {
public:
    // INFERRED: sizeof(SignalDesc<>) is 0x34 (52 bytes, 4-aligned: the real reflection/signal.h class). The exe ctor constructs the real
    // descriptor into this object, so the stand-in must not be smaller (an empty class overflowed the neighbouring data).
    int storage[13];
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
