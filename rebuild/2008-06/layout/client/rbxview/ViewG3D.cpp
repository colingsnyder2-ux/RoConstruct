// ViewG3D.cpp
// MaterialFactory, ViewRbxGfx, and ViewG3D scene/lighting/skybox views.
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
}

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

	}
}
