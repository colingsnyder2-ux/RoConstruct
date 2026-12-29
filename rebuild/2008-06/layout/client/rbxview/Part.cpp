// Part.cpp
// ViewNew part rendering, ViewRbxGfx, and physics kernel GeoPair/Point.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define CHUNK_HEADER_INLINES_SORT_VALUE

#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Workspace.h"
#include "RenderLib/TextureProxy.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/BrickMesh.h"
#include "v8tree/ServiceFind.h"
#include "OgreRbx/OgreException.h"
#include "RenderLib/RenderSceneNew.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Lighting.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/RbxSceneManager.h"
#include "v8datamodel/Sky.h"
#include <OgreMaterialManager.h>
#include <OgreLogManager.h>
#include "rbxview/ViewG3D.h"
#include "ViewNew/QuadVolumeFace.h"
// The file-mesh-provider NativeContentProvider.h copy wraps ContentRequest in the RBX_CONTENT_REQUEST_DEFINED guard
// that util/ContentProvider.h also uses, so whichever header comes first defines it once (no per-source workaround).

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

static const char* const imageExtensions[] = {"JPG", "BMP", "TGA", "PCX", "ICO", "PNG", "PPM", "PPM"};
static const char materialTemplate[] =
	"material %s\n{\n\ttechnique\n\t{\n\t\tpass\n\t\t{\n\t\t\tlighting off\n\t\t\tdepth_write "
	"off\n\t\t\ttexture_unit\n\t\t\t{\n\t\t\t\tcubic_texture %s %s %s %s %s %s separateUV\n\t\t\t\ttex_address_mode "
	"clamp\n\t\t\t}\n\t\t}\n\t}\n}\n";

// Sets the skybox textures from Lighting's Sky or the default sky.
void RBX::ViewNew::ViewRbxGfx::updateSkybox(Ogre::VisualEngine* engine)
{
	std::string filenames[6];
	DataModel* context = dataModel.get();
	Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(context));
	ContentId up, left, right, back, front, down;
	if (!lighting->sky.get())
	{
		up = ContentId::fromAssets("Sky\\null_plainsky512_up.jpg");
		left = ContentId::fromAssets("Sky\\null_plainsky512_lf.jpg");
		right = ContentId::fromAssets("Sky\\null_plainsky512_rt.jpg");
		back = ContentId::fromAssets("Sky\\null_plainsky512_bk.jpg");
		front = ContentId::fromAssets("Sky\\null_plainsky512_ft.jpg");
		down = ContentId::fromAssets("Sky\\null_plainsky512_dn.jpg");
	}
	else
	{
		up = lighting->sky->skyUp;
		down = lighting->sky->skyDn;
		left = lighting->sky->skyLf;
		right = lighting->sky->skyRt;
		front = lighting->sky->skyFt;
		back = lighting->sky->skyBk;
	}
	try
	{
		filenames[0] =
		    ServiceProvider::create<ContentProvider>(static_cast<ServiceProvider*>(dataModel.get()))->getFile(front);
		filenames[1] =
		    ServiceProvider::create<ContentProvider>(static_cast<ServiceProvider*>(dataModel.get()))->getFile(back);
		filenames[2] =
		    ServiceProvider::create<ContentProvider>(static_cast<ServiceProvider*>(dataModel.get()))->getFile(left);
		filenames[3] =
		    ServiceProvider::create<ContentProvider>(static_cast<ServiceProvider*>(dataModel.get()))->getFile(right);
		filenames[4] =
		    ServiceProvider::create<ContentProvider>(static_cast<ServiceProvider*>(dataModel.get()))->getFile(up);
		filenames[5] =
		    ServiceProvider::create<ContentProvider>(static_cast<ServiceProvider*>(dataModel.get()))->getFile(down);
	}
	catch (...)
	{
		filenames[0] = LDraw2Lua::resolveMapPath("Sky\\null_plainsky512_ft.jpg");
		filenames[1] = LDraw2Lua::resolveMapPath("Sky\\null_plainsky512_bk.jpg");
		filenames[2] = LDraw2Lua::resolveMapPath("Sky\\null_plainsky512_lf.jpg");
		filenames[3] = LDraw2Lua::resolveMapPath("Sky\\null_plainsky512_rt.jpg");
		filenames[4] = LDraw2Lua::resolveMapPath("Sky\\null_plainsky512_up.jpg");
		filenames[5] = LDraw2Lua::resolveMapPath("Sky\\null_plainsky512_dn.jpg");
	}
	std::string originalNames[6];
	std::string basename, directory;
	Ogre::StringUtil::splitFilename(filenames[0], basename, directory);
	if (basename.find(".") == std::string::npos)
	{
		G3D::GImage::Format format = G3D::GImage::resolveFormat(filenames[0]);
		std::string extension;
		if (format >= 0 && format < sizeof(imageExtensions) / sizeof(imageExtensions[0]))
			extension = std::string(".") + imageExtensions[format];
		else
			extension = ".raw";
		for (int i = 0; i < 6; ++i)
		{
			originalNames[i] = filenames[i] + extension;
			MoveFileExA(filenames[i].c_str(), originalNames[i].c_str(), MOVEFILE_REPLACE_EXISTING);
			filenames[i] = originalNames[i];
		}
	}
	std::string shortNames[6];
	char shortPath[1024];
	for (int i = 0; i < 6; ++i)
	{
		GetShortPathNameA(filenames[i].c_str(), shortPath, sizeof(shortPath));
		shortNames[i] = shortPath;
	}
	std::string materialName = "rbxskybox" + engine->getSceneManager()->getName();
	char materialText[2048];
	_snprintf(materialText, sizeof(materialText), materialTemplate, materialName.c_str(), shortNames[1].c_str(),
	    shortNames[0].c_str(), shortNames[2].c_str(), shortNames[3].c_str(), shortNames[4].c_str(),
	    shortNames[5].c_str());
	Ogre::DataStreamPtr stream(new Ogre::MemoryDataStream(materialText, strlen(materialText) + 1, false));
	if (Ogre::MaterialManager::getSingleton().resourceExists(materialName))
		Ogre::MaterialManager::getSingleton().remove(materialName);
	try
	{
		Ogre::MaterialManager::getSingleton().parseScript(stream, "General");
		Ogre::MaterialPtr material(Ogre::MaterialManager::getSingleton().getByName(materialName));
		// Writes a string at scene-manager extension +8bbc.
		static_cast<Ogre::RbxSceneManager*>(engine->getSceneManager())->mRbxSkyName =
		    LDraw2Lua::originalAssetFolder() + "Sky\\";
		engine->getSceneManager()->setSkyBox(true, materialName, 2700.0f);
	}
	catch (std::exception& e)
	{
		Ogre::LogManager::getSingleton().logMessage(
		    std::string("RBX error in skybox: ") + e.what(), Ogre::LML_NORMAL, false);
	}
	if (originalNames[0] != "")
	{
		for (int i = 0; i < 6; ++i)
			MoveFileExA(originalNames[i].c_str(), filenames[i].c_str(), MOVEFILE_REPLACE_EXISTING);
	}
}

