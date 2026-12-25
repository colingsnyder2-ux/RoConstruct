// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#undef OGRE_NONCLIENT_BUILD
#include "OgreRbx/OgreException2008.h"
#define NOMINMAX
#include <winsock2.h>
#include "RenderLib/ViewNew2008.h"
#include "RenderLib/RenderSceneNew2008.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Lighting2008.h"
#include "util/standardout.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/RbxSceneManager2008.h"
#include <OgreException.h>
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include "util/NativeContentProvider.h"
#include "v8datamodel/Sky.h"
#include <OgreMaterialManager.h>
#include <OgreDataStream.h>
#include <OgreLogManager.h>
#include <OgreString.h>
#include <OgreSceneManager.h>
#include <G3D/GImage.h>
#include <windows.h>
#include "ViewG3D2008/ViewG3D2008.h"
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/Service.h"
#include <boost/bind.hpp>
#include "G3D/Matrix3.h"
#include "G3D/platform.h"
#include "G3D/GImage.h"
#include "G3D/debug.h"
#include "G3D/stringutils.h"
#include "G3D/TextInput.h"
#include "G3D/TextOutput.h"
#include "G3D/BinaryInput.h"
#include "G3D/BinaryOutput.h"
#include "G3D/Log.h"
#include "../png/png.h"
#include <sys/stat.h>
#include <assert.h>
#include <sys/types.h>
#include "reflection/signal.h"
#include <boost/any.hpp>
#include <boost/function.hpp>
#include <string>
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/BrickMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "v8tree/Instance.h"
#include <memory>

// INFERRED: path-helper spellings; original direct callees 0055d0b0/0055c4c0.
namespace RBX
{
	namespace LDraw2Lua
	{
		std::string resolveMapPath(const char*);
		std::string originalAssetFolder();
	}
} // 0055d0b0 / 0055c4c0 (LDrawPath.cpp)

using namespace RBX;
static const char* const imageExtensions[] = {"JPG", "BMP", "TGA", "PCX", "ICO", "PNG", "PPM", "PPM"};
static const char materialTemplate[] =
    "material %s\n{\n\ttechnique\n\t{\n\t\tpass\n\t\t{\n\t\t\tlighting off\n\t\t\tdepth_write off\n\t\t\ttexture_unit\n\t\t\t{\n\t\t\t\tcubic_texture %s %s %s %s %s %s separateUV\n\t\t\t\ttex_address_mode clamp\n\t\t\t}\n\t\t}\n\t}\n}\n";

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
		// Nullable create-service receiver is inlined at each call in the target.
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
	std::string materialName = "rbxskybox" + engine->sceneManager->getName();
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
		// Target assigns a native string at scene-manager extension +8bbc.
		static_cast<Ogre::RbxSceneManager*>(engine->sceneManager)->mRbxSkyName =
		    LDraw2Lua::originalAssetFolder() + "Sky\\";
		engine->sceneManager->setSkyBox(true, materialName, 2700.0f);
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
	}
}

// 004db7c0
namespace RBX
{
	namespace ViewNew
	{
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
	}
}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

namespace RBX
{
	namespace ViewNew
	{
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
	}
}

// INFERRED: original relocations 0055d0b0 / 00551920 / 00551a30; descriptive names only.
extern std::string makeAssetPath(const char*);
extern RBX::TextureProxyBase* createPartTexture(G3D::TextureManager*, const std::string&, bool);
extern RBX::TextureProxyBase* createStripTexture(G3D::TextureManager*, const std::string&);

namespace RBX
{
	namespace ViewNew
	{
		MaterialFactory::MaterialFactory(G3D::TextureManager* textureManager)
		{
			surfacesTexture = createPartTexture(textureManager, makeAssetPath("textures\\surfaces.png"), true);
			fileMeshTexture = createPartTexture(textureManager, makeAssetPath("textures\\JohnTex.png"), false);
			megaTexture = createStripTexture(textureManager, makeAssetPath("textures\\SurfacesStrip.png"));
		}
	}
}

void RBX::ViewNew::ViewRbxGfx::updateLighting(Ogre::VisualEngine* engine)
{
	if (lightingValid)
		return;
	Lighting* lighting = ServiceProvider::create<Lighting>(static_cast<ServiceProvider*>(dataModel.get()));
	if (!lighting->hasSky)
		engine->sceneManager->setSkyBox(false, "", 5000.0f);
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
	if (!static_cast<Ogre::RbxSceneManager*>(engine->sceneManager)->mRbxSky.isNull())
		static_cast<Ogre::RbxSceneManager*>(engine->sceneManager)
		    ->mRbxSky->setLighting(engine, lighting->skyParameters);
	lightingValid = true;
}

#line 1 ".\\G3Dcpp\\GImage.cpp"
/**
  @file GImage.cpp
  @author Morgan McGuire, morgan@graphics3d.com
  @created 2002-05-27
  @edited  2006-02-10
 */

//////////////////////////////////////////////////////////////////////////////////////////////

namespace G3D {

// GImage::flipRGBAVertical and GImage::convertToRGB: duplicates; the linked definitions come from
// the gimage.cpp unit (Unit_0050eef0.obj). Cut 12-13 (owner option a).

}

