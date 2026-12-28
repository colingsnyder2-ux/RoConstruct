// RbxSky.h
// Declares RbxSky.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <vector>
#include <OgrePrerequisites.h>
#include <OgreTexture.h>
#include <OgreMaterial.h>
#include <OgreVector3.h>
#include <OgreRenderQueue.h>
namespace G3D { class LightingParameters; }

namespace Ogre
{
	class VisualEngine;     // OgreRbx/VisualEngine2008.h

	class RbxSky
	{
	public:
		RbxSky(SceneManager* sceneManager, const String& path, bool enabled);   // 0067fd60
		virtual ~RbxSky();                                                      // 0067fb50 (??_G 0067fd40)
		void update(Camera* camera, RenderQueue* queue, RenderQueueGroupID qid);   // 0067f850
		void setLighting(VisualEngine* engine, const G3D::LightingParameters& lighting);   // 0067f7f0 (004daef2)
	protected:
		void updateMoonAndStars(VisualEngine* engine, const G3D::LightingParameters& lighting);   // 0067f230
		void updateSun(VisualEngine* engine, const G3D::LightingParameters& lighting);            // 0067f550

		TexturePtr mSunTexture;                 // +0x04
		TexturePtr mMoonTexture;                // +0x10
		TexturePtr mSpareTexture;               // +0x1c (constructed / destroyed only)
		TexturePtr mSunRaysTexture;             // +0x28
		BillboardSet* mSun;                     // +0x34
		BillboardSet* mMoon;                    // +0x38
		BillboardSet* mSunRays;                 // +0x3c
		SceneNode* mSunNode;                    // +0x40
		SceneNode* mMoonNode;                   // +0x44
		SceneNode* mStarsNode;                  // +0x48
		SceneNode* mSkyNode;                    // +0x4c
		void* mUnderived50;                     // +0x50 INFERRED (owner rule 2026-11-11): 4 bytes never accessed; type/name unknown
		MaterialPtr mSunMaterial;               // +0x54
		MaterialPtr mSunRaysMaterial;           // +0x60
		MaterialPtr mMoonMaterial;              // +0x6c
		MaterialPtr mStarsMaterial;             // +0x78
		bool mSunRaysVisible;                   // +0x84
		bool mStarsVisible;                     // +0x85
		std::vector<Vector3> mStarPositions;    // +0x88
		std::vector<float> mStarIntensities;    // +0xa0
		bool mEnabled;                          // +0xb8
		Vector3 mSunPosition;                   // +0xbc
		Vector3 mMoonPosition;                  // +0xc8
	};
	typedef char RbxSky2008Size[(sizeof(RbxSky) == 0xd4) ? 1 : -1];
}
