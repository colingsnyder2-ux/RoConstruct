// =============================================================================
// RbxSceneManager__AutoRecover_004952f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxSceneManager__AutoRecover_004952f0.cpp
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

#include <set>

extern "C" int fn_00492110(int a1);
extern "C" int __fastcall fn_004950a0(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_0048d7a0(void* self, int unusedEdx);

// INFERRED: 0x24-byte scratch object handed to fn_00492110.
struct Fn4952f0Buf {
    unsigned char bytes[0x24];
};

// INFERRED: the real code reads its inputs from the caller's stack frame
// (the declared ABI has no stack arguments). That cannot be expressed in
// C++, so the inputs are modelled as members of the object passed in ecx.
struct Fn4952f0Self {
    std::set<unsigned char> keys; // INFERRED
    int a;                        // INFERRED
    int b;                        // INFERRED
};

extern "C" int __fastcall fn_004952f0(Fn4952f0Self* self, int unusedEdx)
{
    Fn4952f0Buf buf;
    int r;
    {
        // copy of the set is made (std::_Tree copy ctor) and handed on
        std::set<unsigned char> copy(self->keys);
        fn_00492110((int)&buf);
        r = fn_004950a0((void*)&buf, 0, self->a, self->b);
    }
    fn_0048d7a0((void*)&buf, 0);
    return r;
}
