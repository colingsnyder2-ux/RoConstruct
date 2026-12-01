// =============================================================================
// AutoRecover_00540440.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540440.cpp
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

// INFERRED: no class headers were provided, so the object is treated as an opaque
// pointer. It is a deleting-less destructor body for a class deriving from
// G3D::ReferenceCountedObject (primary base at +0) and RBX::IRenderable (at +0xc).
// INFERRED: fn_005405d0 is called with no stack args, unlike the 6-arg declaration
// given; the disassembly pushes nothing before the call.
extern "C" void __fastcall fn_005405d0(void* self, int unusedEdx);
// RBX::IRenderable::~IRenderable
extern "C" void __fastcall fn_0047d410(void* self, int unusedEdx);
// G3D::ReferenceCountedObject::~ReferenceCountedObject
extern "C" void __fastcall fn_007accf0(void* self, int unusedEdx);

extern "C" void __fastcall fn_00540440(void* self, int unusedEdx)
{
    // INFERRED: the SEH/unwind state machine (1 -> 0 -> -1) from the original
    // is produced by the compiler from the nested destructor sequence; the
    // /EHsc frame itself is not reproduced explicitly here.
    char* p = static_cast<char*>(self);
    fn_005405d0(p + 0xc, 0);
    fn_0047d410(p + 0xc, 0);
    fn_007accf0(self, 0);
}