namespace RBX
{
	namespace ViewNew
	{
		// Creates render chunks for new parts, textures and decals.
		void ViewG3D::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent)
		{
			PartInstance* part = dynamic_cast<PartInstance*>(descendent.get());
			if (part)
			{
				new Part(shared_from(part), this);
			}
			else
			{
				if (PartInstance* parentPart = dynamic_cast<PartInstance*>(descendent->getParent()))
				{
					RBX::Texture* texture = dynamic_cast<RBX::Texture*>(descendent.get());
					if (texture)
					{
						new Texture(texture, parentPart, this);
						return;
					}
				}
				RBX::Decal* decal = dynamic_cast<RBX::Decal*>(descendent.get());
				if (decal)
				{
					new Decal(decal, dynamic_cast<PartInstance*>(decal->getParent()), this);
					return;
				}
			}
		}

		// Sets up the scene, textures, materials and lighting listeners.
		ViewRbxGfx::ViewRbxGfx(boost::shared_ptr<DataModel> dm) : ViewBase(dm), skyValid(false)
		{
			renderLibScene.reset(new RenderNew::RenderScene);
			textureManager.reset(new G3D::TextureManager(0xa00000));
			sceneManager.reset(new RenderBase::SimpleSceneManager(renderLibScene.get()));
			materialFactory.reset(new MaterialFactory(textureManager.get()));
			renderLibScene->setThrottle(0.f, 0.f, false, 0.f);
			Lighting* lighting = ServiceProvider::create<Lighting>(dm.get());
			lightingChangedConnection = Lighting::event_LightingChanged.connect(
			    lighting, boost::bind(&ViewRbxGfx::invalidateLighting, this, _1), 10);
			dm->getWorkspace()->visitDescendents(boost::bind(&ViewRbxGfx::onWorkspaceDescendentAdded, this, _1));
			workspaceDescendentAddedConnection = Instance::event_descendentAdded.connect(
			    dm->getWorkspace(), boost::bind(&ViewRbxGfx::onWorkspaceDescendentAdded, this, _1), 10);
		}

// INFERRED: original relocations 0055d0b0 / 00551920 / 00551a30; descriptive names only.

		// Loads the shared part textures.
		MaterialFactory::MaterialFactory(G3D::TextureManager* textureManager)
		{
			surfacesTexture =
				createPartTexture(textureManager, LDraw2Lua::resolveMapPath("textures\\surfaces.png"), true);
			fileMeshTexture =
				createPartTexture(textureManager, LDraw2Lua::resolveMapPath("textures\\JohnTex.png"), false);
			megaTexture = createStripTexture(textureManager, LDraw2Lua::resolveMapPath("textures\\SurfacesStrip.png"));
		}
	}
}

// Applies skybox and lighting settings if they are stale.
void RBX::ViewNew::ViewRbxGfx::updateLighting(Ogre::VisualEngine* engine)
{
	if (lightingValid)
		return;
	Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
	if (!lighting->hasSky)
		engine->getSceneManager()->setSkyBox(false, "", 5000.0f);
	else if (!skyValid)
	{
		try
		{
			updateSkybox(engine);
			skyValid = true;
		}
		catch (Ogre::Exception& error)
		{
			// Original catch reads the base description without virtual dispatch.
			StandardOut::singleton()->print(
			    MESSAGE_ERROR, "Failed to load sky box. %s", error.Ogre::Exception::getDescription().c_str());
		}
		catch (...)
		{
			StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to load sky box");
		}
	}
	renderLibScene->presetLighting(G3D::ReferenceCountedPointer<G3D::Sky>(), lighting->skyParameters,
	    lighting->ambientTop, lighting->ambientBottom);
	RenderNew::RenderScene* scene = dynamic_cast<RenderNew::RenderScene*>(renderLibScene.get());
	scene->colorClearValue = G3D::Color4(lighting->clearColor);
	scene->shadowColor = G3D::Color4(lighting->shadowColor);
	scene->colorShiftTop = G3D::Color3(lighting->colorShiftTop);
	scene->colorShiftBottom = G3D::Color3(lighting->colorShiftBottom);
	scene->brightness = lighting->brightness;
	scene->ambient = G3D::Color3(lighting->ambient);
	scene->lightingTerm0 = G3D::Vector3(lighting->mainDiffuse.r, lighting->mainDiffuse.g, lighting->mainDiffuse.b);
	scene->lightingTerm1 = G3D::Vector3(lighting->mainSpecular.r, lighting->mainSpecular.g, lighting->mainSpecular.b);
	scene->lightingTerm2 = G3D::Vector3(lighting->fillDiffuse.r, lighting->fillDiffuse.g, lighting->fillDiffuse.b);
	scene->lightingTerm3 = G3D::Vector3(lighting->fillSpecular.r, lighting->fillSpecular.g, lighting->fillSpecular.b);
	scene->lightingTerm4 = G3D::Vector3(lighting->fillScale.r, lighting->fillScale.g, lighting->fillScale.b);
	if (!static_cast<Ogre::RbxSceneManager*>(engine->getSceneManager())->mRbxSky.isNull())
		static_cast<Ogre::RbxSceneManager*>(engine->getSceneManager())
		    ->mRbxSky->setLighting(engine, lighting->skyParameters);
	lightingValid = true;
}

// Template members emitted by this unit.

namespace RBX { namespace ViewNew {
		// Releases the scene and materials and flushes cached meshes.
		ViewRbxGfx::~ViewRbxGfx()
		{
		    sceneManager->clear();
		    renderLibScene.reset();
		    materialFactory.reset();
		    textureManager.reset();
			// call 004b3380 (find; it calls findServiceByClassName 00572a90, and create 004b3870 calls it)
			ServiceProvider::find<Lighting>(dataModel.get());
		    CylinderAlongXMesh::flushCache();
		    SphereMesh::flushCache();
		    PBBMesh::flushCache();
		    BrickMesh::flushCache();
		    WedgeMesh::flushCache();
		    HeadMesh::flushCache();
		    TorsoMesh::flushCache();
		}
} }

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, bool>,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > >
    InvalidateLightingBind;
typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > >
    DescendantAddedBind;

namespace RBX
{
	ViewBase::ViewBase(boost::shared_ptr<DataModel> dataModel) : dataModel(dataModel), lightingValid(false) {}

	ViewBase::~ViewBase() {}

	// boost machinery instantiated for the functor whose typeid the binary names here

	typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, ViewNew::ViewRbxGfx, boost::shared_ptr<Instance> >,
	    boost::_bi::list2<boost::_bi::value<ViewNew::ViewRbxGfx*>, boost::arg<1> > >
	    F;

	namespace ViewNew
	{
		float ViewRbxGfx::getShadingQuality() const
		{
			return renderLibScene->getShadingQuality();
		}

		float ViewRbxGfx::getMeshDetail() const
		{
			return renderLibScene->getMeshDetail();
		}

