// =============================================================================
// RbxEntity__AutoRecover_0067c520.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxEntity__AutoRecover_0067c520.cpp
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

// INFERRED: no Ogre header path is known to resolve, so MeshPtr is declared locally.
// Layout is vtable + pRep + pUseCount = 12 bytes, which matches "ret 12" for a by-value argument.
// The imports are rgmain's operator= and virtual ~MeshPtr.
namespace Ogre
{
class __declspec(dllimport) MeshPtr {
public:
    virtual ~MeshPtr();
    MeshPtr& operator=(const MeshPtr& r);
private:
    void* pRep;
    unsigned* pUseCount;
};
}

// INFERRED: __thiscall setter taking MeshPtr by value, which stores it at this+0xcc.
// The callee destroys the by-value argument, which explains the SEH frame and the ~MeshPtr call.
struct fn_0067c520_Obj {
    char pad[0xcc];
    Ogre::MeshPtr mesh;
};

extern "C" void __fastcall fn_0067c520(fn_0067c520_Obj* self, int unusedEdx, Ogre::MeshPtr m)
{
    self->mesh = m;
}
