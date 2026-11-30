// =============================================================================
// AutoRecover_0069ffba.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069ffba.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the target is only an import thunk (jmp [__imp_...]) into rgmain's

namespace Ogre
{

class SceneManager;

struct NotifyManagerImport
{
    __declspec(dllimport) void notifyManagerImpl(SceneManager* man);
};

class MovableObject
{
public:
    virtual void _notifyManager(SceneManager* man);

protected:
    SceneManager* mManager;
};

void MovableObject::_notifyManager(SceneManager* man)
{
    reinterpret_cast<NotifyManagerImport*>(this)->notifyManagerImpl(man);
}

} // namespace Ogre
