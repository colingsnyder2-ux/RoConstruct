// =============================================================================
// StdVector_ConvexClipperVertex_ctor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/StdVector_ConvexClipperVertex_ctor.cpp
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

// INFERRED: this is the inlined std::vector<ConvexClipper<float>::Vertex> default
// constructor: build a temporary allocator, construct _Vector_val from it, then _Buy(0).

struct FakeAllocator {};

extern "C" void __fastcall fn_0054e310(FakeAllocator* self, int unusedEdx);
extern "C" void __fastcall fn_0054da40(void* self, int unusedEdx, FakeAllocator a);
extern "C" int __fastcall fn_005530e0(void* self, int unusedEdx, int a1);

extern "C" void* __fastcall fn_00540560(void* self, int unusedEdx)
{
    FakeAllocator alloc;
    fn_0054e310(&alloc, 0);
    fn_0054da40(self, 0, alloc);
    fn_005530e0(self, 0, 0);
    return self;
}
