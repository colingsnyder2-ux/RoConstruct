// OgreVisualEngine.cpp
// Sets up the Ogre renderer and culls, orders and throttles the world entity's parts.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Ogre::VisualEngine: Roblox's owner of the Ogre Root, scene manager, camera and render window.
// INFERRED: +0x1c (4 bytes of the frame history) is never read or written; size 0x808 requires it.
#include <G3D/Vector3.h>
#include <ddraw.h>
#include <OgreRoot.h>
#include <OgreStringConverter.h>
#include <OgreLogManager.h>
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/GeometryCreate2008.h"
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbxNode/TwoDManager2008.h"
#include "OgreRbx/RbxSceneManager2008.h"
#include <OgreRenderWindow.h>
#include <OgreRenderSystem.h>
#include <d3d9.h>

namespace Ogre
{
	Root* sRoot;
	static DWORD sVideoMemory;
	static bool sVideoMemoryQueried;

	// Queries video memory through DirectDraw once and returns the cached value.
	DWORD getVideoMemory()
	{
		if (!sVideoMemoryQueried)
		{
			CoInitialize(0);
			LPDIRECTDRAW2 directDraw = 0;
			DWORD freeMemory = 0;
			if (SUCCEEDED(CoCreateInstance(CLSID_DirectDraw, 0, CLSCTX_INPROC_SERVER, IID_IDirectDraw2,
			        reinterpret_cast<void**>(&directDraw))))
			{
				directDraw->Initialize(0);
				DDSCAPS caps;
				caps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
				if (FAILED(directDraw->GetAvailableVidMem(&caps, &sVideoMemory, &freeMemory)))
				{
					sVideoMemory = 0;
					freeMemory = 0;
				}
				directDraw->Release();
			}
			CoUninitialize();
			sVideoMemoryQueried = true;
		}
		return sVideoMemory;
	}

	void destroyRoot()
	{
		if (sRoot)
		{
			delete sRoot;
			sRoot = 0;
		}
	}

	// Unloads resources that nothing else references, keeping names that match the patterns.
	void releaseUnusedResources(ResourceManager& manager, const String& type, const StringVector& keepPatterns)
	{
		StringVector names;
		ResourceManager::ResourceMapIterator it = manager.getResourceIterator();
		while (it.hasMoreElements())
		{
			ResourcePtr resource = it.getNext();
			const String& name = resource->getName();
			if (resource.useCount() == ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS + 1 &&
			    resource->getGroup() != ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME)
			{
				for (int i = 0; i < static_cast<int>(keepPatterns.size()); ++i)
				{
					if (StringUtil::match(name, keepPatterns[i], true))
						goto nextResource;
				}
				names.push_back(name);
			}
			else if (resource.useCount() <= ResourceGroupManager::RESOURCE_SYSTEM_NUM_REFERENCE_COUNTS)
			{
				LogManager::getSingleton().logMessage(
				    "Strange rc: " + StringConverter::toString(resource.useCount()) + "for " + name);
			}
		nextResource:;
		}
		for (int i = 0; i < static_cast<int>(names.size()); ++i)
		{
			ResourcePtr resource = manager.getByName(names[i]);
			manager.remove(resource);
			if (resource.useCount() != 1)
				LogManager::getSingleton().logMessage(String("Wrong ref count ") +
				    StringConverter::toString(resource.useCount()) + " for " + type + " " + resource->getName());
			else
				LogManager::getSingleton().logMessage(String("delete: ") + type + " " + resource->getName());
		}
	}

	// Logs every resource in a manager with its reference count and group.
	void dumpResources(ResourceManager& manager, const String& type)
	{
		ResourceManager::ResourceMapIterator it = manager.getResourceIterator();
		int index = 0;
		while (it.hasMoreElements())
		{
			ResourcePtr resource = it.getNext();
			LogManager::getSingleton().logMessage(type + StringConverter::toString(index) +
			    "(rc=" + StringConverter::toString(resource.useCount()) + ") " + resource->getName() +
			    " grp=" + resource->getGroup());
			++index;
		}
	}

	FrameHistory::FrameHistory() : count(0) {}

	__declspec(noinline) void FrameHistory::push(const Frame& frame)
	{
		frames[count % 100] = frame;
		++count;
	}

	// Returns the frame recorded the given number of frames ago.
	FrameHistory::Frame* FrameHistory::get(int ago)
	{
		int index = count - ago - 1;
		return &frames[index % 100];
	}