		void ViewRbxGfx::updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance)
		{
			renderLibScene->setThrottle(shadingQuality, meshDetail, shadows, cameraDistance);
		}

		// Applies the current lighting to the scene without the skybox.
		void ViewRbxGfx::suppressSkybox()
		{
			Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
			renderLibScene->presetLighting(
			    NULL, lighting->getSkyParameters(), lighting->getAmbientTop(), lighting->getAmbientBottom());
			renderLibScene->colorClearValue = lighting->getClearColor();
			dynamic_cast<RenderNew::RenderScene*>(renderLibScene.get())->shadowColor = lighting->getShadowColor();
		}

		Instance* ViewRbxGfx::getWorkspace()
		{
			return dataModel->getWorkspace();
		}

		RenderStats& ViewRbxGfx::getRenderStats()
		{
			return renderLibScene->renderStats;
		}

		void ViewRbxGfx::updateLighting() {}

		// Marks lighting, and optionally the sky, for refresh.
		void ViewRbxGfx::invalidateLighting(bool updateSkybox)
		{
			lightingValid = false;
			if (updateSkybox)
				skyValid = false;
		}
	}
}

// Refreshes lighting and renders the scene from the current camera.
void RBX::ViewNew::ViewRbxGfx::render(G3D::RenderDevice* rd)
{
	// INFERRED: Ogre context passes through the common render-device ABI.
	updateLighting(reinterpret_cast<Ogre::VisualEngine*>(rd));
	renderLibScene->render(rd, dataModel->getWorkspace()->getGCamera());
}

namespace RBX
{
	namespace ViewNew
	{
		// Creates the render scene, texture, scene and material managers, and listens for lighting changes.
		ViewG3D::ViewG3D(boost::shared_ptr<DataModel> dataModel) : ViewBase(dataModel)
		{
			renderLibScene.reset(new Render::RenderScene);
			textureManager.reset(new G3D::TextureManager(10 * 1024 * 1024));
			sceneManager.reset(new RenderBase::AggregatingSceneManager(renderLibScene.get()));
			materialFactory.reset(new MaterialFactory(textureManager.get()));
			renderLibScene->setThrottle(0.f, 0.f, false, 0.f);
			Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
			lightingChangedConnection = Lighting::event_LightingChanged.connect(
			    lighting, boost::bind(&ViewG3D::invalidateLighting, this, _1), 10);
			dataModel->getWorkspace()->visitDescendents(boost::bind(&ViewG3D::onWorkspaceDescendentAdded, this, _1));
			workspaceDescendentAddedConnection = Instance::event_descendentAdded.connect(
			    dataModel->getWorkspace(), boost::bind(&ViewG3D::onWorkspaceDescendentAdded, this, _1), 10);
		}

		// Clears the scene and flushes all the shared mesh caches.
		ViewG3D::~ViewG3D()
		{
			sceneManager->clear();
			ServiceProvider::find<Lighting>(dataModel.get());
			CylinderAlongXMesh::flushCache();
			SphereMesh::flushCache();
			PBBMesh::flushCache();
			BrickMesh::flushCache();
			WedgeMesh::flushCache();
			HeadMesh::flushCache();
			TorsoMesh::flushCache();
		}

		void ViewG3D::suppressSkybox()
		{
			Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
			renderLibScene->presetLighting(
			    NULL, lighting->getSkyParameters(), lighting->getAmbientTop(), lighting->getAmbientBottom());
			sky = NULL;
			renderLibScene->colorClearValue = lighting->getClearColor();
		}

		// Updates lighting and prerender work, then draws the scene from the workspace camera.
		void ViewG3D::render(G3D::RenderDevice* rd)
		{
			updateLighting();
			sceneManager->prerender(0.1f);
			Workspace* workspace = dataModel->getWorkspace();
			RenderBase::RenderSceneBase* scene = renderLibScene.get();
			scene->render(rd, workspace->getGCamera());
		}

		// INFERRED: an always-true inlined temporary keeps a zero register live, as 004dc040 does (xor ebx, ebx).
		struct EmptyD
		{
			int v;
			EmptyD(int x) : v(x) {}
			~EmptyD() {}
			int get() const
			{
				return v;
			}
		};

		float ViewG3D::getShadingQuality() const
		{
			return renderLibScene->getShadingQuality();
		}

		float ViewG3D::getMeshDetail() const
		{
			return renderLibScene->getMeshDetail();
		}

		void ViewG3D::updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance)
		{
			renderLibScene->setThrottle(shadingQuality, meshDetail, shadows, cameraDistance);
		}

		Instance* ViewG3D::getWorkspace()
		{
			return dataModel->getWorkspace();
		}

		RenderStats& ViewG3D::getRenderStats()
		{
			return renderLibScene->renderStats;
		}

