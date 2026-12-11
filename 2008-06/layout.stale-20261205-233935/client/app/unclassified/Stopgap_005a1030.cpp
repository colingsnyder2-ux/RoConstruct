// =============================================================================
// Stopgap_005a1030.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap_005a1030.cpp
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

// INFERRED: Owner must be non-POD (sret in the target, which returns the sret pointer in eax); ~Owner is left undefined.
struct Vec { float x, y, z; };
struct Owner {
    void* p;
    Owner(void* q) : p(q) {}
    ~Owner();  // INFERRED: owning pointer wrapper; never called here
};
struct ToolImpl {  // INFERRED: 0x28 bytes, Vec at +8 and +0x18
    virtual ~ToolImpl() {}
    int unk4;
    Vec a;
    int unk14;
    Vec b;
    int unk24;
    ToolImpl(const Vec& va, const Vec& vb) : a(va), b(vb) {}
};

Owner __cdecl createImpl(Vec a, Vec b) {
    return Owner(new ToolImpl(a, b));
}
