// ViewNew.h
// Declares ViewRbxGfx.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RenderLib/ViewBase.h"

struct NativeRenderSceneLayout;
namespace Ogre { class VisualEngine; }

namespace RBX
{
	namespace ViewNew
	{
		class ViewRbxGfx : public ViewBase
		{
			friend struct ::NativeRenderSceneLayout;
		private:
			bool skyValid;                                                  // +0x48 (cleared by invalidateLighting)

		public:
			// INFERRED: direct caller and 004d9e00 donor body establish method ABI.
			void updateSkybox(Ogre::VisualEngine*);
			// INFERRED: original render004daf10 directly calls004dab50 with VisualEngine context.
			void updateLighting(Ogre::VisualEngine*);
			ViewRbxGfx(boost::shared_ptr<DataModel> dataModel);             // 004d9990
			virtual ~ViewRbxGfx();                                          // 004db4f0 (??_G 004db5d0)
			virtual void render(G3D::RenderDevice* rd);                    // 004daf10
			virtual float getShadingQuality() const;                        // 0064a390 (folded)
			virtual float getMeshDetail() const;                            // 004d76d0
			virtual void updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance); // 004db660
			virtual void suppressSkybox();                                  // 004d9c90
			virtual Instance* getWorkspace();                               // 004d7370
			virtual RenderStats& getRenderStats();                          // 004db6f0
			// 004d71a0: sets global debug flags showFrameRate and showProfile
			static void setDebug(bool b);
		private:
			virtual void onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent); // 004db7c0
			virtual void updateLighting();                                  // 0047d410 (folded)
			virtual void invalidateLighting(bool updateSkybox);             // 004d7180
		};

		// INFERRED: globals at 0x94065c and 0x9413c0 set by ViewRbxGfx::setDebug (004d71a0)
		extern bool showFrameRate;
		extern bool showProfile;
	}
}
