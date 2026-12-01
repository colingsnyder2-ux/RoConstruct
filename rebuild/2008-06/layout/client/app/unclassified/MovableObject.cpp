// =============================================================================
// MovableObject__AutoRecover_0069ff6c.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/MovableObject__AutoRecover_0069ff6c.cpp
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

// INFERRED: 0x0069ff6c is only a linker import thunk (jmp dword ptr [IAT]) that

namespace Ogre
{

// INFERRED: stand-in for the imported export; same this-call signature (ecx only).
struct MovableObjectImport {
    __declspec(dllimport) bool getCastShadowsImp(void) const;
};

class MovableObject {
public:
    virtual bool getCastShadows(void) const;
};

bool MovableObject::getCastShadows(void) const
{
    return reinterpret_cast<const MovableObjectImport*>(this)->getCastShadowsImp();
}

} // namespace Ogre
