// =============================================================================
// AutoRecover_00801090.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00801090.cpp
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

// INFERRED: no headers were supplied. These are minimal local stand-ins whose layout comes from the disassembly.
// INFERRED: operator delete is declared throw() so no EH frame is built (the target has none).
void __cdecl operator delete(void*) throw();

namespace RBX
{
class TextureId {};

namespace Reflection
{
class Descriptor {
public:
    Descriptor() : pad0(0), pad1(0), pad2(0), pad3(0), pad4(0) {}
    virtual ~Descriptor() {}
    virtual void anchor() {}
    int pad0, pad1, pad2, pad3, pad4; // INFERRED: fills offsets 4..0x17
};

template <class T, int B>
class BoundProp : public Descriptor {
public:
    BoundProp() : owned(new char[4]) {}
    ~BoundProp() { delete owned; } // INFERRED: member at +0x18 freed with operator delete
    char* owned;
};
} // namespace Reflection

class Sky {
public:
    static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
};

Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
} // namespace RBX