		// Rebuilds sky and lights from the Lighting service when marked stale.
		void ViewG3D::updateLighting()
		{
			if (lightingValid)
				return;
			Lighting* lighting = (dataModel && EmptyD(1).get())
			    ? ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()))
			    : NULL;
			if (!lighting->hasSky)
				sky = NULL;
			else if (sky.isNull())
			{
				try
				{
					sky = Sky::getG3DSky(lighting->sky.get());
				}
				catch (G3D::GImage::Error& e)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to load sky box. %s", e.reason.c_str());
				}
				catch (...)
				{
					StandardOut::singleton()->print(MESSAGE_ERROR, "Failed to load sky box");
				}
			}
			renderLibScene->presetLighting(
			    sky, lighting->getSkyParameters(), lighting->getAmbientTop(), lighting->getAmbientBottom());
			renderLibScene->colorClearValue = lighting->getClearColor();
			lightingValid = true;
		}

		// Marks lighting stale, optionally reloading the skybox.
		void ViewG3D::invalidateLighting(bool updateSkybox)
		{
			lightingValid = false;
			if (updateSkybox)
				sky = NULL;
		}
	}

	template class std::vector<G3D::Vector3, std::allocator<G3D::Vector3> >;

	template <class T>
	inline T* w0(T* p)
	{
		return p;
	}

	template <class T>
	inline T* w1(T* p)
	{
		return w0(p);
	}

	template <class T>
	inline T* w2(T* p)
	{
		return w1(p);
	}

	template <class T>
	inline T* w3(T* p)
	{
		return w2(p);
	}

	template <class T>
	inline T* w4(T* p)
	{
		return w3(p);
	}

	template <class T>
	inline T* w5(T* p)
	{
		return w4(p);
	}

	template <class T>
	inline T* w6(T* p)
	{
		return w5(p);
	}

	template <class T>
	inline T* w7(T* p)
	{
		return w6(p);
	}

	template <class T>
	inline T* w8(T* p)
	{
		return w7(p);
	}

	template <class T>
	inline T* w9(T* p)
	{
		return w8(p);
	}

	template <class T>
	inline T* w10(T* p)
	{
		return w9(p);
	}

	template <class T>
	inline T* w11(T* p)
	{
		return w10(p);
	}

	template <class T>
	inline T* w12(T* p)
	{
		return w11(p);
	}

	template <class T>
	inline T* w13(T* p)
	{
		return w12(p);
	}

	template <class T>
	inline T* w14(T* p)
	{
		return w13(p);
	}

	template <class T>
	inline T* w15(T* p)
	{
		return w14(p);
	}

	template <class T>
	inline T* w16(T* p)
	{
		return w15(p);
	}

	template <class T>
	inline T* w17(T* p)
	{
		return w16(p);
	}

	template <class T>
	inline T* w18(T* p)
	{
		return w17(p);
	}

	template <class T>
	inline T* w19(T* p)
	{
		return w18(p);
	}

	template <class T>
	inline T* w20(T* p)
	{
		return w19(p);
	}

	template <class T>
	inline T* w21(T* p)
	{
		return w20(p);
	}

	template <class T>
	inline T* w22(T* p)
	{
		return w21(p);
	}

	template <class T>
	inline T* w23(T* p)
	{
		return w22(p);
	}

	template <class T>
	inline T* w24(T* p)
	{
		return w23(p);
	}

	template <class T>
	inline T* w25(T* p)
	{
		return w24(p);
	}

	template <class T>
	inline T* w26(T* p)
	{
		return w25(p);
	}

	template <class T>
	inline T* w27(T* p)
	{
		return w26(p);
	}

	template <class T>
	inline T* w28(T* p)
	{
		return w27(p);
	}

	template <class T>
	inline T* w29(T* p)
	{
		return w28(p);
	}

	template <class T>
	inline T* w30(T* p)
	{
		return w29(p);
	}

	template <class T>
	inline T* w31(T* p)
	{
		return w30(p);
	}

	template <class T>
	inline T* w32(T* p)
	{
		return w31(p);
	}

	template <class T>
	inline T* w33(T* p)
	{
		return w32(p);
	}

	template <class T>
	inline T* w34(T* p)
	{
		return w33(p);
	}

	template <class T>
	inline T* w35(T* p)
	{
		return w34(p);
	}

	template <class T>
	inline T* w36(T* p)
	{
		return w35(p);
	}

	template <class T>
	inline T* w37(T* p)
	{
		return w36(p);
	}

	template <class T>
	inline T* w38(T* p)
	{
		return w37(p);
	}

	template <class T>
	inline T* w39(T* p)
	{
		return w38(p);
	}

	template <class T>
	inline T* fastDynamicCast(Instance* i)
	{
		return w39(w39(dynamic_cast<T*>(w39(w39(i)))));
	}

	namespace ViewNew
	{
		// Creates render objects for new parts and their textures.
		void ViewRbxGfx::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> instance)
		{
			if (PartInstance* part = fastDynamicCast<PartInstance>(instance.get()))
			{
				new Part(shared_from(part), this);
				return;
			}
			PartInstance* parent = fastDynamicCast<PartInstance>(instance->getParent());
			RBX::Texture* texture;
			if (parent && (texture = fastDynamicCast<RBX::Texture>(instance.get())))
			{
				new Texture(texture, parent, this);
			}
			else if (RBX::Decal* decal = fastDynamicCast<RBX::Decal>(instance.get()))
			{
				new Decal(decal, dynamic_cast<PartInstance*>(decal->getParent()), this);
			}
		}

		// Generates the vertex grid and quads for the wedge's Z face.
		template<>
		void LevelBuilder::buildFace<NORM_Z, WedgeBuilder>(WedgeBuilder function, G3D::Rect2D rect, const float depth,
		    G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Z>(halfSize));
			float pointX = 0.0f, uvX = 0.0f, pointY = 0.0f, uvY = 0.0f;
			float stepX = (rect.x1() - rect.x0()) / divisions.x;
			float stepY = (rect.y1() - rect.y0()) / divisions.y;
			float textureStepX = textureExtent.x / divisions.x;
			float textureStepY = textureExtent.y / divisions.y;
			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			pointX = rect.x0();
			uvX = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				pointY = rect.y0();
				uvY = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(pointX, pointY, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = uvX;
					texCoord[axis] = uvY;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);
					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));
					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;
					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Z>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Z>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);
					pointY += stepY;
					uvY += textureStepY;
				}
				pointX += stepX;
				uvX += textureStepX;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);
			delete[] vertices;
		}

		// Generates the vertex grid and quads for the wedge's bottom face.
		template<>
		void LevelBuilder::buildFace<NORM_Y_NEG, WedgeBuilder>(WedgeBuilder function, G3D::Rect2D rect,
		    const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis,
		    G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Y_NEG>(halfSize));
			float pointX = 0.0f, uvX = 0.0f, pointY = 0.0f, uvY = 0.0f;
			float stepX = (rect.x1() - rect.x0()) / divisions.x;
			float stepY = (rect.y1() - rect.y0()) / divisions.y;
			float textureStepX = textureExtent.x / divisions.x;
			float textureStepY = textureExtent.y / divisions.y;
			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			pointX = rect.x0();
			uvX = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				pointY = rect.y0();
				uvY = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(pointX, pointY, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = uvX;
					texCoord[axis] = uvY;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);
					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));
					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;
					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Y_NEG>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Y_NEG>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);
					pointY += stepY;
					uvY += textureStepY;
				}
				pointX += stepX;
				uvX += textureStepX;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);
			delete[] vertices;
		}

		class DeformFront
		{
			const float inset;

		public:
			DeformFront(float inset) : inset(inset) {}

			// Folds vertices onto the sloped face and sets its normal.
			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2&, const G3D::Vector3& size,
			    const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
					vertex.z = inset - vertex.z;
				else
					vertex.y += inset;
				normal.z = size.y;
				normal.y = size.z;
			}
		};

		class DeformSide3
		{
			const float inset;
			const float flip;

		public:
			DeformSide3(float inset, bool flip) : inset(inset), flip(flip ? -1.0f : 1.0f) {}

			// Shapes the vertices of a triangular side face.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					vertex.x = (fabs(vertex.x) - inset) * flip;
				}
				else
				{
					vertex.y += inset;
					if (vertex.x > 0)
						vertex.x -= inset;
					else
						vertex.x += inset;
				}
			}
		};

		class DeformTop3
		{
			const float inset;

		public:
			DeformTop3(float inset) : inset(inset) {}

			// Shapes vertices of a wedge face, mirroring the height and insetting edges.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= 2 * inset;
				else
					vertex.x += inset;
				vertex.y = (vertex.y > 0 ? vertex.y : -vertex.y) - inset;
			}
		};

		void WedgeBuilder::buildRight(Purpose purpose)
		{
			buildFace<NORM_X>(DeformSide3(bevel, true), G3D::Vector2int16(1, 1), purpose);
		}

		void WedgeBuilder::buildTop(Purpose purpose)
		{
			buildFace<NORM_Y>(DeformTop3(bevel), G3D::Vector2int16(1, 1), purpose);
		}

		void WedgeBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(*this, 1, 1, purpose);
		}

		void WedgeBuilder::buildLeft(Purpose purpose)
		{
			buildFace<NORM_X_NEG>(DeformSide3(bevel, false), G3D::Vector2int16(1, 1), purpose);
		}

		void WedgeBuilder::buildBottom(Purpose purpose)
		{
			buildFace<NORM_Y_NEG>(*this, 1, 1, purpose);
		}

		void WedgeBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(DeformFront(bevel), G3D::Vector2int16(1, 1), purpose);
		}

		static const float bevel = 0.065f;

		// Builds all wedge faces.
		WedgeMesh::WedgeMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			WedgeBuilder builder(levels.last(), size, surfaceTypes, 0.0f);
			builder.build(LevelBuilder::Surface);
		}

		// Builds one wedge face for a decal.
		WedgeMesh::WedgeMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			WedgeBuilder builder(level, size, RenderSurfaceTypes(), bevel);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one wedge face with a tiled texture.
		WedgeMesh::WedgeMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			WedgeBuilder builder(level, size, RenderSurfaceTypes(), bevel);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

