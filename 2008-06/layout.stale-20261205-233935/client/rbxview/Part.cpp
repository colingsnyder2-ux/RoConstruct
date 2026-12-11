// =============================================================================
// Part.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/Part.cpp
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
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR
#include <winsock2.h>
// The file-mesh-provider NativeContentProvider.h copy wraps ContentRequest in the RBX_CONTENT_REQUEST_DEFINED guard that
// util/ContentProvider.h also uses, so whichever header comes first defines it once (no per-source workaround).
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "v8tree/Service.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/Material2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/Clothing.h"
#include "v8datamodel/custommesh.h"
#include "humanoid/Humanoid2008.h"
#include "RbxGraphics/TextureProxyBase2008.h"
#include "util/StandardOut.h"
// INFERRED: descriptive helper/global names (same externs as ViewNewSurfaceMaterial2008.cpp), target calls
namespace RBX { namespace RenderBase { MaterialBase* createMaterial(); } }
extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
extern std::string composeClothingTexture(std::string, const RBX::Name&, bool, float);
// memory. Declared exactly as CRobloxWndWindow.cpp declares it (INFERRED placeholder name, no unit defines it yet);
extern "C" float g_009326f8;
// INFERRED: name. 00972878 is the empty-material RCP, a .bss global without a guard flag just below the
G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase> emptyPartMaterial;       // 00972878

namespace RBX { namespace ViewNew {

G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Part::getMaterial()
{
	if (emptyPartMaterial.isNull()) {
		emptyPartMaterial = RenderBase::createMaterial();
		emptyPartMaterial->appendLevel(TextureProxyBaseRef(), G3D::Color3::WHITE, 0, 0, 0, 0);
	}
	try {
		if (materialInvalid) {
			MaterialFactory::Attributes attributes = {partInstance->getColor(), partInstance->alpha(), partInstance->getReflectance()};
			G3D::Color3 color = partInstance->getColor().color3();
			std::string filename;
			Instance* parent = partInstance->getParent();
			{
				ModelInstance* model = NULL;
				if (parent) model = dynamic_cast<ModelInstance*>(parent);
				if (model && model->findModifierOfType<Clothing>()) {
				ContentId pants, shirt;
				if (parent->children) {
					std::vector<boost::shared_ptr<Instance> >::const_iterator end = parent->children->end();
					for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = parent->children->begin(); it != end; ++it) {
						Clothing* clothing = dynamic_cast<Clothing*>((*it).get());
						if (clothing) {
							if (pants.isNull() && !clothing->getOutfit1().isNull())
								pants = clothing->getOutfit1();
							if (shirt.isNull() && !clothing->getOutfit2().isNull())
								shirt = clothing->getOutfit2();
						}
					}
				}
				if (!pants.isNull() || !shirt.isNull()) {
				Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
				if (humanoid) {
				bool pantsPart = !pants.isNull() && (partInstance.get() == humanoid->getLeftLeg() || partInstance.get() == humanoid->getRightLeg() || partInstance.get() == humanoid->getTorso());
				bool shirtPart = !shirt.isNull() && (partInstance.get() == humanoid->getLeftArm() || partInstance.get() == humanoid->getRightArm() || partInstance.get() == humanoid->getTorso());
				ContentProvider::Status pantsStatus = ContentProvider::Succeeded, shirtStatus = ContentProvider::Succeeded;
				if (pantsPart || shirtPart) {
					material = NULL;
					if (pantsPart) {
						ServiceProvider::create<ContentProvider>(partInstance.get())->requestContentFile(pants, &pantsStatus, filename);
						if (pantsStatus == ContentProvider::Succeeded) {
							std::string composed = composeClothingTexture(filename, pants.mimeType(), false, 1.0f);
							material = RenderBase::createMaterial();
							material->appendLevel(
								TextureProxyBaseRef(NULL),
								color,
								0.9f,
								50.0f,
								partInstance->getReflectance(),
								partInstance->alpha());
							TextureProxyBase* texture = createPartTexture(view->textureManager.get(), composed, false);
							material->appendLevel(
								TextureProxyBaseRef(texture),
								G3D::Color3::WHITE,
								0.9f,
								50.0f,
								partInstance->getReflectance(),
								partInstance->alpha() + 0.001f);
							texture->setFloatProperty(g_009326f8);
							if (shirt.isNull() || partInstance.get() != humanoid->getTorso())
								materialInvalid = false;
						}
					}
					if (shirtPart) {
						ServiceProvider::create<ContentProvider>(partInstance.get())->requestContentFile(shirt, &shirtStatus, filename);
						if (shirtStatus == ContentProvider::Succeeded) {
							do {
							std::string composed = composeClothingTexture(filename, shirt.mimeType(), false, 1.0f);
							if (humanoid->getTorso() == partInstance.get() && material.notNull() && material.notNull()) {
								TextureProxyBase* texture = createPartTexture(view->textureManager.get(), composed, false);
								material->appendLevel(
									TextureProxyBaseRef(texture),
									G3D::Color3::WHITE,
									0.9f,
									50.0f,
									partInstance->getReflectance(),
									partInstance->alpha() + 0.002f);
								texture->setFloatProperty(g_009326f8);
do {} while (false);
							} else {
								material = RenderBase::createMaterial();
								material->appendLevel(
									TextureProxyBaseRef(),
									color,
									0.9f,
									50.0f,
									partInstance->getReflectance(),
									partInstance->alpha());
								TextureProxyBase* texture = createPartTexture(view->textureManager.get(), composed, false);
								material->appendLevel(
									TextureProxyBaseRef(texture),
									G3D::Color3::WHITE,
									0.9f,
									50.0f,
									partInstance->getReflectance(),
									partInstance->alpha() + 0.001f);
								texture->setFloatProperty(g_009326f8);
							}
							materialInvalid = false;
							} while (false);
						}
					}
				}
				if (!materialInvalid)
					return material;
				if ((pantsPart && pantsStatus == 0) || (shirtPart && shirtStatus == 0)) {
					if (material != emptyPartMaterial)
						material = emptyPartMaterial.getPointer();
					return material;
				}
				}
				}
				}
			}
			if (usesMegaTexture())
				material = view->materialFactory->getMegaMaterial(attributes);
			else if (specialShape && specialShape->getMeshType() == SpecialShape::FILE_MESH) {
				std::string textureFile;
				bool failed;
				{
				ContentProvider::Status status;
				failed = (
					ServiceProvider::create<ContentProvider>(partInstance.get())->requestContentFile(specialShape->getTextureId(), &status, textureFile),
					status != ContentProvider::Succeeded);
				}
				if (failed) {
					material = view->materialFactory->getMaterial(attributes);
					return material;
				}
				G3D::Vector3 vertexColor = specialShape->getVertColor();
				float transparency = specialShape->getAlpha();
				material = RenderBase::createMaterial();
				material->appendLevel(
					TextureProxyBaseRef(createPartTexture(view->textureManager.get(), textureFile, false)),
					G3D::Color3(vertexColor),
					0,
					0.1f,
					0,
					transparency);
				materialInvalid = false;
				goto done;
			} else
				material = view->materialFactory->getMaterial(attributes);
			materialInvalid = false;
			done: ;
		}
	} catch (const std::exception& error) {
		StandardOut::singleton()->print(MESSAGE_WARNING, error);
	}
	return material;
}

}}
