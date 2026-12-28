// ViewBase.h
// Declares ViewBase.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RenderLib/SceneManager.h"
#include "RenderLib/RenderScene.h"
#include "RenderLib/RenderStats.h"
#include "ViewNew/MaterialFactory.h"
#include <GLG3D/TextureManager.h>
#include <boost/shared_ptr.hpp>
#include <boost/signals/connection.hpp>
#include <memory>

struct NativeRenderSceneLayout;

namespace RBX
{
	extern bool shadowsEnabled;
	class Instance;
	class DataModel;

	class ViewBase
	{
		friend struct ::NativeRenderSceneLayout;
	public:
		std::auto_ptr<RenderBase::SceneManager> sceneManager;           // +0x04
		std::auto_ptr<RenderBase::RenderSceneBase> renderLibScene;      // +0x08
		std::auto_ptr<G3D::TextureManager> textureManager;              // +0x0c
		std::auto_ptr<ViewNew::MaterialFactory> materialFactory;        // +0x10 (ViewNew/MaterialFactory2008.h: dtor only)
	protected:
		boost::shared_ptr<DataModel> dataModel;                         // +0x14
		boost::signals::scoped_connection lightingChangedConnection;    // +0x1c
		boost::signals::scoped_connection workspaceDescendentAddedConnection; // +0x30
		bool lightingValid;                                             // +0x44

		ViewBase(boost::shared_ptr<DataModel> dataModel);               // 004d8a20
	public:
		static bool getShadowsEnabled() { return shadowsEnabled; }
		virtual ~ViewBase();                                            // 004d8920 (??_G 004d8ac0)
		virtual void render(G3D::RenderDevice* rd) = 0;             // rd goes to renderLibScene slot 5 (004daf44)
		virtual float getShadingQuality() const = 0;
		virtual float getMeshDetail() const = 0;
		virtual void updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance) = 0;
		virtual void suppressSkybox() = 0;
		virtual Instance* getWorkspace() = 0;
		virtual RenderStats& getRenderStats() = 0;
	private:
		virtual void onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent) = 0;
		virtual void updateLighting() = 0;
		virtual void invalidateLighting(bool updateSkybox) = 0;
	};
}
