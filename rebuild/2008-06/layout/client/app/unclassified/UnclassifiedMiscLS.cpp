// =============================================================================
// AutoRecover_0069ffc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069ffc0.cpp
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

// INFERRED: the target is a linker import thunk (jmp [0x8044d8]) into rgmain.dll's Ogre.
namespace Ogre
{
class SceneManager;
class MovableObject {
public:
    virtual SceneManager* _getManager() const;
};
}

// INFERRED: one-arg __fastcall puts this in ecx only (edx untouched), so the tail call is a bare jmp.
extern "C" __declspec(dllimport) Ogre::SceneManager* __fastcall
    fn_0069ffc0(const Ogre::MovableObject* self);

Ogre::SceneManager* Ogre::MovableObject::_getManager() const
{
    return fn_0069ffc0(this);
}
