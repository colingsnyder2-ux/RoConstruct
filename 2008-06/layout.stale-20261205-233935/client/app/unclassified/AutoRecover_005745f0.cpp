// =============================================================================
// AutoRecover_005745f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005745f0.cpp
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
// vtable thunk, `sub ecx,0x14 ; jmp TextDisplay::`vector deleting destructor'`.
// It exists because TextDisplay has a secondary base with a virtual destructor
// at offset 20. I reconstruct that layout so the compiler generates the thunk.
namespace RBX
{

// INFERRED: primary base: vptr + 16 bytes of data, so the next base sits at offset 20
struct TextDisplayPrimaryBase {
    int data[4];
    virtual void primaryVirtual() {}
};

// INFERRED: secondary base with a virtual destructor, at offset 20 in TextDisplay
struct TextDisplaySecondaryBase {
    virtual ~TextDisplaySecondaryBase() {}
};

class TextDisplay : public TextDisplayPrimaryBase, public TextDisplaySecondaryBase {
public:
    int member;
    TextDisplay();
    virtual ~TextDisplay();   // INFERRED: defined elsewhere in the original unit
};

// Defining the constructor makes the compiler emit the vtable, the vector
// deleting destructor, and the adjustor{20} thunk for the secondary base.
TextDisplay::TextDisplay() : member(0) {}

} // namespace RBX
