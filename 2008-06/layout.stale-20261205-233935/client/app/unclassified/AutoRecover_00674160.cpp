// =============================================================================
// AutoRecover_00674160.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00674160.cpp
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
#include <string>

namespace Ogre
{
class SceneManager;
// INFERRED: minimal SceneNode stand-in; real layout is in the Ogre 1.4.5 client-import headers.
// The derived map member sits at +0x228, so the base is that large.
class __declspec(dllimport) SceneNode {
public:
    SceneNode(SceneManager* creator, const std::string& name);
    virtual ~SceneNode();
private:
    char pad[0x228 - 4];
};
}

// 0x446110: std::_Tree<_Tmap_traits<int, LDraw2RobloxColorMap*, less<int>, ...>> ctor (thiscall, 2 stack args)
extern "C" void* __fastcall fn_00446110(void* self, int unusedEdx, void* pred, void* alloc);

// INFERRED: class name unknown; SceneNode subclass holding an int -> LDraw2RobloxColorMap* map at +0x228
class Fn00674160Node : public Ogre::SceneNode {
public:
    Fn00674160Node(Ogre::SceneManager* creator, const std::string& name)
        : Ogre::SceneNode(creator, name)
    {
        char pred, alloc;
        fn_00446110(mapStorage, 0, &pred, &alloc);
    }
    virtual ~Fn00674160Node() {}
    char mapStorage[0x10];
};

extern "C" void* __fastcall fn_00674160(void* self, int unusedEdx, Ogre::SceneManager* creator, const std::string& name)
{
    return new (self) Fn00674160Node(creator, name);
}
