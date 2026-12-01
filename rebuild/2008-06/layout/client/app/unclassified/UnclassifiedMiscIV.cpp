// =============================================================================
// AutoRecover_00540390.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540390.cpp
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

// INFERRED: no class header was provided. The object is a G3D::ReferenceCountedObject
// subclass with a DataStructures::RangeNode<unsigned int> member at +0xC.
// The base and member constructors are called through fn_ externs.

struct Fn00540390Object;

extern "C" void __fastcall fn_00472990(void* self, int unusedEdx); // G3D::ReferenceCountedObject::ReferenceCountedObject
extern "C" void __fastcall fn_007188c0(void* self, int unusedEdx); // DataStructures::RangeNode<unsigned int>::RangeNode
extern "C" int __fastcall fn_00540560(void* self, int unusedEdx);

// INFERRED: vtable of the derived class (unknown symbol), declared as an unknown global.
extern "C" void* g_0082cef0[];

extern "C" Fn00540390Object* __fastcall fn_00540390(Fn00540390Object* self, int unusedEdx)
{
    char* p = reinterpret_cast<char*>(self);
    fn_00472990(p, 0);
    fn_007188c0(p + 0xc, 0);
    *reinterpret_cast<void***>(p) = g_0082cef0;
    fn_00540560(p + 0xc, 0);
    return self;
}
