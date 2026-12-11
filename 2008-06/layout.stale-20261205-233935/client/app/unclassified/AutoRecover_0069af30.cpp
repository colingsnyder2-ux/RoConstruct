// =============================================================================
// AutoRecover_0069af30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069af30.cpp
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

namespace Ogre
{
// INFERRED: no class header was provided, so this is a minimal local declaration.
// The destructor is imported from rgmain, matching the `call dword ptr [0x80499c]` in the disassembly.
class __declspec(dllimport) InstancedGeometry {
public:
    virtual ~InstancedGeometry();
};
}

// INFERRED: the compiler-generated deleting destructor cannot be written directly,
// so it is emulated as a C-linkage function following the fn_<addr> convention.
// Only bit 0 of the flags is tested, so this is the scalar-delete path.
extern "C" void* __fastcall fn_0069af30(Ogre::InstancedGeometry* self, int unusedEdx, unsigned int flags)
{
    // Qualified call so the destructor is invoked non-virtually, as the disassembly does.
    self->Ogre::InstancedGeometry::~InstancedGeometry();
    if (flags & 1) {
        ::operator delete(static_cast<void*>(self));
    }
    return self;
}
