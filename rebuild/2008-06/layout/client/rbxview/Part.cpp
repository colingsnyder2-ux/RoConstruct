// 2008-06 native RBX::ViewNew::Part::getMaterial 004eb190 (inactive; Part vtable 00826f94 slot 5, 2849 bytes, ret 4,
// EH frame 007caa1c with a catch (const std::exception&) handler 004ebc46). Flags and include profile follow the
// /I{headers}/variants/partmaterial-profile adds the MaterialFactory lookups 004f1a60 / 004f1c60.
// Shape: the byte-exact mining analog work/2008-06/p4-part-material.cpp (stub declarations) rewritten on the native
// clothing branch. Evidence (original call sites):
//   entry      the empty material 00972878 (a global RCP, no guard flag) is created once through 00551730 and given
//              one level: appendLevel (slot 3) with a NULL texture, Color3 white (00942904..0c) and four 0.0f.
//   attributes BrickColor PartInstance +0x1e4, alpha() (1 - (1 - [+0x1e8]) * [+0x328]), reflectance +0x1ec; colour
//              through BrickColor::color3 005b6270.
//   clothing   parent (+0x104) -> dynamic_cast<ModelInstance*> (00932a40) -> findModifierOfType<Clothing> 004e7ff0;
//              two ContentIds (ctor 0043d050) filled from each Clothing child (children +0x108, end 0068ff20 /
//              begin 0068fef0): the first from +0x134 (getOutfit1), the second from +0x154 (getOutfit2), operator=
//              0043d0a0; Humanoid::modelIsCharacter 005d9a20; the first content dresses getLeftLeg 005d8c10 /
//              getRightLeg 005d8d10 / getTorso 005d8b10, the second getLeftArm 005d8e10 / getRightArm 005d8f10 /
//              getTorso; ContentProvider (ServiceProvider 00465210) requestContentFile 00562670; the clothing image
//              helper 005ef840 (std::string by value, the mime Name, false, 1.0f); texture factory 00551920
//              (ViewBase +0xc textureManager, name, false); the texture's float property (slot 3) = [009326f8].
//   fallback   usesMegaTexture 004e5f80 -> getMegaMaterial 004f1a60; FILE_MESH (+0x130 == 5) special shape ->
//              getTextureId 004e5f50 / getVertColor (+0x180) / getAlpha 0059eca0; otherwise getMaterial 004f1c60.
#include <new>
#include <boost/signals/slot.hpp>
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
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/reflection.h"
#include "reflection/Metadata.h"
#include "v8datamodel/Decal.h"

// INFERRED: descriptive helper/global names (same externs as ViewNewSurfaceMaterial2008.cpp), target calls
// 00551920 / 005ef840 and the global RCP 00972878. 00551730 is RBX::RenderBase::createMaterial,
// defined in AppUnit550AggregateChunk.cpp and declared in RenderLib/AggregateChunk2008.h (redeclared here; the
// earlier extern createPartMaterial() named no definition and linked to a stub).
namespace RBX { namespace RenderBase { MaterialBase* createMaterial(); } }
extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
extern std::string composeClothingTexture(std::string, const RBX::Name&, bool, float);
// 009326f8 (not 00826fd4): the writable .data float the three clothing setFloatProperty calls load (offsets 1273 /
// 1614 / 1908 of this body); data-initialized to 1.0f and halved by CRobloxWnd::createRenderer 0045d4c0 on low video
// memory. Declared exactly as CRobloxWndWindow.cpp declares it (INFERRED placeholder name, no unit defines it yet);
// the earlier extern const decalTextureScale had no definition, and 2.0f literals / a defined const fail the
// referenced-data check.
extern "C" float g_009326f8;
// INFERRED: name. 00972878 is the empty-material RCP, a .bss global without a guard flag just below the
// MaterialFactory cache pointer 00972880 / once flag 00972884 of the next unit; it was extern-only (no definition).
G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase> emptyPartMaterial;       // 00972878

namespace RBX { namespace ViewNew {

// 004eb190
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
							material->appendLevel(TextureProxyBaseRef(NULL), color, 0.9f, 50.0f, partInstance->getReflectance(), partInstance->alpha());
							TextureProxyBase* texture = createPartTexture(view->textureManager.get(), composed, false);
							material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, 0.9f, 50.0f, partInstance->getReflectance(), partInstance->alpha() + 0.001f);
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
								material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, 0.9f, 50.0f, partInstance->getReflectance(), partInstance->alpha() + 0.002f);
								texture->setFloatProperty(g_009326f8);
do {} while (false);
							} else {
								material = RenderBase::createMaterial();
								material->appendLevel(TextureProxyBaseRef(), color, 0.9f, 50.0f, partInstance->getReflectance(), partInstance->alpha());
								TextureProxyBase* texture = createPartTexture(view->textureManager.get(), composed, false);
								material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, 0.9f, 50.0f, partInstance->getReflectance(), partInstance->alpha() + 0.001f);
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
				failed = (ServiceProvider::create<ContentProvider>(partInstance.get())->requestContentFile(specialShape->getTextureId(), &status, textureFile), status != ContentProvider::Succeeded);
				}
				if (failed) {
					material = view->materialFactory->getMaterial(attributes);
					return material;
				}
				G3D::Vector3 vertexColor = specialShape->getVertColor();
				float transparency = specialShape->getAlpha();
				material = RenderBase::createMaterial();
				material->appendLevel(TextureProxyBaseRef(createPartTexture(view->textureManager.get(), textureFile, false)), G3D::Color3(vertexColor), 0, 0.1f, 0, transparency);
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

