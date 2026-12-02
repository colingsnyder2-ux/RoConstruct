// =============================================================================
// AutoRecover_004dd340.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004dd340.cpp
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

#include <new>

// INFERRED: no class header was available, so Level is declared minimally here.
// INFERRED: fn_005489b0 is entered with the object in ecx and no stack argument, so
// it is declared __fastcall (object first, dummy edx) instead of cdecl; it is the dtor body.
// INFERRED: the deleting destructor is compiler-generated; an out-of-line constructor
// forces emission of the vtable (and thus the deleting destructor) without adding
// global initializer / atexit code.

namespace RBX
{
namespace RenderBase
{

struct Mesh {
    struct Level;
};

}
}

extern "C" void __fastcall fn_005489b0(RBX::RenderBase::Mesh::Level* self);

namespace RBX
{
namespace RenderBase
{

struct Mesh::Level {
    Level();
    virtual ~Level()
    {
        fn_005489b0(this);
    }
};

// INFERRED: constructor defined here only to force vtable / deleting dtor emission.
Mesh::Level::Level() {}

}
}
