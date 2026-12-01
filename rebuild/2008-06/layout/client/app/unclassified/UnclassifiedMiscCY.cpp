// =============================================================================
// AutoRecover_007f6390.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6390.cpp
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

// INFERRED: the two 12-byte by-value arguments are accessor descriptors
// (member-function-pointer-like: code ptr, this-adjust, 0).
struct FnDesc {
    int fn;
    int adj;
    int extra;
};

// INFERRED: unknown accessor functions referenced by the descriptors.
extern "C" void fn_005dc540(void);
extern "C" void fn_005d8d10(void);

extern "C" int __fastcall fn_005da4e0(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      FnDesc a, FnDesc b, int flag);

namespace RBX
{

// INFERRED: property descriptor object; its constructor forwards to fn_005da4e0.
// The non-trivial destructor makes the compiler register an atexit stub.
struct PropDescriptor {
    char data[1];

    PropDescriptor(const char* name, const char* category)
    {
        FnDesc a = { (int)&fn_005d8d10, (int)0xfffffeb4, 0 };
        FnDesc b = { (int)&fn_005dc540, (int)0xfffffeb4, 0 };
        fn_005da4e0(this, 0, name, category, a, b, 1);
    }
    ~PropDescriptor() {}
};

static PropDescriptor propRightLeg("RightLeg", "Data");

}
