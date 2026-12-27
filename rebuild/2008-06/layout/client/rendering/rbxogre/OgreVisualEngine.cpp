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
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbxNode/TwoDManager2008.h"
#include "OgreRbx/RbxSceneManager2008.h"
#include <OgreRenderWindow.h>
#include <OgreRenderSystem.h>
#include <d3d9.h>
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <G3D/Log.h>
#include "GLG3D/RenderDevice.h"

namespace Ogre
{
	Root* sRoot;                     // 0097db48 (the Root the initialiser 0067a7e0 creates with new(0x1f8))
	static DWORD sVideoMemory;       // 0097db4c
	static bool sVideoMemoryQueried; // 0097db50

	// Queries video memory through DirectDraw once and returns the cached value.
	// 00678510 (callers 0045cc97, 0045d4fa, 0045e29a, 00670d5f, 0067ac33)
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

	// 006786f0 (called on the initialiser's failure paths 0067aa12 / 0067ae27 / 0067aea1)
	void destroyRoot()
	{
		if (sRoot)
		{
			delete sRoot;
			sRoot = 0;
		}
	}

	// Unloads resources that nothing else references, keeping names that match the patterns.
	// 006792b0 (destructor 0067a1fd / 0067a240 / 0067a283, and 007aeb1b)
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
				                                      StringConverter::toString(resource.useCount()) + " for " + type +
				                                      " " + resource->getName());
			else
				LogManager::getSingleton().logMessage(String("delete: ") + type + " " + resource->getName());
		}
	}

	// Logs every resource in a manager with its reference count and group.
	// 00678e20 (destructor 0067a2bb / 0067a2f3 / 0067a32b)
	void dumpResources(ResourceManager& manager, const String& type)
	{
		ResourceManager::ResourceMapIterator it = manager.getResourceIterator();
		int index = 0;
		while (it.hasMoreElements())
		{
			ResourcePtr resource = it.getNext();
			LogManager::getSingleton().logMessage(type + StringConverter::toString(index) +
			                                      "(rc=" + StringConverter::toString(resource.useCount()) + ") " +
			                                      resource->getName() + " grp=" + resource->getGroup());
			++index;
		}
	}

	// 006785b0 (VisualEngine constructor 006786dd)
	FrameHistory::FrameHistory() : count(0) {}

	// 0071f210 (ICF-folded getter, INFERRED name): returns the frame count at +0x0; RbxEntity 0067daf0 calls it.
	int FrameHistory::getCount() const
	{
		return count;
	}

	// 006785f0 (RbxEntity 0067e26a)
	void FrameHistory::push(const Frame& frame)
	{
		frames[count % 100] = frame;
		++count;
	}

	// 00678630 (CRobloxView 0045e00d / 0045e302 / 0045e590, RbxEntity 0067de7d / 0067e277 / 0067ee23)
	FrameHistory::Frame* FrameHistory::get(int ago)
	{
		int index = count - ago - 1;
		return &frames[index % 100];
	}

	// Returns the median of the last n frame times, or -1 if there are too few.
	// 00679990 (RbxEntity 0067de8c)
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

	// 006786c0
	VisualEngine::VisualEngine()
	    : sceneManager(0),
	      camera(0),
	      renderTarget(0),
	      viewport(0),
	      twoD(0),
	      largeVertexBufferSetting(-1)
	{
	}

	// Tears down the scene and render target and releases unused Ogre resources.
	// 0067a130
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

		boost::call_once(&initializeSubMeshNames, subMeshNamesOnce);
		SubMeshNames& names = *subMeshNames;
		LogManager::getSingleton().logMessage("RBX sms c=" + StringConverter::toString(names.size()));
		if (!names.empty())
		{
			String remaining;
			for (SubMeshNames::const_iterator it = names.begin(); it != names.end(); ++it)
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
				if (api == 0)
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
				else if (api == 1)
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
				ConfigOptionMap::iterator fp = config.find("Floating-point mode");
				if (fp != config.end() && fp->second.currentValue != "Consistent")
				{
					fp->second.currentValue = "Consistent";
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
			ConfigOptionMap::iterator vm = options.find("Video Mode");
			if (vm != options.end())
			{
				ConfigOption& option = vm->second;
				for (int i = 0; i < (int)option.possibleValues.size(); ++i)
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

			if (antialiasMode == 0 || antialiasMode == 1)
			{
				ConfigOptionMap::iterator aa = options.find("Anti aliasing");
				int best = -1;
				if (aa != options.end())
				{
					StringVector& values = aa->second.possibleValues;
					for (int i = 0; i < (int)values.size(); ++i)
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

			if (api == 0)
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
			if (api == 0)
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
					squareOnly = ((BYTE)caps.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY) != 0;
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

			ConfigOptionMap::const_iterator rd = options.find("Rendering Device");
			String deviceName;
			if (rd != options.end())
				deviceName = rd->second.currentValue;
			else
				deviceName = "Unknown";
			LogManager::getSingleton().logMessage("RBX device=" + deviceName);
			LogManager::getSingleton().logMessage("RBX vidMemSize=" + StringConverter::toString(videoMemorySize));

			bool smallBuffers = maxVertexIndex < 0x10000 || StringUtil::match(deviceName, "*Intel*", false) ||
			                    StringUtil::match(deviceName, "*GeForce*MX*", false) ||
			                    videoMemorySize / (1024 * 1024) < 32;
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
			twoD->setup(sceneManager, renderTarget, 100, true, false);
		}
		catch (Ogre::Exception& e)
		{
			throw std::runtime_error(e.getDescription().c_str());
		}
	}
} // namespace Ogre

// INFERRED placeholder names (owner rule 2026-11-11): globals read by RbxEntity::collect 0067e2f0.
extern bool nativeShadowThrottle;
extern float nativeLodLowMs;
extern float nativeLodHighMs;

namespace Ogre
{
	struct RankedSubIndex
	{
		unsigned index;
		float priority;

		bool operator<(const RankedSubIndex& rhs) const { return priority < rhs.priority; }
	};

	// Culls parts against the camera and limits shadow work when frame time changes.
	void RbxEntity::updateForCamera(Camera* camera)
	{
		RbxSceneNode* node = dynamic_cast<RbxSceneNode*>(getParentNode());
		std::vector<RankedSubIndex> order;
		bool adaptive = nativeShadowThrottle && mHistory;
		if (adaptive)
		{
			order.resize(mSubEntityList.size());
			order.erase(order.begin(), order.end());
		}
		if (mSubEntityList.size())
		{
			mVisibility.resize(mSubEntityList.size(), 0);
			memset(&mVisibility[0], 0, mVisibility.size());
		}
		for (int i = 0; i < (int)mSubEntityList.size(); ++i)
		{
			RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[i]);
			Vector3 translation = sub->mTransform.getTrans();
			bool visible = true;
			SubMesh* mesh = sub->SubEntity::getSubMesh();
			if (!mesh)
				mesh = sub->getSubMesh(1);
			Sphere bounds = node->getSphere(mesh);
			bounds.setCenter(bounds.getCenter() + translation);
			if (mVisibilityCulling)
				visible = camera->isVisible(bounds);
			sub->setVisible(visible);
			if (!visible)
				mVisibility[i] = 2;
			else
			{
				mVisibility[i] = 1;
				if (adaptive)
				{
					RankedSubIndex item;
					item.index = i;
					float depth = Math::Sqrt(sub->getSquaredViewDepth(camera));
					item.priority =
					    static_cast<float>(depth - bounds.getRadius() - (sub->getCustomValue() == 1.0f) * 1000000.0);
					order.push_back(item);
				}
			}
		}
		if (adaptive)
		{
			int selected = order.size();
			if (mHistory->getCount() > 30)
			{
				const FrameHistory::Frame& last = *mHistory->get(0);
				float median = mHistory->median(20);
				float inverse = 1.0f / median;
				float change = Math::Abs((median - last.time) * inverse);
				if (!(change <= 0.2f))
				{
					if (last.values[1] < last.values[0])
					{
						selected = order.size();
						selected = (int)(last.values[1] < static_cast<float>(selected) ? last.values[1]
						                                                               : static_cast<float>(selected));
					}
					else
						selected = order.size();
				}
				else
				{
					if (median > nativeLodLowMs)
					{
						// Native truncates this fraction before applying its budget math.
						int minimum = (int)(mLodBudget * 0.01f);
						float low = nativeLodLowMs;
						float high = nativeLodHighMs;
						if (median > nativeLodHighMs)
							selected = (int)(minimum * last.values[1]);
						else
						{
							float factor = 1.0f - Math::Sin((median - low) * Math::HALF_PI / (high - low), false) *
							                          (1.0f - minimum);
							selected = (int)(factor * last.values[1]);
						}
						if (selected < static_cast<float>(mSubEntityList.size()) * minimum)
							selected = (int)(static_cast<float>(mSubEntityList.size()) * minimum);
						if (Math::Abs(last.values[1] - selected) < 40.0f)
							selected = (int)last.values[1];
						if (selected < mMinimumLod)
							selected = mMinimumLod;
						if (selected > (int)order.size())
							selected = order.size();
					}
					else
					{
						if (last.values[1] < last.values[0])
						{
							selected = (int)last.values[1];
							float growth = (nativeLodLowMs - median) * inverse;
							int grown = (int)((growth > 1.2f ? 1.2f : growth) * selected);
							if (grown >= selected + 40)
								selected = grown;
							if (selected > (int)order.size())
								selected = order.size();
						}
						else
							selected = order.size();
					}
				}
			}
			if (selected < (int)order.size())
			{
				std::sort(order.begin(), order.end());
				for (int i = selected; i < (int)order.size(); ++i)
				{
					RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[order[i].index]);
					sub->setVisible(false);
					mVisibility[order[i].index] = 3;
				}
			}
			if (mRecordHistory)
			{
				FrameHistory::Frame sample;
				mHistory->push(sample);
				FrameHistory::Frame& last = *mHistory->get(0);
				last.values[0] = order.size();
				last.values[1] = selected;
			}
		}
	}

	Vector3 toVector3(const G3D::Vector3& vector) // 006784d0
	{
		return Vector3(vector.x, vector.y, vector.z);
	}

	ColourValue toColourValue(const G3D::Color4& colour) // 006784f0
	{
		return ColourValue(colour.r, colour.g, colour.b, colour.a);
	}
}

