// =============================================================================
// AutoRecover_005745e0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005745e0.cpp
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

// INFERRED: no class header was available. The target is a compiler-generated
// INFERRED: the destructor body is defined elsewhere (declared only), so this

namespace RBX
{

// INFERRED: primary base, 16 bytes (vptr + 12 bytes of data)
struct TextDisplayPrimaryBase {
    int pad[3];
    virtual ~TextDisplayPrimaryBase() {}
};

// INFERRED: secondary base at offset 16 with a virtual destructor
struct TextDisplaySecondaryBase {
    virtual ~TextDisplaySecondaryBase() {}
};

class TextDisplay : public TextDisplayPrimaryBase, public TextDisplaySecondaryBase {
public:
    TextDisplay();
    virtual ~TextDisplay();
private:
    int data[4];
};

// Emits the vtable, the vector deleting destructor and its adjustor{16} thunk.
TextDisplay::TextDisplay()
{
}

} // namespace RBX
