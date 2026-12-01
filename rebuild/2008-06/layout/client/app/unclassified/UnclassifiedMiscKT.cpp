// =============================================================================
// MovableObject__AutoRecover_0069ffb4.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/MovableObject__AutoRecover_0069ffb4.cpp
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

// INFERRED: The target at 0x0069ffb4 is only an import thunk (jmp dword ptr [__imp_...]).
namespace Ogre
{

class MovableObjectFactory;

// INFERRED: helper standing in for the real import target; the layout is unknown.
struct MovableObjectImport {
    __declspec(dllimport) MovableObjectFactory* _getCreatorImp(void) const;
};

class MovableObject {
public:
    virtual ~MovableObject() {}
    virtual MovableObjectFactory* _getCreator(void) const;
};

MovableObjectFactory* MovableObject::_getCreator(void) const
{
    return reinterpret_cast<const MovableObjectImport*>(this)->_getCreatorImp();
}

} // namespace Ogre