static G3D::GWindow* g_currentWindow_0045ba90 = 0;
static bool g_renderDeviceCreated_0045ba90 = false;

struct RenderOwner_0045ba90
{
	char pad0[0x88];
	bool alphaWrite;
	char pad1[0xa4 - 0x89];
	G3D::GWindow* window;
	char pad2[4];
	G3D::RenderDevice* renderDevice;
};

extern "C" void __fastcall createG3DRenderDevice(RenderOwner_0045ba90* self, int unusedEdx, G3D::GWindow* window)
{
	self->window = window;
	if (g_currentWindow_0045ba90 != window)
	{
		(*(void(__thiscall**)(void*))(*(char**)window + 0x98))(window);
		g_currentWindow_0045ba90 = window;
	}
	if (G3D::GLCaps::renderer() == "GDI Generic")
	{
		std::string msg(
		    "This computer does not have correctly installed graphics drivers and is using the default Microsoft OpenGL implementation");
		throw std::runtime_error(msg);
	}
	{
		G3D::RenderDevice* dev = new G3D::RenderDevice();
		G3D::RenderDevice* old = self->renderDevice;
		if (dev != old && old)
			delete old;
		self->renderDevice = dev;
	}
	if (!self->renderDevice->init(self->window, G3D::Log::common()))
	{
		delete self->renderDevice;
		self->renderDevice = 0;
		std::string msg("renderDevice->init failed");
		throw std::runtime_error(msg);
	}
	g_renderDeviceCreated_0045ba90 = true;
	self->renderDevice->setSwapBuffersAutomatically(false);
	if (self->alphaWrite)
		self->renderDevice->enableAlphaWrite();
	if (glGetError() != 0)
	{
		std::string msg("GL error creating RenderDevice");
		throw std::runtime_error(msg);
	}
}
