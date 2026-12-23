// =============================================================================
// ViewNewPartSurfaceUpdate.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ViewNewPartSurfaceUpdate.cpp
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

// INFERRED: inline accessors from 004f0390 and 004f0605; Mesh member access from 004f0511.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Decal.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include <cmath>
namespace RBX { namespace ViewNew {
static inline float maxf(float a, float b) { return a > b ? a : b; }
void Decal::updateMesh() {
 if (!partInstance) return;
 G3D::Vector3 size = partInstance->getPartSizeXml();
 if (specialShape) { const G3D::Vector3& scale = specialShape->getScale(); size.x = scale.x * size.x; size.y = scale.y * size.y; size.z = scale.z * size.z; }
 if (!specialShape) {
  switch (partInstance->getPartType()) {
   case 0: mesh = SphereMesh::createDecal(size, decal->getFace()); break;
   case 1: mesh = PBBMesh::createDecal(size, decal->getFace()); break;
   case 2: mesh = CylinderAlongXMesh::createDecal(size, decal->getFace()); break;
  }
 } else {
  switch (specialShape->getMeshType()) {
   case 2: mesh = WedgeMesh::createDecal(size, decal->getFace()); break;
   case 0: mesh = HeadMesh::createDecal(size, decal->getFace()); break;
   case 1: mesh = TorsoMesh::createDecal(size, decal->getFace()); break;
   case 3: mesh = SphereMesh::createDecal(size, decal->getFace()); break;
   case 4: mesh = CylinderAlongXMesh::createDecal(size, decal->getFace()); break;
   case 6: mesh = PBBMesh::createDecal(size, decal->getFace()); break;
  }
 }
 float s2 = (float)sqrt(2.0);
 float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
 float d = s2 * maxf(maxf(ax, ay), az);
 radius = d * 0.5f;
 if (mesh.getPointer()) mesh->meshKind = 4;
}
void Texture::updateMesh() {
 if (!partInstance) return;
 G3D::Vector3 size = partInstance->getPartSizeXml();
 if (specialShape) { const G3D::Vector3& scale = specialShape->getScale(); size.x = scale.x * size.x; size.y = scale.y * size.y; size.z = scale.z * size.z; }
 if (!specialShape) {
  switch (partInstance->getPartType()) {
   case 0: mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 1: mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 2: mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
  }
 } else {
  switch (specialShape->getMeshType()) {
   case 2: mesh = WedgeMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 0: mesh = HeadMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 1: mesh = TorsoMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 3: mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 4: mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
   case 6: mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile()); break;
  }
 }
 float s2 = (float)sqrt(2.0);
 float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
 float d = s2 * maxf(maxf(ax, ay), az);
 radius = d * 0.5f;
}

}}
