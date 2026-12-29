// Part.cpp
// Render chunks for parts, decals and textures that rebuild as their instances change.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define CHUNK_HEADER_INLINES_SORT_VALUE

// The file-mesh-provider NativeContentProvider.h copy wraps ContentRequest in the RBX_CONTENT_REQUEST_DEFINED guard
// that util/ContentProvider.h also uses, so whichever header comes first defines it once (no per-source workaround).
#include "util/NativeContentProvider.h"
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase.h"
#include "RenderLib/Material.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/custommesh.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Workspace.h"
#include "rbxview/TextureProxyFactory.h"
#include "rbxview/ViewNewPartMeshTables.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/FileMesh.h"
#include "v8tree/ServiceFind.h"

// INFERRED: helper and global names (00551920, 005ef840, global 00972878). 00551730 is
// RenderBase::createMaterial.

extern std::string migrateAtlas(std::string, const RBX::Name&, bool, float);
// INFERRED name: float 009326f8 scaling clothing textures, halved by createRenderer on low video memory.
extern "C" float g_textureDetailFactor;
// INFERRED name: empty-material RCP, .bss 00972878.
G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase> emptyPartMaterial;

namespace RBX
{
	namespace ViewNew
	{
		// Returns the part's render material, rebuilding it when invalidated.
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
								bool pantsPart = !pants.isNull() &&
								    (partInstance.get() == humanoid->getLeftLeg() ||
								        partInstance.get() == humanoid->getRightLeg() ||
								        partInstance.get() == humanoid->getTorso());
								bool shirtPart = !shirt.isNull() &&
								    (partInstance.get() == humanoid->getLeftArm() ||
								        partInstance.get() == humanoid->getRightArm() ||
								        partInstance.get() == humanoid->getTorso());
								RequestResult pantsStatus = Succeeded, shirtStatus = Succeeded;
								if (pantsPart || shirtPart)
								{
									material = NULL;
									if (pantsPart)
									{
										ServiceProvider::create<ContentProvider>(partInstance.get())
										    ->requestContentFile(pants, pantsStatus, filename);
										if (pantsStatus == Succeeded)
										{
											std::string composed =
											    migrateAtlas(filename, pants.mimeType(), false, 1.0f);
											material = RenderBase::createMaterial();
											material->appendLevel(TextureProxyBaseRef(NULL), color, 0.9f, 50.0f,
											    partInstance->getReflectance(), partInstance->alpha());
											TextureProxyBase* texture =
											    createPartTexture(view->textureManager.get(), composed, false);
											material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE,
											    0.9f, 50.0f, partInstance->getReflectance(),
											    partInstance->alpha() + 0.001f);
											texture->setFloatProperty(g_textureDetailFactor);
											if (shirt.isNull() || partInstance.get() != humanoid->getTorso())
												materialInvalid = false;
										}
									}
									if (shirtPart)
									{
										ServiceProvider::create<ContentProvider>(partInstance.get())
										    ->requestContentFile(shirt, shirtStatus, filename);
										if (shirtStatus == Succeeded)
										{
											do
											{
												std::string composed =
												    migrateAtlas(filename, shirt.mimeType(), false, 1.0f);
												if (humanoid->getTorso() == partInstance.get() &&
												    material.notNull() && material.notNull())
												{
													TextureProxyBase* texture = createPartTexture(
													    view->textureManager.get(), composed, false);
													material->appendLevel(TextureProxyBaseRef(texture),
													    G3D::Color3::WHITE, 0.9f, 50.0f,
													    partInstance->getReflectance(),
													    partInstance->alpha() + 0.002f);
													texture->setFloatProperty(g_textureDetailFactor);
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
													texture->setFloatProperty(g_textureDetailFactor);
												}
												materialInvalid = false;
											} while (false);
										}
									}
								}
								if (!materialInvalid)
									return material;
								if ((pantsPart && pantsStatus == Waiting) || (shirtPart && shirtStatus == Waiting))
								{
									if (material != emptyPartMaterial)
										material = emptyPartMaterial.getPointer();
									return material;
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
							RequestResult status;
							failed = (ServiceProvider::create<ContentProvider>(partInstance.get())
							              ->requestContentFile(specialShape->getTextureId(), status, textureFile),
							    status != Succeeded);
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

		// Invalidates mesh or material when a visual property changes.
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

		// True for plain blocks under 30 studs per side, which can use the mega texture.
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

		// Updates the chunk's sleeping state and sort order when clumping changes.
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

		// Invalidates mesh or material when a texture property changes.
		void Texture::onTexturePropertyChanged(const Reflection::PropertyDescriptor* descriptor)
		{
			if (*descriptor == FaceInstance::prop_Face)
				invalidateMesh();
			else if (*descriptor == RBX::Decal::prop_Texture)
				invalidateMaterial();
			else if (*descriptor == RBX::Decal::prop_Specular)
				invalidateMaterial();
			else if (*descriptor == RBX::Decal::prop_Shiny)
				invalidateMaterial();
			else if (*descriptor == RBX::Texture::prop_StudsPerTileU)
				invalidateMesh();
			else if (*descriptor == RBX::Texture::prop_StudsPerTileV)
				invalidateMesh();
		}

		// Creates the part's chunk and sets sleeping and sort order from whether it can clump.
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

		// Removes the chunk once its part leaves the workspace.
		void PartChunk::onAncestorChanged(boost::shared_ptr<Instance> ancestor)
		{
			Workspace* workspace = Workspace::findWorkspace(partInstance.get());
			Instance* parent;

			if (workspace == NULL ||
			    (workspace != (parent = partInstance->getParent()) &&
			        (parent == NULL || !parent->isDescendentOf(workspace))))
			{
				view->sceneManager->removeModel(this);
			}
		}

		// Same shape as above, on the Texture's own instance (+0xd8).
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

		// Returns the mesh, building it first if needed.
		G3D::ReferenceCountedPointer<RenderBase::Mesh> PartChunk::getMesh()
		{
			if (mesh.isNull())
				updateMesh();
			return mesh;
		}

		// Discards the mesh so the scene rebuilds it.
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

		// Discards the material so the scene rebuilds it.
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

		// Invalidates mesh, material or position depending on which part property changed.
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

		// Adds the chunk to the scene and subscribes to the part's events.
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

		// Creates a texture overlay chunk and watches the texture instance.
		Texture::Texture(RBX::Texture* decal, PartInstance* partInstance, ViewBase* view)
		    : PartChunk(-0.1f, shared_from(partInstance), view), decal(shared_from(decal))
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

		void Decal::onDecalAncestorChanged(boost::shared_ptr<Instance> ancestor)
		{
			if (!decal)
				return;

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

		// Drops the special shape mesh when that child is removed.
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

// INFERRED: inline accessors from 004f0390 and 004f0605; Mesh member access from 004f0511.

		static inline float maxf(float a, float b)
		{
			return a > b ? a : b;
		}

		// Builds the decal's mesh on its face of the part.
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
			float s2 = static_cast<float>(sqrt(2.0));
			float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
			float d = s2 * maxf(maxf(ax, ay), az);
			radius = d * 0.5f;
			if (mesh.getPointer())
				mesh->meshKind = 4;
		}

		// Builds the tiled texture mesh on its face of the part.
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
			float s2 = static_cast<float>(sqrt(2.0));
			float ax = fabs(size.x), ay = fabs(size.y), az = fabs(size.z);
			float d = s2 * maxf(maxf(ax, ay), az);
			radius = d * 0.5f;
		}

