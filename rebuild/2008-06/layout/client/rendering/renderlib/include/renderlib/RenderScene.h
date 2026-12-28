// RenderScene.h
// Declares RenderSceneBase.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Array.h>
#include <G3D/Color3.h>
#include <G3D/Color4.h>
#include <G3D/ReferenceCount.h>
#include <G3D/GCamera.h>
#include <GLG3D/Sky.h>
#include <GLG3D/LightingParameters.h>
#include "RenderLib/AggregateChunk.h"
#include "RenderLib/RenderStats.h"     // donor RenderStats (6 Stopwatch + 10 ints = 0x238; ctor 00501c30)

struct NativeRenderSceneLayout;

namespace G3D
{
	class RenderDevice;
}

namespace RBX
{
	namespace RenderBase
	{
		class SceneManager;

		class RenderSceneBase
		{
			friend class SceneManager;
			friend struct ::NativeRenderSceneLayout;

		protected:
			// Read directly by the derived RenderNew::RenderScene::render 007ab0a0 ([ebp+8] / [ebp+0xc] at 007ab4dc /
			// 007ab645 / 007acb3c); the 2007 analog (openrbx RenderLibNew/RenderScene.cpp) uses it as a direct member.
			G3D::Array<G3D::ReferenceCountedPointer<Chunk> > chunkArray;   // +0x08
		public:
			G3D::Color4 colorClearValue;                                     // +0x14
		protected:
			float shadingQuality;                                            // +0x24
			float meshDetail;                                                // +0x28
		public:
			RenderStats renderStats;                                         // +0x30

		public:
			RenderSceneBase();                                               // 00504fd0
			virtual ~RenderSceneBase()                                       // 005039d0 (??_G 00503a30)
			{
				// header-inline: Render::RenderScene 00503a60 and RenderNew::RenderScene 007aaa30 inline it (vptr
				// 00827424, then the chunk Array dtor); the out-of-line copy 005039d0 serves their EH unwind funclets
				// (007cb533, 007ed3f3).
			}

			virtual void presetLighting(G3D::ReferenceCountedPointer<G3D::Sky> sky, G3D::LightingParameters skyParameters,
			                            G3D::Color3 ambientTop, G3D::Color3 ambientBottom);   // 005039e0
			virtual void setThrottle(float shadingQuality, float meshDetail, bool shadows, float cameraDistance) = 0;
			virtual float getShadingQuality() const                          // 00503cb0 (folded)
			{
				return shadingQuality;
			}
			virtual float getMeshDetail() const                              // 007b76d0 (folded)
			{
				return meshDetail;
			}
			virtual void render(G3D::RenderDevice* rd, const G3D::GCamera& camera) = 0;
		};
	}
}
