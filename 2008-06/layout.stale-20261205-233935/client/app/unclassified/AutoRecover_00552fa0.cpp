// =============================================================================
// AutoRecover_00552fa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00552fa0.cpp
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

// INFERRED: no class header was provided, so Vector3 is declared locally.
// The declaration is out-of-line so the call binds to ??0Vector3@G3D@@QAE@XZ.
namespace G3D
{
class Vector3 {
public:
    float x, y, z;
    Vector3();
};
}

// INFERRED: the owning class is unknown. It holds a Vector3 at offset 0 and a
// sub-object at offset 0xc, whose initializer is fn_00540560.
struct Obj552fa0 {
    G3D::Vector3 v;      // offset 0
    char sub[1];         // offset 0xc (INFERRED: opaque member)
};

extern "C" int __fastcall fn_00540560(void* self, int unusedEdx);

extern "C" Obj552fa0* __fastcall fn_00552fa0(Obj552fa0* self, int unusedEdx)
{
    new (&self->v) G3D::Vector3();
    fn_00540560(reinterpret_cast<char*>(self) + 0xc, 0);
    return self;
}
