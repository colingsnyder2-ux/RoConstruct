// =============================================================================
// AutoRecover_00541360.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00541360.cpp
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

// INFERRED: no headers were available, so these are opaque local stand-ins for the Ogre types.
struct OgreQuaternion;
struct OgreRadian;
struct OgreVector3;

// Ogre::Quaternion::Quaternion(const Radian&, const Vector3&), at 0x5426f0.
// INFERRED: the callee is thiscall (ecx = quaternion) with two stack args, so it is declared fastcall with a dummy edx.
extern "C" OgreQuaternion* __fastcall fn_005426f0(OgreQuaternion* self, int unusedEdx,
                                                  const OgreRadian* angle,
                                                  const OgreVector3* axis);

// INFERRED: the target is thiscall with ecx = a Vector3* (the axis).
// It forwards (this = arg1, angle = arg3, axis = ecx) to the Quaternion constructor and returns arg1.
// arg2 is unused.
extern "C" OgreQuaternion* __fastcall fn_00541360(OgreVector3* self, int unusedEdx,
                                                  OgreQuaternion* out, int arg2,
                                                  const OgreRadian* angle)
{
    fn_005426f0(out, 0, angle, self);
    return out;
}
