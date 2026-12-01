// =============================================================================
// AutoRecover_005409b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005409b0.cpp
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

// INFERRED: minimal local declarations of the Ogre types, since no header was shown.
// The constructor is declared only, so it links to
// ??0Quaternion@Ogre@@QAE@ABVRadian@1@ABVVector3@1@@Z.
namespace Ogre
{
    class Radian {
    public:
        float mRad;
    };
    class Vector3 {
    public:
        float x, y, z;
    };
    class Quaternion {
    public:
        Quaternion(const Radian& rfAngle, const Vector3& rkAxis);
        float w, x, y, z;
    };
}

// INFERRED: the object has a Vector3 at offset 0 and a pointer to a Radian at offset 0x18.
struct AxisAngleHolder {
    Ogre::Vector3 axis;
    char pad[0x0C];
    Ogre::Radian* angle;
};

extern "C" Ogre::Quaternion* __fastcall fn_005409b0(AxisAngleHolder* self, int unusedEdx, Ogre::Quaternion* out)
{
    return new (out) Ogre::Quaternion(*self->angle, self->axis);
}
