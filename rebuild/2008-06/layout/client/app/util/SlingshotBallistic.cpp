// =============================================================================
// SlingshotBallistic.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/SlingshotBallistic.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <math.h>
#pragma float_control(precise, off)
#pragma intrinsic(fabs, sqrt, atan)
namespace RBX
{
float __cdecl ballisticAngle(float speed, float distance, float height, float gravity) {
 double g=fabs(gravity);
 double disc=speed*speed*speed*speed-(distance*distance*g+2.0*(speed*speed)*height)*g;
 if (disc<=0.0) return 0.7853981852531433f;
 double root=sqrt(disc);
 double v2=speed*speed;
 double upper=atan((root+v2)/(distance*g));
 speed=(float)upper;
 double lower=atan((v2-root)/(g*distance));
 gravity=(float)lower;
 const float* result=lower<upper?&gravity:&speed;
 return *result;
}
}