// INFERRED: buildFace EndcapTransform spelling at004ff1e0; unique714B body and original references verified.

		class CylinderTransform
		{
			const float bevel;
			const int halfVertexCount;

		public:
			// Takes the face vertex count and keeps half of it, one half for each bevelled rim.
			CylinderTransform(float bevel, int vertexCount) : bevel(bevel), halfVertexCount((vertexCount + 1) / 2) {}

			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex, const G3D::Vector3& radius,
			    const G3D::Vector2int16& ivertex);
		};

		class EndcapTransform
		{
			const float bevel;

		public:
			EndcapTransform(float bevel) : bevel(bevel) {}

			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex, const G3D::Vector3& radius,
			    const G3D::Vector2int16& ivertex);
		};

		HeadBuilder::HeadBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level, G3D::Vector3 size,
		    RenderSurfaceTypes surfaceTypes, size_t elements, float bevel)
		    : LevelBuilder(
		          level, G3D::Vector3(std::min(size.x, size.z), size.y, std::min(size.x, size.z)), surfaceTypes),
		      bevel(bevel),
		      elements(elements)
		{
		}

		// Bends side face vertices into a rounded cylinder with bevelled top and bottom.
		void CylinderTransform::operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			// The side faces wrap a quarter turn (pi/4 each way), the bevel rims a quarter circle (pi/2).
			float angleX = vertex.x / radius.x * 0.7853982f;
			float angleY = float(ivertex.y - halfVertexCount + 1) * 1.5707964f / float(halfVertexCount - 1);
			vertex.x = (radius.x - (1.0f - cosf(angleY)) * bevel) * sinf(angleX);
			if (ivertex.y >= halfVertexCount)
				vertex.y = radius.y - (1.0f - sinf(angleY)) * bevel;
			else
				vertex.y = (sinf(angleY) + 1.0f) * bevel - radius.y;
			vertex.z = (radius.z - (1.0f - cosf(angleY)) * bevel) * cosf(angleX);
			normal.x = cosf(angleY) * sinf(angleX);
			normal.y = sinf(angleY);
			normal.z = cosf(angleY) * cosf(angleX);
			float arc = 1.5707964f * bevel;
			float factor = arc / (radius.y + arc - bevel);
			if (ivertex.y >= halfVertexCount)
				tex.y *= factor;
			else
				tex.y = 2.0f * radius.y - (1.0f - (tex.y - radius.y) / radius.y) * radius.y * factor;
		}

		// Shapes the top and bottom caps into a rounded end.
		void EndcapTransform::operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			float ratio;
			if (fabs(vertex.y) >= fabs(vertex.x))
			{
				if (vertex.y == 0)
					ratio = 0;
				else
				{
					ratio = fabs(vertex.y) / vertex.xy().length();
					ratio *= 1.0 - bevel / radius.y;
				}
			}
			else
			{
				if (vertex.x == 0)
					ratio = 0;
				else
				{
					ratio = fabs(vertex.x) / vertex.xy().length();
					ratio *= 1.0 - bevel / radius.x;
				}
			}
			vertex.x *= ratio;
			vertex.y *= ratio;
		}

		void HeadBuilder::buildTop(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y>(EndcapTransform(bevel), G3D::Vector2int16(e, e), purpose);
		}

		void HeadBuilder::buildBottom(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y_NEG>(EndcapTransform(bevel), G3D::Vector2int16(e, e), purpose);
		}

		void HeadBuilder::buildLeft(Purpose purpose)
		{
			buildFace<NORM_X_NEG>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		void HeadBuilder::buildRight(Purpose purpose)
		{
			buildFace<NORM_X>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		void HeadBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		void HeadBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		// Builds the full surfaced head mesh.
		HeadMesh::HeadMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			float bevel = std::min(size.x, size.z) * 0.25f;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = levels.last();
			HeadBuilder builder(level, size, surfaceTypes, 9, bevel);
			builder.build(LevelBuilder::Surface);
		}

		// Builds the bevelled head mesh with the face decal on the given side.
		// INFERRED: constructor identified from the HeadMesh factory call.
		HeadMesh::HeadMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			float bevel = std::min(size.x, size.z) * 0.25f;
			RenderBase::Mesh::Level* created = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> reference(created);
				levels.push_back(reference);
			}
			HeadBuilder builder(created, size, RenderSurfaceTypes(), 9, bevel);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds just one face of the head for a decal.
		HeadMesh::HeadMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			float bevel = std::min(size.x, size.z) * 0.25f;
			RenderBase::Mesh::Level* created = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> reference(created);
				levels.push_back(reference);
			}
			HeadBuilder builder(created, size, RenderSurfaceTypes(), 9, bevel);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;
			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

		// Squeezes a square grid vertex into a disc for the cylinder end caps.
		static void EndcapTransform(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			float scale;
			if (fabs(vertex.y) >= fabs(vertex.x))
				scale = vertex.y == 0.0f ? 0.0f : float(fabs(vertex.y)) / vertex.xy().length();
			else
				scale = vertex.x == 0.0f ? 0.0f : float(fabs(vertex.x)) / vertex.xy().length();
			vertex.x *= scale;
			vertex.y *= scale;
		}

		static inline G3D::Vector2 unitDirection(const G3D::Vector2& v)
		{
			float invLength = 1.0f / v.length();
			return G3D::Vector2(v.x * invLength, v.y * invLength);
		}

		// Wraps a face vertex around the cylinder and sets its outward normal.
		static void CylinderTransform(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			G3D::Vector2 direction = unitDirection(vertex.yz());
			vertex.y = radius.x * direction.x;
			vertex.z = radius.y * direction.y;
			normal = G3D::Vector3(0.0f, direction.x, direction.y);
		}

		CylinderBuilder::CylinderBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level,
		    G3D::Vector3 size, RenderSurfaceTypes surfaceTypes, size_t slices)
		    : LevelBuilder(level, size, surfaceTypes),
		      elements(std::max<size_t>(slices / 4, 1))
		{
		}

		void CylinderBuilder::buildRight(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X>(&EndcapTransform, G3D::Vector2int16(e, e), purpose);
		}

		void CylinderBuilder::buildTop(Purpose purpose)
		{
			buildFace<NORM_Y>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		void CylinderBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		void CylinderBuilder::buildLeft(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X_NEG>(&EndcapTransform, G3D::Vector2int16(e, e), purpose);
		}

		void CylinderBuilder::buildBottom(Purpose purpose)
		{
			buildFace<NORM_Y_NEG>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		void CylinderBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		// Builds the full cylinder mesh with surface types.
		CylinderAlongXMesh::CylinderAlongXMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			meshKind = 3;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& lastLevel = levels.last();

			CylinderBuilder builder(lastLevel, size, surfaceTypes, 12);
			builder.build(LevelBuilder::Surface);
		}

		// Builds only one face of the cylinder for a decal.
		CylinderAlongXMesh::CylinderAlongXMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			meshKind = 3;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			CylinderBuilder builder(level, size, RenderSurfaceTypes(), 12);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one cylinder face with tiled texture coordinates.
		CylinderAlongXMesh::CylinderAlongXMesh(
		    const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			meshKind = 3;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			CylinderBuilder builder(level, size, RenderSurfaceTypes(), 12);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

		class DeformFrontBack
		{
			const float inset;
			const float shoulderInset;

		public:
			DeformFrontBack(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			// Shapes torso vertices with edge insets and tapered shoulders, adjusting texture coordinates.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					if (vertex.x > 0)
					{
						vertex.x -= shoulderInset;
						tex.x -= shoulderInset;
					}
					else
					{
						vertex.x += shoulderInset;
						tex.x += shoulderInset;
					}
				}
				else
					vertex.y += inset;
			}
		};

		class DeformSide
		{
			const float inset;
			const float shoulderInset;

		public:
			DeformSide(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			// Shapes top or side vertices, pulling the upper edge back for the shoulder.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					vertex.z -= shoulderInset;
				}
				else
					vertex.y += inset;
			}
		};

		class DeformTop
		{
			const float inset;
			const float shoulderInset;

		public:
			DeformTop(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			// Shapes the top face's vertices, narrowing them and shifting texture coordinates.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
				{
					vertex.x -= inset + shoulderInset;
					tex.x -= shoulderInset;
				}
				else
				{
					vertex.x += inset + shoulderInset;
					tex.x += shoulderInset;
				}
				if (vertex.y > 0)
					vertex.y -= inset;
				else
					vertex.y += inset;
			}
		};

		// Generates the vertex grid and quads for the torso's bottom face.
		template<>
		void LevelBuilder::buildFace<NORM_Y_NEG, TorsoBuilder>(TorsoBuilder function, G3D::Rect2D rect,
		    const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis,
		    G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Y_NEG>(halfSize));
			float pointX = 0.0f, uvX = 0.0f, pointY = 0.0f, uvY = 0.0f;
			float stepX = (rect.x1() - rect.x0()) / divisions.x;
			float stepY = (rect.y1() - rect.y0()) / divisions.y;
			float textureStepX = textureExtent.x / divisions.x;
			float textureStepY = textureExtent.y / divisions.y;
			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			pointX = rect.x0();
			uvX = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				pointY = rect.y0();
				uvY = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(pointX, pointY, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = uvX;
					texCoord[axis] = uvY;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);
					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));
					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;
					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Y_NEG>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Y_NEG>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);
					pointY += stepY;
					uvY += textureStepY;
				}
				pointX += stepX;
				uvX += textureStepX;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);
			delete[] vertices;
		}

		void TorsoBuilder::buildRight(Purpose purpose)
		{
			buildFace<NORM_X>(DeformSide(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildTop(Purpose purpose)
		{
			buildFace<NORM_Y>(DeformTop(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(DeformFrontBack(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildLeft(Purpose purpose)
		{
			buildFace<NORM_X_NEG>(DeformSide(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildBottom(Purpose purpose)
		{
			buildFace<NORM_Y_NEG>(*this, 1, 1, purpose);
		}

		void TorsoBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(DeformFrontBack(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		static const float torsoBevel = 0.065f;

		// Builds all torso faces.
		TorsoMesh::TorsoMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			float shoulderInset = size.z * 0.3f;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			TorsoBuilder builder(levels.last(), size, surfaceTypes, 0.0f, shoulderInset);
			builder.build(LevelBuilder::Surface);
		}

		// Builds one torso face for a decal.
		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), torsoBevel, shoulderInset);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one torso face with a tiled texture.
		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), torsoBevel, shoulderInset);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

		// Pushes each vertex out onto the sphere and sets its normal.
		static void SphereTransform(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			G3D::Vector3 newNormal = vertex.direction();
			normal = newNormal;
			vertex = newNormal * radius;
		}

		void SphereBuilder::buildRight(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildTop(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildBack(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Z>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildLeft(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X_NEG>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildBottom(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y_NEG>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildFront(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Z_NEG>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		// Builds the full sphere surface.
		SphereMesh::SphereMesh(const G3D::Vector3& diameter, RenderSurfaceTypes surfaceTypes)
		{
			meshKind = 2;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			SphereBuilder builder(levels.last(), diameter, surfaceTypes, 6);
			builder.build(LevelBuilder::Surface);
		}

		// Builds a sphere face patch for a decal.
		SphereMesh::SphereMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			if (false)
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> tempShadowLevel =
				    new RenderBase::Mesh::Level(G3D::RenderDevice::TRIANGLES);
				SphereBuilder builder(tempShadowLevel, size, RenderSurfaceTypes(), 3);
				builder.build(LevelBuilder::Shadow);
				computeShadowSurface(tempShadowLevel);
			}

			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			SphereBuilder builder(level, size, RenderSurfaceTypes(), 6);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds a sphere face patch with a tiled texture.
		SphereMesh::SphereMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			SphereBuilder builder(level, size, RenderSurfaceTypes(), 6);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

		// Fetches and parses a mesh file, scaling its vertices; returns false on failure.
		bool FileMesh::loadFromMeshFile(ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile)
		{
			try
			{
				std::string filename;
				if (provider->requestContentFile(meshFile, filename) != Succeeded)
					return false;

				G3D::ReferenceCountedPointer<Level> level = new Level(G3D::RenderDevice::TRIANGLES);
				levels.append(level);

				std::vector<unsigned int> vertices;

				FILE* f = fopen(filename.c_str(), "r");
				fscanf(f, "version 1.00\n");
				int numFaces;
				fscanf(f, "%d\n", &numFaces);

				for (int i = 0; i < numFaces; i++)
				{
					for (int j = 0; j < 3; j++)
					{
						float vx, vy, vz, nx, ny, nz, tu, tv, tw;
						fscanf(f, "[%f,%f,%f][%f,%f,%f][%f,%f,%f]", &vx, &vy, &vz, &nx, &ny, &nz, &tu, &tv, &tw);

						G3D::Vector3 vertex = G3D::Vector3(vx, vy, vz) * 0.5f;
						G3D::Vector2 tex(tu, 1.0f - tv);
						G3D::Vector3 normal = G3D::Vector3(nx, ny, nz).direction();
						vertices.push_back(allocVertex(vertex * scale, normal, tex, true));
					}

					level->indexArray.append(
					    allocVertex(vertices[0], 1), allocVertex(vertices[1], 1), allocVertex(vertices[2], 1));

					for (int k = 0; k < 3; k++)
						freeVertex(vertices[k]);

					vertices.clear();
				}

				fclose(f);
			}
			catch (std::exception&)
			{
				return false;
			}
			return true;
		}

		// Creates a mesh from a file, or null if loading fails.
		G3D::ReferenceCountedPointer<RenderBase::Mesh> FileMesh::create(
		    ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile)
		{
			FileMesh* newMesh = new FileMesh;
			G3D::ReferenceCountedPointer<FileMesh> mesh = newMesh;

			if (!newMesh->loadFromMeshFile(provider, scale, meshFile))
				return NULL;
			else
				return mesh;
		}

		// Builds the full box mesh with surface types, plus a shadow box when shadows are on.
		PBBMesh::PBBMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
				    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
				levels.push_back(level);

				PBBBuilder builder(level, size, surfaceTypes);
				builder.build(LevelBuilder::Surface);
			}

			if (ViewBase::getShadowsEnabled())
				buildShadowBox(size * 0.5f, shadowVertices, shadowIndices);
		}

		// Builds only one box face for a decal.
		PBBMesh::PBBMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			PBBBuilder builder(level, size, RenderSurfaceTypes());
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one box face with tiled texture coordinates.
		PBBMesh::PBBMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			PBBBuilder builder(level, size, RenderSurfaceTypes());
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;
			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

		// Builds the faces, then adds edge quads and corner triangles when the box is bevelled.
		void BevelMesh::Builder::build(Purpose purpose)
		{
			LevelBuilder::build(purpose);
			if (bevel > 0.0f)
			{
				appendQuadFromIndexArray(0, 3, 5, 4);
				appendQuadFromIndexArray(4, 7, 8, 11);
				appendQuadFromIndexArray(11, 10, 1, 0);
				appendQuadFromIndexArray(7, 6, 12, 15);
				appendQuadFromIndexArray(16, 19, 10, 9);
				appendQuadFromIndexArray(3, 2, 21, 20);
				appendQuadFromIndexArray(19, 18, 2, 1);
				appendQuadFromIndexArray(6, 5, 20, 23);
				appendQuadFromIndexArray(15, 14, 9, 8);
				appendQuadFromIndexArray(14, 13, 17, 16);
				appendQuadFromIndexArray(18, 17, 22, 21);
				appendQuadFromIndexArray(23, 22, 13, 12);
				appendQuadFromIndexArray(0, 4, 11);
				appendQuadFromIndexArray(5, 3, 20);
				appendQuadFromIndexArray(1, 10, 19);
				appendQuadFromIndexArray(2, 18, 21);
				appendQuadFromIndexArray(15, 8, 7);
				appendQuadFromIndexArray(12, 6, 23);
				appendQuadFromIndexArray(14, 16, 9);
				appendQuadFromIndexArray(13, 22, 17);
			}
		}
	}
}

#include "v8kernel/Pair.h"
#include "v8kernel/Point.h"

namespace RBX
{
	// Adds a force at a world point, with the matching torque about the center.
	inline void SimBody::accumulateForce(const G3D::Vector3& _force, const G3D::Vector3& worldPos)
	{
		updateIfDirty();
		force += _force;
		torque += (worldPos - pv.position.translation).cross(_force);
	}

	// Starts with no bodies or offsets.
	GeoPair::GeoPair()
	{
		body0 = NULL;
		body1 = NULL;
		offset0 = NULL;
		offset1 = NULL;
	}

	// Splits the relative velocity at the contact into normal and sideways parts.
	void GeoPair::computeNormalPerpVel(float& normalVel, G3D::Vector3& perpVel, const PairParams& _params)
	{
		G3D::Vector3 body0Velocity = body0->getPVUnsafe().linearVelocityAtPoint(_params.position);
		G3D::Vector3 body1Velocity = body1->getPVUnsafe().linearVelocityAtPoint(_params.position);
		body1Velocity -= body0Velocity;

		float body1VelDot = _params.normal.dot(body1Velocity);
		normalVel = body1VelDot;
		G3D::Vector3 normalVelMul = _params.normal * body1VelDot;
		perpVel = body1Velocity - normalVelMul;
	}

	void GeoPair::forceToBodies(const G3D::Vector3& _force, const G3D::Vector3& _position)
	{
		body0->accumulateForce(-_force, _position);
		body1->accumulateForce(_force, _position);
	}

	// Computes contact data for two balls.
	void GeoPair::computeBallBall(PairParams& _params)
	{
		const PV& body0PV = body0->getPVUnsafe();
		const PV& body1PV = body1->getPVUnsafe();

		const G3D::Vector3& body0Trans = body0PV.position.translation;
		const G3D::Vector3& body1Trans = body1PV.position.translation;

		_params.normal = body1Trans - body0Trans;
		_params.length = _params.normal.unitize() - pairData.radiusSum;
		_params.position = _params.normal * pairData.radius0 + body0Trans;
	}

	// Computes contact data for a ball against a corner point.
	void GeoPair::computeBallPoint(PairParams& _params)
	{
		const G3D::Vector3& pos0 = body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = body1->getPVUnsafe().position;

		_params.position = coord1.pointToWorldSpace(*offset1);
		_params.normal = _params.position - pos0;
		_params.length = _params.normal.unitize() - pairData.radius0;
	}

	// Computes contact data for a ball against an edge.
	void GeoPair::computeBallEdge(PairParams& _params)
	{
		const G3D::Vector3& pos0 = body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = body1->getPVUnsafe().position;

		G3D::Vector3 edgePoint = coord1.pointToWorldSpace(*offset1);
		G3D::Vector3 edge = Math::getWorldNormal(pairData.normalID1, coord1);
		G3D::Vector3 delta = edgePoint - pos0;

		_params.normal = delta - edge * delta.dot(edge);
		_params.position = pos0 + _params.normal;
		_params.length = _params.normal.unitize() - pairData.radius0;
	}

	// Computes contact data for a ball against a face plane.
	void GeoPair::computeBallPlane(PairParams& _params)
	{
		const G3D::Vector3& pos0 = body0->getPVUnsafe().position.translation;
		const G3D::CoordinateFrame& coord1 = body1->getPVUnsafe().position;
		G3D::Vector3 planePoint = coord1.pointToWorldSpace(*offset1);

		_params.normal = -Math::getWorldNormal(pairData.normalID1, coord1);

		G3D::Vector3 delta = planePoint - pos0;
		G3D::Vector3 toPlane = _params.normal * delta.dot(_params.normal);

		_params.position = pos0 + toPlane;
		_params.length = toPlane.magnitude() - pairData.radius0;
	}

	// Computes contact data for a corner point against a face plane.
	void GeoPair::computePointPlane(RBX::PairParams& _params)
	{
		_params.position = body0->getPVUnsafe().position.pointToWorldSpace(*offset0);
		const G3D::CoordinateFrame& body1PV = body1->getPVUnsafe().position;
		G3D::Vector3 body1worldSpace = body1PV.pointToWorldSpace(*offset1);
		_params.normal = -Math::getWorldNormal(pairData.normalID1, body1PV);
		_params.length = _params.normal.dot(body1worldSpace - _params.position);
	}

	// Limits a value's magnitude while keeping its sign.
	__forceinline float clampMagnitude(float d, float max)
	{
		if (fabs(d) > max)
			return max * Math::sign(d);

		return d;
	}

	// Computes where an edge crosses another along a plane and how deep it is.
	void GeoPair::computeEdgeEdgePlane(RBX::PairParams& _params)
	{
		const G3D::CoordinateFrame& body0PV = body0->getPVUnsafe().position;
		const G3D::CoordinateFrame& body1PV = body1->getPVUnsafe().position;

		//world space defines
		G3D::Vector3 body0worldSpace = body0PV.pointToWorldSpace(*offset0);
		G3D::Vector3 body1worldSpace = body1PV.pointToWorldSpace(*offset1);
		//normals
		G3D::Vector3 body0Normal = Math::getWorldNormal(pairData.normalID0, body0PV);
		G3D::Vector3 body1Normal = Math::getWorldNormal(pairData.normalID1, body1PV);
		//calcs
		G3D::Vector3 bodyWorldSpaceDelta = body1worldSpace - body0worldSpace;
		float bodyNormalDot = body0Normal.dot(body1Normal);
		float compareResult = 1.0f - bodyNormalDot * bodyNormalDot;
		_params.normal = -Math::getWorldNormal(pairData.planeID, body1PV.rotation);
		if (compareResult > 0.00001)
		{
			float body1Dot = -bodyWorldSpaceDelta.dot(body1Normal);
			float body0Dot = bodyWorldSpaceDelta.dot(body0Normal);
			float theSinner = (body0Dot + (bodyNormalDot * body1Dot)) / compareResult;
			theSinner = clampMagnitude(theSinner, 6.0f);
			_params.position = body0Normal * theSinner + body0worldSpace;
			_params.length = _params.normal.dot(body1worldSpace - _params.position);
		}
		else
		{
			_params.position = body0worldSpace;
			_params.length = 0.0;
		}
	}

	// Computes contact data from the closest points of two edges.
	void GeoPair::computeEdgeEdge(RBX::PairParams& _params)
	{
		const G3D::CoordinateFrame& body0coord = body0->getPVUnsafe().position;
		const G3D::CoordinateFrame& body1coord = body1->getPVUnsafe().position;

		//world space defines
		G3D::Vector3 body0worldSpace = body0coord.pointToWorldSpace(*offset0);
		G3D::Vector3 body1worldSpace = body1coord.pointToWorldSpace(*offset1);
		//normals
		G3D::Vector3 body0Normal = Math::getWorldNormal(pairData.normalID0, body0coord);
		G3D::Vector3 body1Normal = Math::getWorldNormal(pairData.normalID1, body1coord);
		//calcs
		G3D::Vector3 bodyWorldSpaceDelta = body1worldSpace - body0worldSpace;
		float bodyNormalDot = body0Normal.dot(body1Normal);
		float body0Dot = bodyWorldSpaceDelta.dot(body0Normal);
		float body1Dot = -bodyWorldSpaceDelta.dot(body1Normal);
		float compareResult = 1.0f - bodyNormalDot * bodyNormalDot;
		if (compareResult > 0.000001f)
		{
			float bodyDotCalc1 = (body0Dot + body1Dot * bodyNormalDot) * (1.0f / compareResult);
			float bodyDotCalc2 = (body1Dot + body0Dot * bodyNormalDot) * (1.0f / compareResult);
			const G3D::Vector3 body0NormalDotCalc = body0worldSpace + (body0Normal * bodyDotCalc1);
			const G3D::Vector3 body1NormalDotCalc = body1worldSpace + (body1Normal * bodyDotCalc2);
			_params.position = (body1NormalDotCalc + body0NormalDotCalc) * 0.5f;
			_params.normal = body0NormalDotCalc - body1NormalDotCalc;
			_params.length = -_params.normal.unitize();
		}
		else
		{
			_params.position = body0worldSpace;
			_params.normal = body0Normal;
			_params.length = 0.0f;
		}
	}

	void Point::forceToBody()
	{
		body->accumulateForce(force, worldPos);
	}

	void Point::step()
	{
		worldPos = body->getPVUnsafe().position.pointToWorldSpace(localPos);
		force = G3D::Vector3::zero();
	}

	void Point::setWorldPos(const G3D::Vector3& _worldPos)
	{
		worldPos = _worldPos;
		localPos = body->getCoordinateFrame().pointToObjectSpace(worldPos);
	}

	Point::Point(Body* _body)
	    : numOwners(1),
	      body(_body ? _body : Body::getWorldBody()),
	      localPos(0, 0, 0),
	      worldPos(0, 0, 0),
	      force(0, 0, 0)
	{
	}

	Cofm::Cofm(Body* body) : body(body), dirty(true), cofmInBody(G3D::Vector3(0.0f, 0.0f, 0.0f)) {}

	const float Cofm::getMass() const
	{
		updateIfDirty();
		return mass;
	}

	// Recomputes mass and center of mass from the body and its children when dirty.
	void Cofm::updateIfDirty() const
	{
		if (dirty)
		{
			mass = body->getMass();
			float bodyMass = body->getMass();
			G3D::Vector3 point = body->getPV().position.translation * bodyMass;
			for (int i = 0; i < body->numChildren(); i++)
			{
				Body* child = body->getChild(i);
				mass += child->getBranchMass();
				point += child->getBranchCofmPos() * child->getBranchMass();
			}
			point = point / mass;
			const PV& bodyPV = body->getPV();
			cofmInBody = (point - bodyPV.position.translation) * bodyPV.position.rotation;
			G3D::Matrix3 IWorld = body->getIWorldAtPoint(point);
			for (int i = 0; i < body->numChildren(); i++)
				IWorld = IWorld + body->getChild(i)->getBranchIWorldAtPoint(point);
			moment = Math::momentToObjectSpace(IWorld, body->getPV().position.rotation);
			dirty = false;
		}
	}

	const G3D::Vector3& Cofm::getCofmInBody() const
	{
		updateIfDirty();
		return cofmInBody;
	}

	const G3D::Matrix3& Cofm::getMoment() const
	{
		updateIfDirty();
		return moment;
	}
}
