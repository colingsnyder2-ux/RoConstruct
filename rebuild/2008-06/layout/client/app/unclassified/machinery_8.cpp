// =============================================================================
// AutoRecover_00540660.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540660.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no Ogre header is visible, so the types are declared opaquely here.
namespace Ogre
{
    class Radian;
    class Vector3;
    class Quaternion;
}

// INFERRED: the callee is Ogre::Quaternion::Quaternion(const Radian&, const Vector3&),
// a __thiscall constructor that returns nothing the target uses. It is declared with the
// fn_<addr> C-linkage convention.
extern "C" void __fastcall fn_005426f0(Ogre::Quaternion* self, int unusedEdx,
                                       const Ogre::Radian& angle, const Ogre::Vector3& axis);

// INFERRED: the layout of the object is a guess. The Radian is taken as the object itself
// (its address is passed). A pointer to a Vector3 sits at offset 0x10, and the code pushes
// that pointer value as the reference argument.
struct AxisAngleHolder {
    char pad[0x10];
    const Ogre::Vector3* axis;
};

extern "C" Ogre::Quaternion* __fastcall fn_00540660(AxisAngleHolder* self, int unusedEdx,
                                                    Ogre::Quaternion* out)
{
    fn_005426f0(out, 0,
                *reinterpret_cast<const Ogre::Radian*>(self),
                *self->axis);
    return out;
}