		// Loads the texture content and builds its material when invalid.
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> Texture::getMaterial()
		{
			RequestResult status;
			try
			{
				if (materialInvalid)
				{
					std::string filename;
					if ((ServiceProvider::create<ContentProvider>(partInstance.get())
					            ->requestContentFile(decal->getTexture(), status, filename),
					        status == Succeeded))
					{
						material = RenderBase::createMaterial();
						TextureProxyBase* texture = createPartTexture(view->textureManager.get(), filename, true);
						// INFERRED: original loads PartInstance +0x328; semantic field name unconfirmed.
						float transparency = partInstance->getAlphaModifier();
						material->appendLevel(TextureProxyBaseRef(texture), G3D::Color3::WHITE, decal->getSpecular(),
						    decal->getShiny(), 0.0f, 1.0f - transparency);
						texture->setFloatProperty(g_textureDetailFactor);
						materialInvalid = false;
					}
				}
			}
			catch (...)
			{
			}
			return material;
		}

		Texture::~Texture() {}

		// Cube-net tables for the clothing textures
		G3D::ReferenceCountedPointer<RenderBase::Mesh> createSpecialBrick(const G3D::Vector3& size,
		    RenderSurfaceTypes surfaceTypes, BrickColor color, const int* indices, const float* rectangles,
		    const int* flags, float margin);