// 2008-06 native rows of the reflection-signal instances of Network/Replicator.cpp inside 004b0000..004bc000
//.  here.
//
// The Replicator unit instantiates two signal signatures (original RTTI): void() (TSignalInstance vtable 00824b8c,
// boost::any::holder<function<void()> > vtable 00824b7c) and void(std::string, bool) (TSignalInstance 00824ba4,
// holder 00824b94; SignalDesc<Replicator, void(std::string, bool)> vtable 00824c98). Rows built here:
//   * boost::any::holder<function<Sig> >: constructor 004b1940 / 004b1dc0, type() 004b19a0 / 004b1e20,
//     clone() 004b19b0 / 004b1e30; boost::any::any(const function<Sig>&) 004b1aa0 / 004b1f20;
//   * boost::signal0 / signal2 ::connect(slot) 004b1b00 / 004b1f80;
//   * TSignalDesc<void(std::string, bool)>: TSignalInstance constructor 004b20e0, newSignalInstance 004b2150
//     (the void() pair 004b1c60 / 004b1d50 is counted by humanoid2008);
//   * SignalDescImpl<0, void()>::fire 004b5f40, SignalDescImpl<2, void(std::string, bool)>::fire 004b6040 and the
//     signal2 slot_call_iterator caller 004b4fb0.

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).

// Original 004db4f0 (destructor). suppressSkybox 004d9c90 is defined (exact) in RenderSceneViewRbxGfx2008.cpp.

namespace RBX { namespace ViewNew {
ViewRbxGfx::~ViewRbxGfx()
{
    sceneManager->clear();
    renderLibScene.reset();
    materialFactory.reset();
    textureManager.reset();
    ServiceProvider::find<Lighting>(dataModel.get()); // 004db574..004db578: call 004b3380 (find; it calls findServiceByClassName 00572a90, and create 004b3870 calls it)
    CylinderAlongXMesh::flushCache();
    SphereMesh::flushCache();
    PBBMesh::flushCache();
    BrickMesh::flushCache();
    WedgeMesh::flushCache();
    HeadMesh::flushCache();
    TorsoMesh::flushCache();
}
} }

template class boost::any::holder<boost::function<void()> >;
template class boost::any::holder<boost::function<void(std::string, bool)> >;
template class RBX::Reflection::TSignalDesc<void()>;
template class RBX::Reflection::TSignalDesc<void(std::string, bool)>;
template class RBX::Reflection::SignalDescImpl<0, void()>;
template class RBX::Reflection::SignalDescImpl<2, void(std::string, bool)>;
template class boost::function2<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool,std::allocator<void> >;
template class boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool),std::allocator<void> >;
template class boost::signal0<void,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(void),std::allocator<void> > >;
template class boost::signal2<void,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool,boost::last_value<void>,int,std::less<int>,boost::function<void __cdecl(std::basic_string<char,std::char_traits<char>,std::allocator<char> >,bool),std::allocator<void> > >;

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, bool>,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > >
    InvalidateLightingBind;
typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > >
    DescendantAddedBind;

template std::auto_ptr<RBX::RenderBase::SceneManager>::~auto_ptr();
template std::auto_ptr<RBX::ViewNew::MaterialFactory>::~auto_ptr();
template struct boost::detail::function::functor_manager<InvalidateLightingBind, std::allocator<boost::function_base> >;
template struct boost::detail::function::functor_manager<DescendantAddedBind, std::allocator<boost::function_base> >;
template void RBX::Instance::visitDescendents<DescendantAddedBind>(DescendantAddedBind) const;
template class boost::any::holder<boost::function<void(bool)> >;
template boost::any::any(const boost::function<void(bool)>&);

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

namespace RBX
{
	ViewBase::ViewBase(boost::shared_ptr<DataModel> dataModel) : dataModel(dataModel), lightingValid(false) {}

	ViewBase::~ViewBase() {}
}

// 004d8760: boost machinery instantiated for the functor whose typeid the binary names here

typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::ViewNew::ViewRbxGfx, boost::shared_ptr<RBX::Instance> >,
    boost::_bi::list2<boost::_bi::value<RBX::ViewNew::ViewRbxGfx*>, boost::arg<1> > >
    F;

// INFERRED: layout/types from disassembly only; ViewBase dtor is a real virtual dtor so SEH frame appears.
struct IObj
{
	virtual ~IObj();
};

struct IRes
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void release();
};

struct MatFactory
{
	~MatFactory();
};

struct TexTable
{
	virtual ~TexTable();
};

extern "C" int __fastcall fn_004b3380(void* self, int unusedEdx);
extern "C" int fn_004db130(void);
extern "C" int fn_004db040(void);
extern "C" int fn_004daf50(void);
extern "C" int fn_004db310(void);
extern "C" int fn_004db220(void);
extern "C" int fn_004db400(void);
extern "C" void flushCache_004e5670(void);

struct ViewNewLike : RBX::ViewBase
{
	IRes* res;
	IObj* obj;
	TexTable* table;
	MatFactory* mat;
	void* extra;

	virtual ~ViewNewLike()
	{
		res->release();
		if (obj)
			delete obj;
		obj = 0;
		if (mat)
		{
			mat->~MatFactory();
			operator delete(mat);
		}
		mat = 0;
		if (table)
			delete table;
		table = 0;
		if (extra)
			fn_004b3380(extra, 0);
		fn_004db130();
		fn_004db040();
		fn_004daf50();
		flushCache_004e5670();
		fn_004db310();
		fn_004db220();
		fn_004db400();
	}
};

extern "C" void __fastcall fn_004db4f0(ViewNewLike* self, int unusedEdx)
{
	self->~ViewNewLike();
}

template class G3D::ReferenceCountedPointer<G3D::Texture>;
template class std::auto_ptr<G3D::TextureManager>;
template class std::auto_ptr<RBX::RenderBase::SceneManager>;
template class std::auto_ptr<RBX::ViewNew::MaterialFactory>;
template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>), std::allocator<void> > >::slot(const F&);
#pragma float_control(pop)
