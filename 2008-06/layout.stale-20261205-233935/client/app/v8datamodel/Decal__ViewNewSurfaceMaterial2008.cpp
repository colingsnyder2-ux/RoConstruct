// =============================================================================
// Decal__ViewNewSurfaceMaterial2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Decal__ViewNewSurfaceMaterial2008.cpp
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
#define NOMINMAX
#include <winsock2.h>
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "v8tree/Service.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/Material2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
#include "RbxGraphics/TextureProxyBase2008.h"
// INFERRED: descriptive helper/global names, target calls 00551730/00551920 and float relocation.
extern RBX::RenderBase::MaterialBase* createPartMaterial();
extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
// INFERRED: original Decal::getMaterial reads writable global 0x009326f8 (confirmed by original data-reference scan).
extern "C" float g_009326f8;
namespace RBX { namespace ViewNew {
G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Decal::getMaterial() {
 ContentProvider::Status status;
 try {
  if (materialInvalid && partInstance) {
   std::string filename;
   ServiceProvider::find<ContentProvider>(partInstance.get())->requestContentFile(decal->getTexture(), &status, filename);
   if (status == 1) {
    material = createPartMaterial();
    TextureProxyBase* texture = createPartTexture(view->textureManager.get(), filename, false);
    // INFERRED: original loads PartInstance +0x328; semantic field name unconfirmed.
    float transparency = partInstance->getAlphaModifier();
    material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE,
     decal->getSpecular(), decal->getShiny(), 0.0f, 1.0f - transparency);
    texture->setFloatProperty(g_009326f8);
    materialInvalid = false;
   } else if (status == 2) {
    material = NULL;
    materialInvalid = false;
   }
  }
 } catch (...) {}
 return material;
}
G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Texture::getMaterial() {
 ContentProvider::Status status;
 try {
  if (materialInvalid) {
   std::string filename;
   if ((ServiceProvider::find<ContentProvider>(partInstance.get())->requestContentFile(decal->getTexture(), &status, filename), status == 1)) {
    material = createPartMaterial();
    TextureProxyBase* texture = createPartTexture(view->textureManager.get(), filename, true);
    // INFERRED: original loads PartInstance +0x328; semantic field name unconfirmed.
    float transparency = partInstance->getAlphaModifier();
    material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE,
     decal->getSpecular(), decal->getShiny(), 0.0f, 1.0f - transparency);
    texture->setFloatProperty(g_009326f8);
    materialInvalid = false;
   }
  }
 } catch (...) {}
 return material;
}

}}
