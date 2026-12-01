// =============================================================================
// AutoRecover_007f6750.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007f6750.cpp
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

// INFERRED: the two 12-byte by-value arguments are member-function-pointer-like
// descriptors (code pointer, adjustor, 0). Their real types are unknown.
struct FnDesc {
    void* fn;
    int   adj;
    int   zero;
};

extern "C" int __fastcall fn_005da980(void* self, int unusedEdx,
                                      const char* name, const char* category,
                                      FnDesc a, FnDesc b, int flags);

// INFERRED: the code addresses stored in the descriptors (unknown accessor thunks)
extern "C" void fn_005dbf10(void);
extern "C" void fn_005d74c0(void);

namespace RBX
{

// INFERRED: property descriptor type; its constructor is the callee fn_005da980.
// The compiler-generated `dynamic initializer for 'propMaxHealth'' is the target.
struct PropMaxHealthT {
    char storage[64];
    PropMaxHealthT()
    {
        FnDesc getter = { (void*)&fn_005dbf10, (int)0xfffffeb4, 0 };
        FnDesc setter = { (void*)&fn_005d74c0, (int)0xfffffeb4, 0 };
        fn_005da980(this, 0, "MaxHealth", "Game", setter, getter, 5);
    }
    // INFERRED: non-trivial destructor defined elsewhere; the compiler-generated
    // atexit stub (0x7ff360) calls it.
    ~PropMaxHealthT();
};

PropMaxHealthT propMaxHealth;

}
