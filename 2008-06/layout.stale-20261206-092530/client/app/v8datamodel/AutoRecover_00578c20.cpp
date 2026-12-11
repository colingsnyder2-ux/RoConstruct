// =============================================================================
// AutoRecover_00578c20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00578c20.cpp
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

// INFERRED: no class header available; callees declared by address. Target is a
// __thiscall member with one stack arg, written as __fastcall(self, edx, arg) -> ret 4.

struct ArrayAndFlags {
    unsigned char array[0xc];   // G3D::Array<Vector4>
    unsigned char flagA;        // +0xc
    unsigned char flagB;        // +0xd
};

extern "C" int   fn_00574fe0(void* self);                                           // cdecl, returns mode 0..4
extern "C" ArrayAndFlags* fn_00577690();                                            // cdecl, no args
extern "C" void  __fastcall fn_00576f90(void* dst, int unusedEdx, const void* src); // G3D::Array<Vector4>::operator=
extern "C" void* __fastcall fn_004125d0(void* self, int unusedEdx);                 // ServiceProvider::find<Players>
extern "C" void  __fastcall fn_004995d0(void* players, int unusedEdx, ArrayAndFlags* arg);
extern "C" void* fn_0049ac80(void* instance);                                       // Players::findLocalPlayer (static, cdecl)
extern "C" void  __fastcall fn_004930d0(void* player, int unusedEdx, ArrayAndFlags* arg);

extern "C" void __fastcall fn_00578c20(void* self, int unusedEdx, ArrayAndFlags* arg)
{
    switch (fn_00574fe0(self)) {
    case 0:
        if (self) {
            void* players = fn_004125d0(self, 0);
            if (players)
                fn_004995d0(players, 0, arg);
        }
        break;
    case 1:
    case 2: {
        void* player = fn_0049ac80(self);
        if (player)
            fn_004930d0(player, 0, arg);
        break;
    }
    case 3:
    case 4: {
        ArrayAndFlags* src = fn_00577690();
        fn_00576f90(arg, 0, src);
        arg->flagA = src->flagA;
        arg->flagB = src->flagB;
        break;
    }
    }
}
