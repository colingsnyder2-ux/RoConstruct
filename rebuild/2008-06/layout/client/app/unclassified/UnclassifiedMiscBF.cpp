// =============================================================================
// AutoRecover_0069ff66.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069ff66.cpp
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

// INFERRED: no Ogre headers were shown, so minimal declarations stand in for them.
// The original is an import thunk: jmp [__imp_?getMetaData@SceneManagerFactory@Ogre@@UBEABUSceneManagerMetaData@2@XZ].
// INFERRED: the target ABI is reported as __cdecl, so the object pointer is taken as a
// normal stack argument and forwarded via a qualified (non-virtual) call through the
// dllimport, which compiles to mov ecx,[esp+4]; jmp [__imp_...].
namespace Ogre
{
    struct SceneManagerMetaData;

    class __declspec(dllimport) SceneManagerFactory {
    public:
        virtual const SceneManagerMetaData& getMetaData() const;
    };
}

extern "C" const Ogre::SceneManagerMetaData& __cdecl fn_0069ff66(const Ogre::SceneManagerFactory* self)
{
    return self->Ogre::SceneManagerFactory::getMetaData();
}
