// =============================================================================
// AutoRecover_007ffc70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007ffc70.cpp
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

// INFERRED: local stand-in types; real headers unavailable. Layout from disasm:
namespace RBX
{
class TextureId {};

namespace Reflection
{
class PropDescriptorBase {
    char pad[24]; // INFERRED: base members up to +0x1c
public:
    PropDescriptorBase() {}
    virtual ~PropDescriptorBase() {}
};

// INFERRED: owning pointer member (string-like) whose dtor does `if (p) delete p`
struct OwnedPtr {
    char* p;
    OwnedPtr() : p(0) {}
    ~OwnedPtr() { if (p) delete p; }
};

template <class T, int B>
class BoundProp : public PropDescriptorBase {
    OwnedPtr owned; // INFERRED: heap pointer at +0x1c
public:
    BoundProp() {}
};
} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
} // namespace RBX
