// native-flags: /O2 /GS- /EHsc /MD /fp:fast /I{headers}/file-mesh-provider /I{headers}/part-embedded /I{headers}/partchunk-profile /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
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
// dedup: RBX::ViewNew::Decal::getMaterial defined in Fn_004ebe70.obj






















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
