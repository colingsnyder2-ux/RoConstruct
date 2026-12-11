// =============================================================================
// RbxSceneNode__OgreSphereErase2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxSceneNode__OgreSphereErase2008.cpp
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

#undef OGRE_NONCLIENT_BUILD
#include "OgreRbxNode/RbxSceneNode2008.h"
namespace Ogre
{
// INFERRED: name and pointer type; original 00682150 erases from the sphere map.
bool eraseSphere(const void* key) {
 if (!RbxSceneNode::spheres) return false;
 RbxSceneNode::SphereMap::iterator i = RbxSceneNode::spheres->find(key);
 if (i != RbxSceneNode::spheres->end()) {
  RbxSceneNode::spheres->erase(i);
  return true;
 }
 return false;
}
}
