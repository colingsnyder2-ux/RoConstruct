// =============================================================================
// AutoRecover_0067c4b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0067c4b0.cpp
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

// INFERRED: the Ogre headers pulled in by OgreRbx/VisualEngine2008.h are not on
// INFERRED: the target is the compiler-generated scalar deleting destructor of

extern "C" void __fastcall fn_0067a130(void* self, int unusedEdx);

extern "C" void* __fastcall fn_0067c4b0(void* self, int unusedEdx, unsigned int flags)
{
    fn_0067a130(self, unusedEdx);
    if (flags & 1)
    {
        ::operator delete(self);
    }
    return self;
}
