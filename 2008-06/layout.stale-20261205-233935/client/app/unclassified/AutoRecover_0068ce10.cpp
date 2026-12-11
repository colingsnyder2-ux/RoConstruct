// =============================================================================
// AutoRecover_0068ce10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068ce10.cpp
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
    // INFERRED: minimal stand-in for the real class; the destructor is imported from rgmain.
    class __declspec(dllimport) DefaultIntersectionSceneQuery {
    public:
        virtual ~DefaultIntersectionSceneQuery();
    };
}

// INFERRED: the compiler-generated deleting destructor cannot be written by name in C++,
// so it is emitted as an extern "C" __fastcall function (ecx = this, edx unused).
extern "C" void* __fastcall fn_0068ce10(Ogre::DefaultIntersectionSceneQuery* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::DefaultIntersectionSceneQuery::~DefaultIntersectionSceneQuery();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
