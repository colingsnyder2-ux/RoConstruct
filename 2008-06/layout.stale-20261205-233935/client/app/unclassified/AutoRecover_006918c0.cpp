// =============================================================================
// AutoRecover_006918c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006918c0.cpp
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

// INFERRED: no native Rectangle2D header; the class is declared locally with only its virtual destructor.
namespace Ogre
{
class __declspec(dllimport) Rectangle2D {
public:
    virtual ~Rectangle2D();
};
}

extern "C" void* __fastcall fn_006918c0(Ogre::Rectangle2D* self, int unusedEdx, unsigned int flags)
{
    // Qualified call is non-virtual: direct call through the rgmain import.
    self->Ogre::Rectangle2D::~Rectangle2D();
    if (flags & 1)
        operator delete(self);
    return self;
}
