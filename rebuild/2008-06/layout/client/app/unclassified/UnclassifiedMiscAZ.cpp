// =============================================================================
// AutoRecover_006850a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_006850a0.cpp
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

// INFERRED: no Ogre header path is known to exist in the native-headers tree,
namespace Ogre
{
    class MaterialPtr {
    public:
        __declspec(dllimport) MaterialPtr& operator=(const MaterialPtr& r);
    };
}

// INFERRED: the original adds 0x48 to the incoming object pointer and
// tail-jumps into Ogre::MaterialPtr::operator=. Because it is a tail jump, the
// function has no ret of its own, so the ABI is classified as __cdecl. The
// enclosing object type is unknown, so it is taken as an opaque byte pointer.
extern "C" Ogre::MaterialPtr& __cdecl fn_006850a0(char* self, const Ogre::MaterialPtr& other)
{
    // INFERRED: the member at offset 0x48 is an Ogre::MaterialPtr.
    Ogre::MaterialPtr* dst = reinterpret_cast<Ogre::MaterialPtr*>(self + 0x48);
    return *dst = other;
}
