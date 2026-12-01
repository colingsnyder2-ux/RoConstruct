// =============================================================================
// AutoRecover_004e5b40.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004e5b40.cpp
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

// INFERRED: G3D::_WeakPtr is an empty polymorphic base (only a vptr) with an
// inline virtual destructor. The original is the compiler-generated
// deleting destructor: it sets the vptr, calls operator delete(this) when
// bit 0 of the flag is set, and returns this. There is no array loop, so only
// bit 0 is tested.
namespace G3D
{
class _WeakPtr {
public:
    virtual ~_WeakPtr() {}
};
}

// INFERRED: a compiler-generated ??_E cannot be written directly, so the same
// body is spelled out by hand. Calling the destructor explicitly inlines the
// vptr store.
extern "C" void* __fastcall fn_004e5b40(G3D::_WeakPtr* self, int unusedEdx, unsigned int flags)
{
    self->G3D::_WeakPtr::~_WeakPtr();
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}
