// =============================================================================
// Humanoid__AutoRecover_005d9db0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/humanoid/Humanoid__AutoRecover_005d9db0.cpp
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

// INFERRED: source/target RTTI types are unknown; polymorphic stand-ins are used
struct FnBase005d9db0 {
    virtual ~FnBase005d9db0();
};

struct FnDerived005d9db0 : public FnBase005d9db0 {
};

// INFERRED: owner object with a polymorphic pointer at +0x104
struct FnSelf005d9db0 {
    char pad[0x104];
    FnBase005d9db0* obj;
};

// INFERRED: 8-byte bound callback passed by value (matches boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives))).
struct Local_005d9db0_Bind {
    void (*fn)();
    int arg;
};

extern "C" int __fastcall fn_005d8540(void* self, Local_005d9db0_Bind cb);
extern "C" void fn_005d9d10();

extern "C" void __fastcall fn_005d9db0(FnSelf005d9db0* self, int unusedEdx, int arg)
{
    if (self) {
        FnDerived005d9db0* d = dynamic_cast<FnDerived005d9db0*>(self->obj);
        if (d) {
            Local_005d9db0_Bind cb = { &fn_005d9d10, arg };
            fn_005d8540(d, cb);
        }
    }
}