	// Frames recorded so far.
	int FrameHistory::getCount() const
	{
		return count;
	}

	// Returns the median of the last n frame times, or -1 if there are too few.
	float FrameHistory::median(int n)
	{
		if (n > 99 || count < n)
			return -1.0f;
		std::vector<float> values(n);
		values.clear();
		for (int i = 1; i <= n; ++i)
			values.push_back(frames[(count - i) % 100].time);
		std::sort(values.begin(), values.end());
		return values[n / 2];
	}

	VisualEngine::VisualEngine()
	    : sceneManager(0), camera(0), renderTarget(0), viewport(0), twoD(0), largeVertexBufferSetting(-1)
	{
	}

	// Tears down the scene and render target and releases unused Ogre resources.
	VisualEngine::~VisualEngine()
	{
		if (!sRoot)
			return;
		if (sceneManager)
			sRoot->destroySceneManager(sceneManager);
		if (renderTarget)
			sRoot->detachRenderTarget(renderTarget);
		delete twoD;

		StringVector textureKeep;
		StringVector materialKeep;
		StringVector meshKeep;
		releaseUnusedResources(MaterialManager::getSingleton(), "Material", materialKeep);
		releaseUnusedResources(TextureManager::getSingleton(), "Texture", textureKeep);
		releaseUnusedResources(MeshManager::getSingleton(), "Mesh", materialKeep);
		dumpResources(MaterialManager::getSingleton(), "matl");
		dumpResources(TextureManager::getSingleton(), "tex");
		dumpResources(MeshManager::getSingleton(), "mesh");

		boost::call_once(&initializeGeometryContext, geometryOnce);
		std::map<RbxSubMesh*, String>& names = geometryContext->names;
		LogManager::getSingleton().logMessage("RBX sms c=" + StringConverter::toString(names.size()));
		if (!names.empty())
		{
			String remaining;
			for (std::map<RbxSubMesh*, String>::const_iterator it = names.begin(); it != names.end(); ++it)
				remaining += " " + it->second;
			LogManager::getSingleton().logMessage("RBX sms remaining: " + remaining);
		}

		MeshPtr mesh(MeshManager::getSingleton().getByName("rbxvb"));
		if (!mesh.isNull())
		{
			int total = mesh->getNumSubMeshes();
			int used = 0;
			for (int i = 0; i < total; ++i)
				if (mesh->getSubMesh(i)->indexData)
					++used;
			LogManager::getSingleton().logMessage("RBX sm c=" + StringConverter::toString(used));
		}
		if (RbxSceneNode::spheres)
			LogManager::getSingleton().logMessage(
			    "RBX sm2sph c=" + StringConverter::toString(RbxSceneNode::spheres->size()));
	}

	// Values of initialize's api argument.
	enum
	{
		ApiDirect3D9 = 0,
		ApiOpenGL = 1
	};

