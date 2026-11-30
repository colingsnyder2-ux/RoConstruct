// =============================================================================
// MovableObject__AutoRecover_0069ffea.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/MovableObject__AutoRecover_0069ffea.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the original at 0x0069ffea is only an import thunk (jmp [IAT]) to

namespace Imp
{
struct MO {
    __declspec(dllimport) virtual bool isInScene(void) const;
};
}

#pragma comment(linker, "/alternatename:__imp_?isInScene@MO@Imp@@UBE_NXZ=__imp_?isInScene@MovableObject@Ogre@@UBE_NXZ")

namespace Ogre
{

class MovableObject {
public:
    virtual bool isInScene(void) const;
};

bool MovableObject::isInScene(void) const
{
    return reinterpret_cast<const Imp::MO*>(this)->Imp::MO::isInScene();
}

} // namespace Ogre
