// =============================================================================
// AutoRecover_0068cb60.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068cb60.cpp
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

namespace Ogre
{
class __declspec(dllimport) DefaultAxisAlignedBoxSceneQuery {
public:
    // INFERRED: imported from rgmain.dll (call [0x804848]); virtual dtor
    virtual ~DefaultAxisAlignedBoxSceneQuery();
};
}

void __cdecl operator delete(void*);

// Hand-written equivalent of the compiler's vector deleting destructor:
// qualified (non-virtual) dtor call through the import, then optional delete.
extern "C" Ogre::DefaultAxisAlignedBoxSceneQuery* __fastcall fn_0068cb60(
    Ogre::DefaultAxisAlignedBoxSceneQuery* self, int unusedEdx, unsigned int flags)
{
    self->Ogre::DefaultAxisAlignedBoxSceneQuery::~DefaultAxisAlignedBoxSceneQuery();
    if (flags & 1)
        operator delete(self);
    return self;
}
