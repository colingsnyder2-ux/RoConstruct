// =============================================================================
// AutoRecover_0068e7c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0068e7c0.cpp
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

#include <string>
#include <new>

// INFERRED: no headers were provided, so the Ogre base class is declared locally.
// Its constructor is the rgmain import called through [0x8048e4].
namespace Ogre
{
class SceneManager {
public:
    __declspec(dllimport) SceneManager(const std::string& name);
    __declspec(dllimport) virtual ~SceneManager();
    char pad[0x8bbc - 4]; // INFERRED: opaque base body up to 0x8bbc
};
}

extern "C" int fn_006a0920(int a1);

// INFERRED: small helper object allocated with 0x20 bytes (vtable 0x84e994)
struct SmObjA {
    virtual void vf0() {}
    void* owner;     // +4
    int   f8;        // +8
    char  fC;        // +0xc
    int   f10;       // +0x10
    int   f14;       // +0x14
};

// INFERRED: embedded sub-object at 0x8bd8 (vtable 0x84ec3c)
struct SmSubB {
    virtual void vf0() {}
    int f4;
    int f8;
};

// INFERRED: embedded sub-object at 0x8bf0 (vtable 0x84e9a4)
struct SmSubC {
    virtual void vf0() {}
    char pad[8];
    char fC;
};

struct SceneManagerDerived : public Ogre::SceneManager {
    std::string name;      // 0x8bbc
    SmSubB      subB;      // 0x8bd8
    int         pad8be4;
    SmObjA*     objA;      // 0x8be8
    SmSubC*     objCPtr;   // 0x8bec
    SmSubC      subC;      // 0x8bf0

    SceneManagerDerived(const std::string& n)
        : Ogre::SceneManager(n)
    {
        subB.f4 = 0;
        subB.f8 = 0;
        subC.fC = 0;
        SmObjA* p = (SmObjA*)fn_006a0920(0x20);
        if (p) {
            new (p) SmObjA();
            p->owner = this;
            p->f8 = 0;
            p->fC = 0;
            p->f10 = 0;
            p->f14 = 0;
        }
        objCPtr = &subC;
        objA = p;
    }
};

extern "C" SceneManagerDerived* __fastcall fn_0068e7c0(SceneManagerDerived* self, int unusedEdx, const std::string& n)
{
    return new (self) SceneManagerDerived(n);
}
