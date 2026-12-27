// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef OGRE_NONCLIENT_BUILD
#define CHUNK_HEADER_INLINES_SORT_VALUE
#define NOMINMAX
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#define NATIVE_HUMANOID2008_DONOR_CONNECTOR

// The file-mesh-provider NativeContentProvider.h copy wraps ContentRequest in the RBX_CONTENT_REQUEST_DEFINED guard that
// util/ContentProvider.h also uses, so whichever header comes first defines it once (no per-source workaround).
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase2008.h"
#include "RenderLib/Material2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/custommesh.h"
#include "humanoid/Humanoid2008.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Workspace.h"

// INFERRED: descriptive helper/global names (same externs as ViewNewSurfaceMaterial2008.cpp), target calls
// 00551920 / 005ef840 and the global RCP 00972878. 00551730 is RBX::RenderBase::createMaterial,
// defined in AppUnit550AggregateChunk.cpp and declared in RenderLib/AggregateChunk2008.h (redeclared here; the
// earlier extern createPartMaterial() named no definition and linked to a stub).
namespace RBX
{
	namespace RenderBase
	{
		MaterialBase* createMaterial();
	}
}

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
G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase> emptyPartMaterial; // 00972878

namespace RBX
{
	namespace ViewNew
	{
		// 004eb190
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Part::getMaterial()
		{
			if (emptyPartMaterial.isNull())
			{
				emptyPartMaterial = RenderBase::createMaterial();
				emptyPartMaterial->appendLevel(TextureProxyBaseRef(), G3D::Color3::WHITE, 0, 0, 0, 0);
			}
			try
			{
				if (materialInvalid)
				{
					MaterialFactory::Attributes attributes = {
					    partInstance->getColor(), partInstance->alpha(), partInstance->getReflectance()};
					G3D::Color3 color = partInstance->getColor().color3();
					std::string filename;
					Instance* parent = partInstance->getParent();
					{
						ModelInstance* model = NULL;
						if (parent)
							model = dynamic_cast<ModelInstance*>(parent);
						if (model && model->findModifierOfType<Clothing>())
						{
							ContentId pants, shirt;
							if (parent->children)
							{
								std::vector<boost::shared_ptr<Instance> >::const_iterator end = parent->children->end();
								for (std::vector<boost::shared_ptr<Instance> >::const_iterator it =
								         parent->children->begin();
								    it != end; ++it)
								{
									Clothing* clothing = dynamic_cast<Clothing*>((*it).get());
									if (clothing)
									{
										if (pants.isNull() && !clothing->getOutfit1().isNull())
											pants = clothing->getOutfit1();
										if (shirt.isNull() && !clothing->getOutfit2().isNull())
											shirt = clothing->getOutfit2();
									}
								}
							}
							if (!pants.isNull() || !shirt.isNull())
							{
								Humanoid* humanoid = Humanoid::modelIsCharacter(parent);
								if (humanoid)
								{
									bool pantsPart =
									    !pants.isNull() && (partInstance.get() == humanoid->getLeftLeg() ||
									                           partInstance.get() == humanoid->getRightLeg() ||
									                           partInstance.get() == humanoid->getTorso());
									bool shirtPart =
									    !shirt.isNull() && (partInstance.get() == humanoid->getLeftArm() ||
									                           partInstance.get() == humanoid->getRightArm() ||
									                           partInstance.get() == humanoid->getTorso());
									ContentProvider::Status pantsStatus = ContentProvider::Succeeded,
									                        shirtStatus = ContentProvider::Succeeded;
									if (pantsPart || shirtPart)
									{
										material = NULL;
										if (pantsPart)
										{
											ServiceProvider::create<ContentProvider>(partInstance.get())
											    ->requestContentFile(pants, &pantsStatus, filename);
											if (pantsStatus == ContentProvider::Succeeded)
											{
												std::string composed =
												    composeClothingTexture(filename, pants.mimeType(), false, 1.0f);
												material = RenderBase::createMaterial();
												material->appendLevel(TextureProxyBaseRef(NULL), color, 0.9f, 50.0f,
												    partInstance->getReflectance(), partInstance->alpha());
												TextureProxyBase* texture =
												    createPartTexture(view->textureManager.get(), composed, false);
												material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE,
												    0.9f, 50.0f, partInstance->getReflectance(),
												    partInstance->alpha() + 0.001f);
												texture->setFloatProperty(g_009326f8);
												if (shirt.isNull() || partInstance.get() != humanoid->getTorso())
													materialInvalid = false;
											}
										}
										if (shirtPart)
										{
											ServiceProvider::create<ContentProvider>(partInstance.get())
											    ->requestContentFile(shirt, &shirtStatus, filename);
											if (shirtStatus == ContentProvider::Succeeded)
											{
												do
												{
													std::string composed =
													    composeClothingTexture(filename, shirt.mimeType(), false, 1.0f);
													if (humanoid->getTorso() == partInstance.get() &&
													    material.notNull() && material.notNull())
													{
														TextureProxyBase* texture = createPartTexture(
														    view->textureManager.get(), composed, false);
														material->appendLevel(TextureProxyBaseRef(texture),
														    G3D::Color3::WHITE, 0.9f, 50.0f,
														    partInstance->getReflectance(),
														    partInstance->alpha() + 0.002f);
														texture->setFloatProperty(g_009326f8);
														do
														{
														} while (false);
													}
													else
													{
														material = RenderBase::createMaterial();
														material->appendLevel(TextureProxyBaseRef(), color, 0.9f, 50.0f,
														    partInstance->getReflectance(), partInstance->alpha());
														TextureProxyBase* texture = createPartTexture(
														    view->textureManager.get(), composed, false);
														material->appendLevel(TextureProxyBaseRef(texture),
														    G3D::Color3::WHITE, 0.9f, 50.0f,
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
									if ((pantsPart && pantsStatus == 0) || (shirtPart && shirtStatus == 0))
									{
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
					else if (specialShape && specialShape->getMeshType() == SpecialShape::FILE_MESH)
					{
						std::string textureFile;
						bool failed;
						{
							ContentProvider::Status status;
							failed = (ServiceProvider::create<ContentProvider>(partInstance.get())
							              ->requestContentFile(specialShape->getTextureId(), &status, textureFile),
							    status != ContentProvider::Succeeded);
						}
						if (failed)
						{
							material = view->materialFactory->getMaterial(attributes);
							return material;
						}
						G3D::Vector3 vertexColor = specialShape->getVertColor();
						float transparency = specialShape->getAlpha();
						material = RenderBase::createMaterial();
						material->appendLevel(
						    TextureProxyBaseRef(createPartTexture(view->textureManager.get(), textureFile, false)),
						    G3D::Color3(vertexColor), 0, 0.1f, 0, transparency);
						materialInvalid = false;
						goto done;
					}
					else
						material = view->materialFactory->getMaterial(attributes);
					materialInvalid = false;
				done:;
				}
			}
			catch (const std::exception& error)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, error);
			}
			return material;
		}
	}
}

// INFERRED: no class header was available, so the object layout and types below are guesses.
// INFERRED: the unwind funclets (EH states 0..2) are not reproduced; the body is written straight-line.

struct fn_004ea860_Self
{
	void* px;        // +0  shared_ptr<data_t>::px
	void* pn;        // +4  shared_ptr<data_t>::pn
	char member8[1]; // +8  sub-object constructed by fn_004ea260
};

struct fn_004ea860_Arg
{
	int a; // +0
	int b; // +4
};

extern "C" int __fastcall fn_004ea260(void* self, int unusedEdx, int a1, int a2, int a3);
extern "C" int __fastcall fn_00595840(void* self, int unusedEdx);

extern "C" fn_004ea860_Self* __fastcall fn_004ea860(fn_004ea860_Self* self, int unusedEdx, fn_004ea860_Arg* arg)
{
	self->px = 0;
	self->pn = 0;
	fn_004ea260(&self->member8, 0, arg->a, arg->b, 0);

	void* mem = (void*)::operator new(0x28);
	void* data = 0;
	if (mem)
	{
		::new (mem) boost::signals::detail::slot_base::data_t;
		data = mem;
	}
	((boost::shared_ptr<boost::signals::detail::slot_base::data_t>*)self)
	    ->reset((boost::signals::detail::slot_base::data_t*)(data));
	fn_00595840(self, 0);
	return self;
}

// 004ea540: boost machinery instantiated for the functor whose typeid the binary names here

typedef boost::_bi::bind_t<void, boost::_mfi::mf0<void, RBX::ViewNew::PartChunk>,
    boost::_bi::list1<boost::_bi::value<RBX::ViewNew::PartChunk*> > >
    F;

template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance, enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*, char const*, RBX::Part::PartType (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::Part::PartType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance, enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*, char const*, RBX::Part::PartType (RBX::PartInstance::*)() const,
    void (RBX::PartInstance::*)(RBX::Part::PartType const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance, enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*, char const*, RBX::Part::PartType (RBX::PartInstance::*)(),
    void (RBX::PartInstance::*)(RBX::Part::PartType), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance, enum RBX::Part::PartType>::EnumPropDescriptor(
    char const*, char const*, RBX::Part::PartType (RBX::PartInstance::*)(),
    void (RBX::PartInstance::*)(RBX::Part::PartType const&), RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class RBX::PartInstance, enum RBX::Part::PartType>;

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
			else if (*descriptor == RBX::Decal::prop_Texture || *descriptor == RBX::Decal::prop_Specular ||
			         *descriptor == RBX::Decal::prop_Shiny)
				invalidateMaterial();
		}

		void Texture::onTexturePropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			if (*descriptor == FaceInstance::prop_Face)
				invalidateMesh();
			else if (*descriptor == RBX::Decal::prop_Texture || *descriptor == RBX::Decal::prop_Specular ||
			         *descriptor == RBX::Decal::prop_Shiny)
				invalidateMaterial();
			else if (*descriptor == RBX::Texture::prop_StudsPerTileU || *descriptor == RBX::Texture::prop_StudsPerTileV)
				invalidateMesh();
		}
	}
}

template class RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>;
template class std::_Vector_const_iterator<RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>*,
    std::allocator<RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>*> >;
template class std::_Vector_iterator<RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>*,
    std::allocator<RBX::Listener<RBX::PartInstance, RBX::CanAggregateChanged>*> >;

namespace RBX
{
	namespace ViewNew
	{
		Part::Part(const boost::shared_ptr<PartInstance>& partInstance, ViewBase* view)
		    : PartChunk(0.0f, partInstance, view)
		{
			if (partInstance->getCanAggregate())
			{
				view->sceneManager->setSleeping(this, true);
				if (getSortValue() < 1.0f)
					setSortValue(0.0f);
			}
			else if (getSortValue() < 0.5f)
				setSortValue(0.5f);
			if (partInstance)
				partInstance->Notifier<PartInstance, CanAggregateChanged>::addListener(this);
			connection =
			    PartInstance::event_OutfitChanged.connect(partInstance.get(), boost::bind(&Part::invalidate, this), 10);
			invalidateMesh();
			invalidateMaterial();
		}
	}
}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

namespace RBX
{
	// 004e7ed0 (instance for boost::bind(&PartChunk::onChildAdded, this, _1), called by the PartChunk ctor 004eaae0).
	// INFERRED: body of the template the profile v8tree/Instance.h only declares; the shape follows that header's
	// visitDescendents (read the copy-on-write children, end before begin) without the recursion.
	template<class Function>
	void Instance::visitChildren(Function function) const
	{
		if (children)
		{
			boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > c = children.read();
			std::vector<boost::shared_ptr<Instance> >::const_iterator end = c->end();
			std::vector<boost::shared_ptr<Instance> >::const_iterator iter = c->begin();
			for (; iter != end; iter++)
				function(*iter);
		}
	}

	namespace ViewNew
	{
		void PartChunk::onAncestorChanged(boost::shared_ptr<Instance> ancestor)
		{
			Workspace* workspace = Workspace::findWorkspace(partInstance.get());
			Instance* parent;

			if (workspace == NULL || (workspace != (parent = partInstance->getParent()) &&
			                             (parent == NULL || !parent->isDescendentOf(workspace))))
			{
				view->sceneManager->removeModel(this);
			}
		}

		// 004e6630: the same shape on the Texture's own instance (+0xd8).
		void Texture::onTextureAncestorChanged(boost::shared_ptr<Instance> ancestor)
		{
			Workspace* workspace = Workspace::findWorkspace(decal.get());
			Instance* parent;

			if (workspace == NULL ||
			    (workspace != (parent = decal->getParent()) && (parent == NULL || !parent->isDescendentOf(workspace))))
			{
				view->sceneManager->removeModel(this);
			}
		}

		void PartChunk::invalidateMesh()
		{
			if (partInstance)
			{
				mesh = NULL;
				view->sceneManager->invalidateModel(this, partInstance->getCanAggregate());
				if (!partInstance->getCanAggregate())
				{
					if (getSortValue() < 0.5f)
						setSortValue(0.5f);
				}
				else if (getSortValue() < 1.0f)
					setSortValue(0.0f);
			}
		}

		void PartChunk::invalidateMaterial()
		{
			if (partInstance)
			{
				material = NULL;
				materialInvalid = true;
				view->sceneManager->invalidateModel(this, partInstance->getCanAggregate());
				if (!partInstance->getCanAggregate())
				{
					if (getSortValue() < 0.5f)
						setSortValue(0.5f);
				}
				else if (getSortValue() < 1.0f)
					setSortValue(0.0f);
			}
		}

		void PartChunk::onPropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			if (descriptor == &PartInstance::prop_Size)
			{
				invalidateMesh();
				invalidateMaterial();
			}
			else if (descriptor == &PartInstance::prop_Transparency)
				invalidateMaterial();
			else if (descriptor == &PartInstance::prop_shapeXml)
				invalidateMesh();
			else if (Surfaces::isSurfaceDescriptor(*descriptor))
				invalidateMesh();
			else if (descriptor == &PartInstance::prop_RenderImportance)
			{
				setSortValue(partInstance->getRenderImportance());
				if (!partInstance->getCanAggregate())
				{
					if (getSortValue() < 0.5f)
						setSortValue(0.5f);
				}
				else if (getSortValue() < 1.0f)
					setSortValue(0.0f);
			}
		}

		PartChunk::PartChunk(float polygonOffset, const boost::shared_ptr<PartInstance>& partInstance, ViewBase* view)
		    : RenderBase::Chunk(polygonOffset),
		      partInstance(partInstance),
		      view(view),
		      materialInvalid(true),
		      specialShape(NULL)
		{
			view->sceneManager->addModel(this);
			childAddedConnection = Instance::event_childAdded.connect(
			    partInstance.get(), boost::bind(&PartChunk::onChildAdded, this, _1), 10);
			childRemovedConnection = Instance::event_childRemoved.connect(
			    partInstance.get(), boost::bind(&PartChunk::onChildRemoved, this, _1), 10);
			ancestorChangedConnection = Instance::event_ancestryChanged.connect(
			    partInstance.get(), boost::bind(&PartChunk::onAncestorChanged, this, _1), 10);
			propertyChangedConnection = Instance::event_propertyChanged.connect(
			    partInstance.get(), boost::bind(&PartChunk::onPropertyChanged, this, _1), 10);
			if (partInstance)
				partInstance->visitChildren(boost::bind(&PartChunk::onChildAdded, this, _1));
		}

		Decal::Decal(RBX::Decal* decal, PartInstance* partInstance, ViewBase* view)
		    : PartChunk(-0.2f, shared_from(partInstance), view),
		      decal(shared_from(decal))
		{
			decalAncestorChangedConnection = Instance::event_ancestryChanged.connect(
			    decal, boost::bind(&Decal::onDecalAncestorChanged, this, _1), 10);
			decalPropertyChangedConnection = Instance::event_propertyChanged.connect(
			    decal, boost::bind(&Decal::onDecalPropertyChanged, this, _1), 10);
		}

		Texture::Texture(RBX::Texture* decal, PartInstance* partInstance, ViewBase* view)
		    : PartChunk(-0.1f, shared_from(partInstance), view),
		      decal(shared_from(decal))
		{
			textureAncestorChangedConnection = Instance::event_ancestryChanged.connect(
			    decal, boost::bind(&Texture::onTextureAncestorChanged, this, _1), 10);
			texturePropertyChangedConnection = Instance::event_propertyChanged.connect(
			    decal, boost::bind(&Texture::onTexturePropertyChanged, this, _1), 10);
		}

		void PartChunk::onSpecialShapeChanged()
		{
			invalidateMesh();
			invalidateMaterial();
		}

		// 004e83b0: the 2008 Decal version re-parents the chunk (shared_from of the decal's PartInstance parent) and refreshes
		// it while the decal stays in the Workspace (calls 005a3380, __RTDynamicCast to PartInstance, 00618a40, 00422ae0 twice).
		void Decal::onDecalAncestorChanged(boost::shared_ptr<Instance> ancestor)
		{
			if (decal)
			{
				Workspace* workspace = Workspace::findWorkspace(decal.get());
				partInstance = shared_from(dynamic_cast<PartInstance*>(decal->getParent()));
				if (workspace && decal->isDescendentOf(workspace))
				{
					invalidateMaterial();
					invalidateMesh();
				}
				if (!workspace || !decal->isDescendentOf(workspace))
					view->sceneManager->removeModel(this);
			}
		}

		// then invalidateMesh 004e6740 / invalidateMaterial 004e68b0).
		void PartChunk::onChildAdded(boost::shared_ptr<Instance> child)
		{
			SpecialShape* specialShape = dynamic_cast<SpecialShape*>(child.get());

			if (specialShape != NULL)
			{
				this->specialShape = specialShape;

				shapePropertyChangedConnection = Instance::event_propertyChanged.connect(
				    specialShape, boost::bind(&PartChunk::onSpecialShapeChanged, this), 10);

				invalidateMesh();
			}

			if (dynamic_cast<RBX::Decal*>(child.get()))
			{
				invalidateMesh();
				invalidateMaterial();
			}
		}
	}
}

// unit). This conversion copy is kept out of the build and reported for retirement; the Ogre include path above
// (as ViewNewPartChunk.cpp uses) fixes the C1083 OgreMaterial.h failure of RenderLib/Material2008.h.
#if defined(PARTCHUNK_CONVERSION_COPY_ENABLED)
// 004e6b50

G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> RBX::ViewNew::PartChunk::getMesh()
{
	if (mesh.isNull())
		updateMesh();

	return mesh;
}
#endif

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

namespace RBX
{
	namespace ViewNew
	{
		void PartChunk::onChildRemoved(boost::shared_ptr<Instance> child)
		{
			if (child.get() == specialShape)
			{
				shapePropertyChangedConnection.disconnect();
				specialShape = NULL;
				invalidateMesh();
			}
		}

		PartChunk::~PartChunk() {}
	}
}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
// INFERRED: inline accessors from 004f0390 and 004f0605; Mesh member access from 004f0511.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/FileMesh.h"

namespace RBX
{
	namespace ViewNew
	{
		static inline float maxf(float a, float b)
		{
			return a > b ? a : b;
		}

		void Decal::updateMesh()
		{
			if (!partInstance)
				return;
			G3D::Vector3 size = partInstance->getPartSizeXml();
			if (specialShape)
			{
				const G3D::Vector3& scale = specialShape->getScale();
				size.x = scale.x * size.x;
				size.y = scale.y * size.y;
				size.z = scale.z * size.z;
			}
			if (!specialShape)
			{
				switch (partInstance->getPartType())
				{
				case 0:
					mesh = SphereMesh::createDecal(size, decal->getFace());
					break;
				case 1:
					mesh = PBBMesh::createDecal(size, decal->getFace());
					break;
				case 2:
					mesh = CylinderAlongXMesh::createDecal(size, decal->getFace());
					break;
				}
			}
			else
			{
				switch (specialShape->getMeshType())
				{
				case 2:
					mesh = WedgeMesh::createDecal(size, decal->getFace());
					break;
				case 0:
					mesh = HeadMesh::createDecal(size, decal->getFace());
					break;
				case 1:
					mesh = TorsoMesh::createDecal(size, decal->getFace());
					break;
				case 3:
					mesh = SphereMesh::createDecal(size, decal->getFace());
					break;
				case 4:
					mesh = CylinderAlongXMesh::createDecal(size, decal->getFace());
					break;
				case 6:
					mesh = PBBMesh::createDecal(size, decal->getFace());
					break;
				}
			}
			float s2 = (float)sqrt(2.0);
			float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
			float d = s2 * maxf(maxf(ax, ay), az);
			radius = d * 0.5f;
			if (mesh.getPointer())
				mesh->meshKind = 4;
		}

		void Texture::updateMesh()
		{
			if (!partInstance)
				return;
			G3D::Vector3 size = partInstance->getPartSizeXml();
			if (specialShape)
			{
				const G3D::Vector3& scale = specialShape->getScale();
				size.x = scale.x * size.x;
				size.y = scale.y * size.y;
				size.z = scale.z * size.z;
			}
			if (!specialShape)
			{
				switch (partInstance->getPartType())
				{
				case 0:
					mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 1:
					mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 2:
					mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				}
			}
			else
			{
				switch (specialShape->getMeshType())
				{
				case 2:
					mesh = WedgeMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 0:
					mesh = HeadMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 1:
					mesh = TorsoMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 3:
					mesh = SphereMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 4:
					mesh = CylinderAlongXMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				case 6:
					mesh = PBBMesh::createTexture(size, decal->getFace(), decal->getStudsPerTile());
					break;
				}
			}
			float s2 = (float)sqrt(2.0);
			float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
			float d = s2 * maxf(maxf(ax, ay), az);
			radius = d * 0.5f;
		}
	}
}

// INFERRED: descriptive helper/global names, target calls 00551730/00551920 and float relocation.
extern RBX::RenderBase::MaterialBase* createPartMaterial();
// INFERRED: original Decal::getMaterial reads writable global 0x009326f8 (confirmed by original data-reference scan).

namespace RBX
{
	namespace ViewNew
	{
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Texture::getMaterial()
		{
			ContentProvider::Status status;
			try
			{
				if (materialInvalid)
				{
					std::string filename;
					if ((ServiceProvider::find<ContentProvider>(partInstance.get())
					            ->requestContentFile(decal->getTexture(), &status, filename),
					        status == 1))
					{
						material = createPartMaterial();
						TextureProxyBase* texture = createPartTexture(view->textureManager.get(), filename, true);
						// INFERRED: original loads PartInstance +0x328; semantic field name unconfirmed.
						float transparency = partInstance->getAlphaModifier();
						material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, decal->getSpecular(),
						    decal->getShiny(), 0.0f, 1.0f - transparency);
						texture->setFloatProperty(g_009326f8);
						materialInvalid = false;
					}
				}
			}
			catch (...)
			{
			}
			return material;
		}

		// Cube-net tables for the clothing textures (ViewNewPartMesh.cpp)
		extern const float atlasRects[72];
		extern const int torsoIndices[6], leftArmIndices[6], rightArmIndices[6], leftLegIndices[6], rightLegIndices[6];
		extern const int torsoFlags[6], leftArmFlags[6], rightArmFlags[6], leftLegFlags[6], rightLegFlags[6];
		G3D::ReferenceCountedPointer<RenderBase::Mesh> createSpecialBrick(
		    const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color, const int* indices,
		    const float* rectangles, const int* flags, float margin);

		static inline RenderSurfaceType renderSurfaceType(SurfaceType type)
		{
			switch (type)
			{
			case STUDS:
				return static_cast<RenderSurfaceType>(1);
			case INLET:
				return static_cast<RenderSurfaceType>(2);
			case WELD:
				return static_cast<RenderSurfaceType>(3);
			case GLUE:
				return static_cast<RenderSurfaceType>(4);
			default:
				return static_cast<RenderSurfaceType>(0);
			}
		}

		static inline void setSurfaceType(RenderSurfaceTypes& types, NormalId id, int type)
		{
			types.data = (types.data & static_cast<unsigned short>(~(7u << (3 * id)))) | (type << (3 * id));
		}

		// 004ef930
		void Part::updateMesh()
		{
			RenderSurfaceTypes surfaces;
			setSurfaceType(surfaces, NORM_X, renderSurfaceType(partInstance->getSurfaces()[NORM_X].getSurfaceType()));
			setSurfaceType(surfaces, NORM_Y, renderSurfaceType(partInstance->getSurfaces()[NORM_Y].getSurfaceType()));
			setSurfaceType(surfaces, NORM_Z, renderSurfaceType(partInstance->getSurfaces()[NORM_Z].getSurfaceType()));
			setSurfaceType(
			    surfaces, NORM_X_NEG, renderSurfaceType(partInstance->getSurfaces()[NORM_X_NEG].getSurfaceType()));
			setSurfaceType(
			    surfaces, NORM_Y_NEG, renderSurfaceType(partInstance->getSurfaces()[NORM_Y_NEG].getSurfaceType()));
			setSurfaceType(
			    surfaces, NORM_Z_NEG, renderSurfaceType(partInstance->getSurfaces()[NORM_Z_NEG].getSurfaceType()));
			G3D::Vector3 size = partInstance->getPartSizeXml();

			if (usesMegaTexture())
			{
				Instance* parent = partInstance->getParent();
				Clothing* modifier = NULL;
				Humanoid* humanoid = NULL;
				if (parent)
				{
					ModelInstance* model = dynamic_cast<ModelInstance*>(parent);
					modifier = model ? model->findModifierOfType<Clothing>() : NULL;
					humanoid = Humanoid::modelIsCharacter(parent);
				}
				if (!modifier || !humanoid)
				{
					mesh = BrickMesh::create(size, surfaces, partInstance->getColor());
				}
				else
				{
					ContentId pants, shirt;
					if (parent->children)
					{
						std::vector<boost::shared_ptr<Instance> >::const_iterator end = parent->children->end();
						for (std::vector<boost::shared_ptr<Instance> >::const_iterator it = parent->children->begin();
						    it != end; ++it)
						{
							if (Clothing* clothing = dynamic_cast<Clothing*>(it->get()))
							{
								if (pants.isNull() && !clothing->getOutfit1().isNull())
									pants = clothing->getOutfit1();
								if (shirt.isNull() && !clothing->getOutfit2().isNull())
									shirt = clothing->getOutfit2();
							}
						}
					}
					if ((partInstance.get() == humanoid->getTorso() && (!pants.isNull() || !shirt.isNull())) ||
					    (partInstance.get() == humanoid->getLeftArm() && !shirt.isNull()) ||
					    (partInstance.get() == humanoid->getRightArm() && !shirt.isNull()) ||
					    (partInstance.get() == humanoid->getLeftLeg() && !pants.isNull()) ||
					    (partInstance.get() == humanoid->getRightLeg() && !pants.isNull()))
					{
						RenderSurfaceTypes noSurfaces;
						if (partInstance.get() == humanoid->getTorso())
							mesh = createSpecialBrick(size, noSurfaces, partInstance->getColor(), torsoIndices,
							    atlasRects, torsoFlags, 0.0063725486397743225f);
						else if (partInstance.get() == humanoid->getLeftArm())
							mesh = createSpecialBrick(size, noSurfaces, partInstance->getColor(), leftArmIndices,
							    atlasRects, leftArmFlags, 0.0063725486397743225f);
						else if (partInstance.get() == humanoid->getRightArm())
							mesh = createSpecialBrick(size, noSurfaces, partInstance->getColor(), rightArmIndices,
							    atlasRects, rightArmFlags, 0.0063725486397743225f);
						else if (partInstance.get() == humanoid->getLeftLeg())
							mesh = createSpecialBrick(size, noSurfaces, partInstance->getColor(), leftLegIndices,
							    atlasRects, leftLegFlags, 0.0063725486397743225f);
						else if (partInstance.get() == humanoid->getRightLeg())
							mesh = createSpecialBrick(size, noSurfaces, partInstance->getColor(), rightLegIndices,
							    atlasRects, rightLegFlags, 0.0063725486397743225f);
					}
					else
					{
						mesh = BrickMesh::create(size, surfaces, partInstance->getColor());
					}
				}
			}
			else if (!specialShape)
			{
				switch (partInstance->getPartType())
				{
				case 0:
					mesh = SphereMesh::create(size, surfaces);
					break;
				case 1:
					mesh = PBBMesh::create(size, surfaces);
					break;
				case 2:
					mesh = CylinderAlongXMesh::create(size, surfaces);
					break;
				}
			}
			else
			{
				size.x = specialShape->getScale().x * size.x;
				size.y = specialShape->getScale().y * size.y;
				size.z = specialShape->getScale().z * size.z;
				switch (specialShape->getMeshType())
				{
				case SpecialShape::WEDGE_MESH:
					mesh = WedgeMesh::create(size, surfaces);
					break;
				case SpecialShape::HEAD_MESH:
					mesh = HeadMesh::create(size, surfaces);
					break;
				case SpecialShape::TORSO_MESH:
					mesh = TorsoMesh::create(size, surfaces);
					break;
				case SpecialShape::SPHERE_MESH:
					mesh = SphereMesh::create(size, surfaces);
					break;
				case SpecialShape::CYLINDER_MESH:
					mesh = CylinderAlongXMesh::create(size, surfaces);
					break;
				case SpecialShape::BRICK_MESH:
					mesh = PBBMesh::create(size, surfaces);
					break;
				case SpecialShape::FILE_MESH:
					mesh = FileMesh::create(ServiceProvider::create<ContentProvider>(partInstance.get()),
					    specialShape->getScale(), specialShape->getMeshId());
					break;
				}
			}

			float sqrt2 = (float)sqrt(2.0);
			float x = (float)fabs(size.x);
			float y = (float)fabs(size.y);
			float z = (float)fabs(size.z);
			radius = maxf(maxf(x, y), z) * sqrt2 * 0.5f;
		}
	}
}
