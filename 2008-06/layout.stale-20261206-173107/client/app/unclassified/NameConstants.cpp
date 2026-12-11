// =============================================================================
// NameConstants2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/NameConstants2008.cpp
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

namespace RBX
{
extern const char sGlobalSettings[]; const char sGlobalSettings[] = "GlobalSettings";   // 0082ef38
extern const char sGlue[];           const char sGlue[] = "Glue";                       // 0083e050
extern const char sRotateV[];        const char sRotateV[] = "RotateV";                 // 0083e068
extern const char sMotor[];          const char sMotor[] = "Motor";                     // 0083e070
extern const char sJointInstance[];  const char sJointInstance[] = "JointInstance";     // 0083e030
extern char sVisit[];                char sVisit[] = "Visit";                           // 0094f6cc
extern char sDataModel[];            char sDataModel[] = "DataModel";                   // 0082fd58
extern const char sLocalBackpack[];  const char sLocalBackpack[] = "LocalBackpack";     // 0084108c
extern const char sLocalBackpackItem[]; const char sLocalBackpackItem[] = "LocalBackpackItem"; // 00841078
extern char sBodyPosition[]; char sBodyPosition[] = "BodyPosition"; // 0095c6e8
extern char sBodyVelocity[]; char sBodyVelocity[] = "BodyVelocity"; // 0095c6f8
extern char sBodyGyro[]; char sBodyGyro[] = "BodyGyro"; // 0095c708
extern char sBodyAngularVelocity[]; char sBodyAngularVelocity[] = "BodyAngularVelocity"; // 0095c714
extern char sBodyForce[]; char sBodyForce[] = "BodyForce"; // 0095c728
extern char sBodyThrust[]; char sBodyThrust[] = "BodyThrust"; // 0095c734
extern char sServiceProvider[];      char sServiceProvider[] = "ServiceProvider";       // 0082f7d8
}
// INFERRED: sAutoJoint has no string of its own: the exe has no AutoJoint RTTI and both names resolve to 0083e030
#pragma comment(linker, "/alternatename:?sAutoJoint@RBX@@3QBDB=?sJointInstance@RBX@@3QBDB")

extern char sStockSound[]; char sStockSound[] = "StockSound";                           // 0094d304
extern const float toleranceScale; const float toleranceScale = 0.03490658504f;        // 0083f6d4, 2 degrees in radians