	// Creates the Ogre root, render system, window, scene manager and resources.
	void VisualEngine::initialize(int api, HWND hwnd, int width, int height, int antialiasMode, std::string logFile)
	{
		try
		{
			if (!sRoot)
			{
				sRoot = new Root("", "", logFile);
				static RbxSceneManagerFactory factory;
				sRoot->addSceneManagerFactory(&factory);
				ResourceGroupManager::getSingleton().initialiseResourceGroup("General");
				ResourceGroupManager::getSingleton().addResourceLocation(".", "FileSystem", "General");
				if (api == ApiDirect3D9)
				{
					try
					{
						sRoot->loadPlugin("rgdx.dll");
					}
					catch (std::exception& e)
					{
						LogManager::getSingleton().logMessage("Error loading DX9 render system.\n");
						destroyRoot();
						throw std::runtime_error(
						    std::string("Cannot initialize graphics; installation error likely. Error: ") + e.what());
					}
				}
				else if (api == ApiOpenGL)
				{
					try
					{
						sRoot->loadPlugin("rggl.dll");
					}
					catch (...)
					{
						LogManager::getSingleton().logMessage("Error loading OGL render system.\n");
						destroyRoot();
						throw std::runtime_error("Cannot initialize graphics; installation error likely.");
					}
				}
				try
				{
					sRoot->loadPlugin("rgpar.dll");
				}
				catch (...)
				{
					LogManager::getSingleton().logMessage("Error loading particle system.\n");
					destroyRoot();
					throw std::runtime_error("Cannot initialize gfx component; installation error likely.");
				}
				RenderSystemList* renderers = sRoot->getAvailableRenderers();
				sRoot->setRenderSystem(*renderers->begin());
				ConfigOptionMap& config = Root::getSingleton().getRenderSystem()->getConfigOptions();
				ConfigOptionMap::iterator precision = config.find("Floating-point mode");
				if (precision != config.end() && precision->second.currentValue != "Consistent")
				{
					precision->second.currentValue = "Consistent";
					LogManager::getSingleton().logMessage("NOTE forcing Floating-point mode to be Consistent");
				}
				sRoot->initialise(false);
			}

			videoMemorySize = getVideoMemory();
			ConfigOptionMap& options = Root::getSingleton().getRenderSystem()->getConfigOptions();

			static int windowCount = 0;
			char name[8];
			_snprintf(name, 8, "win%d", windowCount++);

			NameValuePairList params;
			params["externalWindowHandle"] = StringConverter::toString((unsigned long)hwnd);

			bool found = false;
			ConfigOptionMap::iterator videoMode = options.find("Video Mode");
			if (videoMode != options.end())
			{
				ConfigOption& option = videoMode->second;
				for (int i = 0; i < static_cast<int>(option.possibleValues.size()); ++i)
					if (StringUtil::match(option.possibleValues[i], "*32-bit*", false))
					{
						found = true;
						break;
					}
			}
			if (!found)
			{
				params["colourDepth"] = 16;
				LogManager::getSingleton().logMessage("RBX warning 16-bit color");
			}

			// antialiasMode and antialiasing use CRenderSettings::AntialiasingMode: 0 auto, 1 on, 2 off.
			if (antialiasMode == 0 || antialiasMode == 1)
			{
				ConfigOptionMap::iterator aa = options.find("Anti aliasing");
				int best = -1;
				if (aa != options.end())
				{
					StringVector& values = aa->second.possibleValues;
					for (int i = 0; i < static_cast<int>(values.size()); ++i)
					{
						if (values[i] == "NonMaskable 1")
						{
							if (best < 1)
								best = 1;
						}
						else if (values[i] == "NonMaskable 2")
						{
							if (best < 2)
								best = 2;
						}
						else if (values[i] == "NonMaskable 3")
						{
							if (best < 3)
								best = 3;
						}
						else if (values[i] == "NonMaskable 4")
						{
							if (best < 4)
								best = 4;
						}
					}
				}
				if (best >= 4)
				{
					params["FSAA"] = "1";
					params["FSAAQuality"] = "0";
					LogManager::getSingleton().logMessage("RBX antiliasing is on\n");
					antialiasing = 1;
				}
				else
				{
					LogManager::getSingleton().logMessage("RBX antiliasing is off\n");
					antialiasing = 2;
				}
			}
			else if (antialiasMode == 2)
			{
				antialiasing = 2;
			}

			try
			{
				renderTarget = sRoot->createRenderWindow(name, width, height, false, &params);
			}
			catch (...)
			{
				LogManager::getSingleton().logMessage("Error createRenderWindow.\n");
				throw std::runtime_error("Cannot open window.");
			}

			if (api == ApiDirect3D9)
			{
				try
				{
					IDirect3DSurface9* surface;
					renderTarget->getCustomAttribute("D3DZBUFFER", &surface);
					D3DSURFACE_DESC desc;
					if (SUCCEEDED(surface->GetDesc(&desc)))
					{
						switch (desc.Format)
						{
							case D3DFMT_D16_LOCKABLE:
							case D3DFMT_D16:
								zBufferBits = 16;
								break;
							case D3DFMT_D15S1:
								zBufferBits = 15;
								break;
							case D3DFMT_D32:
							case D3DFMT_D32F_LOCKABLE:
								zBufferBits = 32;
								break;
							case D3DFMT_D24S8:
							case D3DFMT_D24X8:
							case D3DFMT_D24X4S4:
							case D3DFMT_D24FS8:
								zBufferBits = 24;
								break;
							default:
								zBufferBits = 32;
								LogManager::getSingleton().logMessage("RBX unknown zbuffer format");
								break;
						}
					}
					else
					{
						zBufferBits = 24;
					}
				}
				catch (...)
				{
					zBufferBits = 24;
				}
			}
			else
			{
				zBufferBits = -1;
			}
			LogManager::getSingleton().logMessage("RBX zbuffer bits " + StringConverter::toString(zBufferBits));

			unsigned int maxVertexIndex = (unsigned int)-1;
			softwareVertexProcessing = false;
			textureSquareOnly = false;
			supportDepthBias = true;
			if (api == ApiDirect3D9)
			{
				try
				{
					IDirect3DDevice9* device;
					renderTarget->getCustomAttribute("D3DDEVICE", &device);
					D3DCAPS9 caps;
					device->GetDeviceCaps(&caps);
					maxVertexIndex = caps.MaxVertexIndex;
					LogManager::getSingleton().logMessage(
					    "RBX maxVertexIndex=" + StringConverter::toString(maxVertexIndex));
					softwareVertexProcessing = device->GetSoftwareVertexProcessing() != 0;
					LogManager::getSingleton().logMessage(
					    "RBX softwareVertexProcessing=" + StringConverter::toString(softwareVertexProcessing));
					bool& squareOnly = textureSquareOnly;
					squareOnly = (static_cast<BYTE>(caps.TextureCaps) & D3DPTEXTURECAPS_SQUAREONLY) != 0;
					LogManager::getSingleton().logMessage(
					    "RBX textureSquareOnly=" + StringConverter::toString(textureSquareOnly));
					bool& depthBias = supportDepthBias;
					depthBias = (caps.RasterCaps & D3DPRASTERCAPS_DEPTHBIAS) != 0;
					LogManager::getSingleton().logMessage(
					    "RBX supportDepthBias=" + StringConverter::toString(supportDepthBias));
				}
				catch (...)
				{
				}
			}

			ConfigOptionMap::const_iterator renderingDevice = options.find("Rendering Device");
			String deviceName;
			if (renderingDevice != options.end())
				deviceName = renderingDevice->second.currentValue;
			else
				deviceName = "Unknown";
			LogManager::getSingleton().logMessage("RBX device=" + deviceName);
			LogManager::getSingleton().logMessage("RBX vidMemSize=" + StringConverter::toString(videoMemorySize));

			bool smallBuffers = maxVertexIndex < 0x10000 || StringUtil::match(deviceName, "*Intel*", false) ||
			    StringUtil::match(deviceName, "*GeForce*MX*", false) || videoMemorySize / (1024 * 1024) < 32;
			if (smallBuffers)
			{
				LogManager::getSingleton().logMessage("RBX useLargeVertexBuffer=false");
				useLargeVertexBufferAdorn = false;
				useLargeVertexBuffer = false;
			}
			else
			{
				LogManager::getSingleton().logMessage("RBX useLargeVertexBuffer=true");
				useLargeVertexBufferAdorn = true;
				useLargeVertexBuffer = true;
			}
			if (largeVertexBufferSetting == 0)
			{
				useLargeVertexBufferAdorn = false;
				useLargeVertexBuffer = false;
			}
			else if (largeVertexBufferSetting == 1)
			{
				useLargeVertexBufferAdorn = true;
				useLargeVertexBuffer = true;
			}

			if (StringUtil::match(deviceName, "*Savage*") && !textureSquareOnly)
			{
				LogManager::getSingleton().logMessage("RBX Savage lies");
				textureSquareOnly = true;
			}

			static int sceneCount = 0;
			String sceneName = String("sm") + StringConverter::toString(sceneCount++);
			sceneManager = dynamic_cast<RbxSceneManager*>(sRoot->createSceneManager("RbxSceneManager", sceneName));
			camera = sceneManager->createCamera("Camera");
			camera->setAutoAspectRatio(true);
			camera->setNearClipDistance(5.0f);
			viewport = renderTarget->addViewport(camera);
			viewport->setBackgroundColour(ColourValue(0, 0, 0));
			camera->setAspectRatio(Real(width) / height);
			ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
			if (videoMemorySize > 0)
				TextureManager::getSingleton().setMemoryBudget(videoMemorySize);
			twoD = new TwoDManager();
			twoD->setup(sceneManager, renderTarget, RENDER_QUEUE_OVERLAY, true, false);
		}
		catch (Ogre::Exception& e)
		{
			throw std::runtime_error(e.getDescription().c_str());
		}
	}

	Vector3 toVector3(const G3D::Vector3& vector)
	{
		return Vector3(vector.x, vector.y, vector.z);
	}

	ColourValue toColourValue(const G3D::Color4& colour)
	{
		return ColourValue(colour.r, colour.g, colour.b, colour.a);
	}
}