// INFERRED: no class header was available, so the object layout and types below are guesses.
// INFERRED: the unwind funclets (EH states 0..2) are not reproduced; the body is written straight-line.

struct fn_004ea860_Self {
    void* px;          // +0  shared_ptr<data_t>::px
    void* pn;          // +4  shared_ptr<data_t>::pn
    char  member8[1];  // +8  sub-object constructed by fn_004ea260
};

struct fn_004ea860_Arg {
    int a;   // +0
    int b;   // +4
};

extern "C" int  __fastcall fn_004ea260(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int  __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" fn_004ea860_Self* __fastcall fn_004ea860(fn_004ea860_Self* self, int unusedEdx, fn_004ea860_Arg* arg)
{
    self->px = 0;
    self->pn = 0;
    fn_004ea260(&self->member8, 0, arg->a, arg->b, 0);

    void* mem = (void*)::operator new(0x28);
    void* data = 0;
    if (mem) {
        ::new (mem) boost::signals::detail::slot_base::data_t;
        data = mem;
    }
    ((boost::shared_ptr<boost::signals::detail::slot_base::data_t>*)self)->reset((boost::signals::detail::slot_base::data_t*)(data));
    fn_00595840(self, 0);
    return self;
}

// 004ea540: boost machinery instantiated for the functor whose typeid the binary names here

typedef boost::_bi::bind_t<void,boost::_mfi::mf0<void,RBX::ViewNew::PartChunk>,boost::_bi::list1<boost::_bi::value<RBX::ViewNew::PartChunk *> > > F;

// ---- merged from Part_PartType.cpp ----
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Part::PartType (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::Part::PartType),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Part::PartType (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::Part::PartType const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Part::PartType (RBX::PartInstance::*)(),
    void (RBX::PartInstance::*)(RBX::Part::PartType),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*,
    char const*,
    RBX::Part::PartType (RBX::PartInstance::*)(),
    void (RBX::PartInstance::*)(RBX::Part::PartType const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance,enum RBX::Part::PartType>;

namespace RBX
{
	namespace ViewNew
	{
		const G3D::CoordinateFrame& PartChunk::cframe()
		{
			coordinateFrame = partInstance->getCoordinateFrame();
			return coordinateFrame;
		}

		Part::~Part()
		{
			if (partInstance)
				partInstance->Notifier<PartInstance, CanAggregateChanged>::removeListener(this);
		}

		void Part::onPropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			PartChunk::onPropertyChanged(descriptor);

			if (*descriptor == PartInstance::prop_Color)
			{
				if (usesMegaTexture())
					invalidateMesh();
				invalidateMaterial();
			}
			else if (*descriptor == PartInstance::prop_Transparency || *descriptor == PartInstance::prop_Reflectance)
			{
				invalidateMaterial();
			}
		}

		void Part::invalidate()
		{
			invalidateMaterial();
			invalidateMesh();
		}

		bool Part::usesMegaTexture() const
		{
			if (specialShape == NULL && partInstance->getPartType() == RBX::Part::BLOCK_PART)
			{
				G3D::Vector3 size = partInstance->getPartSizeXml();
				float x = fabs(size.x);
				float y = fabs(size.y);
				float z = fabs(size.z);
				float m = x > y ? x : y;
				return (z < m ? m : z) < 30.0f;
			}
			return false;
		}

		void Part::onEvent(const PartInstance* source, CanAggregateChanged event)
		{
			{
				G3D::ReferenceCountedPointer<RenderBase::Chunk> chunk(this);
				view->sceneManager->setSleeping(chunk, event.canClump);
			}
			if (!event.canClump)
			{
				if (getSortValue() < 0.5f)
					setSortValue(0.5f);
			}
			else
			{
				if (getSortValue() < 1.0f)
					setSortValue(0.0f);
			}
		}

		void Decal::onDecalPropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			if (*descriptor == FaceInstance::prop_Face)
				invalidateMesh();
			else if (*descriptor == RBX::Decal::prop_Texture || *descriptor == RBX::Decal::prop_Specular || *descriptor == RBX::Decal::prop_Shiny)
				invalidateMaterial();
		}

		void Texture::onTexturePropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			if (*descriptor == FaceInstance::prop_Face)
				invalidateMesh();
			else if (*descriptor == RBX::Decal::prop_Texture || *descriptor == RBX::Decal::prop_Specular || *descriptor == RBX::Decal::prop_Shiny)
				invalidateMaterial();
			else if (*descriptor == RBX::Texture::prop_StudsPerTileU || *descriptor == RBX::Texture::prop_StudsPerTileV)
				invalidateMesh();
		}
	}
}

template class RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged> *,std::allocator<RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged> *> >;
template class std::_Vector_iterator<RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged> *,std::allocator<RBX::Listener<RBX::PartInstance,RBX::CanAggregateChanged> *> >;
