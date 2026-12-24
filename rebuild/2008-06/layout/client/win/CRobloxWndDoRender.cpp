// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// (callees use their recovered names instead of fn_ stand-ins). INFERRED name doRender, see CRobloxView.h.
#include "CRobloxView.h"
#include "OgreRbx/VisualEngine2008.h"
#include "CRenderSettings.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/UserController.h"
#include "network/Players.h"
#include "v8datamodel/ModelInstance.h"
#include <OgreTimer.h>
#include <OgreRenderTarget.h>
#include "util/UserInputBase.h"
#include <string>
#include <algorithm>
#include <memory>
#include <atlsync.h>
#include "RenderLib/ViewBase2008.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include <OgreRoot.h>
#include <OgreRenderSystem.h>
#include <OgreRenderSystemCapabilities.h>

namespace RBX
{
	void setCharacterRenderImportance(Instance*);
} // 0045c600

std::string getFolderPath(int); // 0045af20 (INFERRED name; AutoRecover_0045af20.cpp)

namespace RBX
{
	extern bool shadowsEnabled;
} // 0096de64 (CRobloxWndRenderSettings.cpp)

extern bool nativeShadowThrottle; // 00962f64 (OgreRbxEntity.cpp)

// INFERRED: scope object of one Stopwatch pointer (see CRobloxWndWindow.cpp / 0045afe0): ctor ticks, dtor tocks.
class StopwatchScope
{
	G3D::Stopwatch* watch;

public:
	explicit StopwatchScope(G3D::Stopwatch& w) : watch(&w) { w.tick(); }

	~StopwatchScope() { watch->tock(); }
};

namespace
{
	// INFERRED: slot_b0 vtable (same shape as AutoRecover_0045bc80's RunRenderer_b0): +4 takes the VisualEngine,
	// +0x1c returns an object whose G3D::Stopwatch sits at +0x108.
	struct RenderStats_b0
	{
		virtual void v0();
		virtual void v1(Ogre::VisualEngine*);
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual char* v7();
	};

	// INFERRED: slot_b4 vtable: +8 and +0xc are the begin/end frame calls around the 3d pass.
	struct Frame_b4
	{
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
	};
}

void CRobloxWnd::doRender(int)
{
	if (CRenderSettings::singleton().getShadowMode() == CRenderSettings::ShadowModeOff)
		RBX::shadowsEnabled = false;

	Ogre::Timer timer;
	float ms;
	{
		StopwatchScope scope(*(G3D::Stopwatch*)(((RenderStats_b0*)slot_b0.get())->v7() + 0x108));
		timer.reset();
		{
			RBX::DataModel::Lock lock(dataModelPtr);
			RBX::ModelInstance* character = RBX::Network::Players::findLocalCharacter(dataModelPtr.get());
			if (!character)
			{
				nativeShadowThrottle = false;
			}
			else
			{
				nativeShadowThrottle =
				    CRenderSettings::singleton().frameRateManagerMode != CRenderSettings::FrameRateManagerOff;
				character->for_eachChild(RBX::setCharacterRenderImportance);
			}

			dataModelPtr->renderPass2d((RBX::Adorn*)slot_b4.get(), static_cast<RBX::IMetric*>(this));
			dataModelPtr->renderPass3dAdorn((RBX::Adorn*)slot_b4.get());
			((Frame_b4*)slot_b4.get())->v2();
			((RenderStats_b0*)slot_b0.get())->v1(visualEngine);
			((Frame_b4*)slot_b4.get())->v3();
			ms = (float)timer.getMilliseconds();
		}
	}

	if (nativeShadowThrottle && visualEngine->frameHistory.getCount())
		visualEngine->frameHistory.get(0)->time = ms;

	StopwatchScope scope2(*(G3D::Stopwatch*)((RenderStats_b0*)slot_b0.get())->v7());
	if (slot_78.get())
		slot_78->runViewValid(static_cast<RBX::IRunView*>(this));

	if (dataModelPtr.get())
	{
		RBX::ControllerService* cs = dataModelPtr->find<RBX::ControllerService>();
		if (cs)
		{
			RBX::UserInputBase* input = cs->getHardwareDevice();
			if (input && input->keyDown((SDLKey)0x67) && input->ctrlKeyDown() && visualEngine)
			{
				std::string path = getFolderPath(0) + "\\Roblox.jpg";
				visualEngine->renderTarget->writeContentsToFile(path);
			}
		}
	}
}

// INFERRED: the global CRITICAL_SECTION at 0096df6c (static init/term 007ef980 / 007faf20) that AdjustThrottle 0045ba60
extern ATL::CCriticalSection throttleCriticalSection;

namespace RBX
{
} // 0096de64 (INFERRED name, pbb-surface-profile/RenderLib/ViewBase2008.h)

void CRobloxWnd::applyPendingThrottle()
{
	throttleCriticalSection.Enter();
	if (pendingThrottle == 666.0)
	{
		throttleCriticalSection.Leave();
		return;
	}
	double throttle = pendingThrottle;
	pendingThrottle = 666.0;
	throttleCriticalSection.Leave();

	// INFERRED: 0xb0 holds the RBX::ViewBase in a std::auto_ptr (CRobloxView.h types it void*; proposal for its owner:
	if (slot_b0.get() == NULL || dataModelPtr == NULL)
		return;

	RBX::DataModel::Lock lock(dataModelPtr);
	float shadingQuality = slot_b0->getShadingQuality();
	float meshDetail = slot_b0->getMeshDetail();
	if (throttle < -0.01)
	{
		shadingQuality *= 0.8f;
		meshDetail *= 0.8f;
	}
	else if (throttle > 0.002)
	{
		shadingQuality = shadingQuality * 1.05f + 1.0f;
		meshDetail = meshDetail * 1.05f + 1.0f;
	}
	shadingQuality = std::min(shadingQuality, CRenderSettings::singleton().getMaxShadingQuality());
	shadingQuality = std::max(shadingQuality, CRenderSettings::singleton().getMinShadingQuality());
	meshDetail = std::min(meshDetail, CRenderSettings::singleton().getMaxMeshDetail());
	meshDetail = std::max(meshDetail, CRenderSettings::singleton().getMinMeshDetail());

	if (dataModelPtr->getWorkspace() && dataModelPtr->getWorkspace()->getCamera())
	{
		const G3D::CoordinateFrame& cameraFrame = dataModelPtr->getWorkspace()->getCamera()->getCameraCoordinateFrame();
		float distance =
		    (cameraFrame.translation - dataModelPtr->getWorkspace()->getCamera()->getCameraFocus().translation)
		        .length();
		if ((mode_5c == 4 || mode_5c == 3) && Ogre::sRoot && Ogre::sRoot->getRenderSystem() &&
		    !Ogre::sRoot->getRenderSystem()->getCapabilities()->hasCapability(Ogre::RSC_VERTEX_PROGRAM))
			RBX::shadowsEnabled = false;
		slot_b0->updateSettings(shadingQuality, meshDetail, RBX::shadowsEnabled, distance);
	}
}
