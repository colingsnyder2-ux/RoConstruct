// =============================================================================
// AutoRecover_00642340.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00642340.cpp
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

// INFERRED: no class header was available. The target is the MSVC-generated
// adjustor thunk (sub ecx,14h; jmp MenuSpacer::`vector deleting destructor').
// I model it with a primary base of 20 bytes and a second polymorphic base at
// offset 20, so the compiler emits the {20} thunk when the vtable is built.

namespace RBX
{

class PrimaryBase20 {
public:
    virtual ~PrimaryBase20() {}
private:
    char pad[16]; // vptr (4) + 16 = 20 bytes
};

class SecondaryBase {
public:
    virtual ~SecondaryBase() {}
};

class MenuSpacer : public PrimaryBase20, public SecondaryBase {
public:
    MenuSpacer();
    virtual ~MenuSpacer();
private:
    int dummy;
};

MenuSpacer::MenuSpacer() : dummy(0) {}

MenuSpacer::~MenuSpacer() {}

} // namespace RBX