		// Maps a surface type to its render surface type.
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

		// Rebuilds the part's render mesh from its shape, size and surface types.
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

			float sqrt2 = static_cast<float>(sqrt(2.0));
			float x = static_cast<float>(fabs(size.x));
			float y = static_cast<float>(fabs(size.y));
			float z = static_cast<float>(fabs(size.z));
			radius = maxf(maxf(x, y), z) * sqrt2 * 0.5f;
		}
	}
}

#include <boost/thread/once.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include "ViewNew/MaterialFactory.h"

namespace RBX
{
	namespace RenderBase
	{
		MaterialBase* createMaterial();
	}

	namespace ViewNew
	{
		MaterialFactory::~MaterialFactory() {}

		// Orders attributes by color, transparency, then reflectance for use as a map key.
		bool MaterialFactory::Attributes::operator<(const Attributes& other) const
		{
			if (color < other.color)
				return true;
			if (color > other.color)
				return false;
			if (transparency < other.transparency)
				return true;
			if (transparency > other.transparency)
				return false;
			return reflectance < other.reflectance;
		}

		static float specular = 0.9f;
		static float shiny = 50.0f;

		namespace
		{
			typedef std::map<MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RenderBase::MaterialBase> >
			    Database;

			struct Databases
			{
				Database database;
				Database megaDatabase;
				boost::recursive_mutex mutex;
			};

			Databases* databases;
			boost::once_flag databasesFlag = BOOST_ONCE_INIT;

			void initDatabases()
			{
				databases = new Databases;
			}
		}

		G3D::ReferenceCountedPointer<TextureProxyBase> MaterialFactory::getSurfacesTexture(G3D::Color3 tint)
		{
			TextureProxyBaseRef base;
			return surfacesTexture->shade(tint, base);
		}

		// Returns the cached mega-texture material for these attributes, ignoring color.
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMegaMaterial(Attributes attributes)
		{
			boost::call_once(initDatabases, databasesFlag);
			Databases* d = databases;
			boost::recursive_mutex::scoped_lock lock(d->mutex);

			Attributes filteredAttributes = {BrickColor::legoGray(), attributes.transparency, attributes.reflectance};

			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
			Database::iterator iter = d->megaDatabase.find(filteredAttributes);
			if (iter != d->megaDatabase.end())
				result = iter->second.createStrongPtr();

			if (result.isNull())
			{
				result = RenderBase::createMaterial();
				// INFERRED: the 2008 body reads the filtered copy (004f1b98 / 004f1bc5 load +0x30 / +0x34, not the
				// arguments).
				if (filteredAttributes.transparency == 1.0f)
				{
					result->appendEmptyLevel();
				}
				else
				{
					result->appendLevel(megaTexture, G3D::Color3::white(), specular, shiny,
					    filteredAttributes.reflectance, filteredAttributes.transparency);
				}
				d->megaDatabase[filteredAttributes] = result;
			}

			return result;
		}

		// Returns the cached material for these attributes, creating it if needed.
		G3D::ReferenceCountedPointer<RenderBase::MaterialBase> MaterialFactory::getMaterial(Attributes attributes)
		{
			boost::call_once(initDatabases, databasesFlag);
			Databases* d = databases;
			boost::recursive_mutex::scoped_lock lock(d->mutex);

			G3D::ReferenceCountedPointer<RenderBase::MaterialBase> result;
			Database::iterator iter = d->database.find(attributes);
			if (iter != d->database.end())
				result = iter->second.createStrongPtr();

			if (result.isNull())
			{
				G3D::Color3 color3 = attributes.color.color3();
				G3D::ReferenceCountedPointer<TextureProxyBase> texture = getSurfacesTexture(color3);

				result = RenderBase::createMaterial();
				if (attributes.transparency == 1.0f)
				{
					result->appendEmptyLevel();
				}
				else
				{
					result->appendLevel(
					    texture, G3D::Color3::WHITE, specular, shiny, attributes.reflectance, attributes.transparency);
				}
				d->database[attributes] = result;
			}

			return result;
		}
	}
}
