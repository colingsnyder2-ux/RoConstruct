// RbxEntity.h
// Declares RbxEntity.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "RenamedMembers.h"
// Ogre::RbxEntity, June 2008 executable-local Entity extension.
// Target proof: 0067d1f0 constructs Entity then writes derived state through
// +0x274..+0x2b8; allocation is 0x2bc. 0067d420 destroys AxisAlignedBox at
// +0x27c and the debug std::vector ABI at +0x2a4. 0067daf0 writes byte
// elements through +0x2b0; 007acbfb writes the +0x279 byte flag.
#include <OgreEntity.h>
#include <OgreAxisAlignedBox.h>
#include <vector>
namespace RBX
{
	class AdornRbxGfx;
}

namespace RBX
{
	namespace RenderNew
	{
		class RenderScene;   // RenderLib/RenderSceneNew2008.h
	}
}

namespace Ogre
{
	class RbxSubEntity;
	class FrameHistory;    // OgreRbx/VisualEngine2008.h

	class RbxEntity : public Entity
	{
		// RenderScene::render 007ab0a0 reads mBounds (007ab594 / 007ac658 / 007ac6f0) and writes mCameraNotified,
		// mLodBudget and mMinimumLod (007acbfb / 007acc29 / 007acc35); updateLights 007a9d30 reads mBounds.
		friend class RBX::RenderNew::RenderScene;
		friend class RBX::AdornRbxGfx;   // INFERRED: ctor 00674210 writes +0x278 / +0x27a

		FrameHistory* mHistory;                 // +0x274, non-owning; INFERRED type: collect 0067e2f0 calls FrameHistory::get 00678630 on it
		bool mVisibilityCulling;                // +0x278
		bool mCameraNotified;                   // +0x279
		bool mRecordHistory;                    // +0x27a
		AxisAlignedBox mBounds;                 // +0x27c
		Real mLodBudget;                        // +0x29c
		int mMinimumLod;                        // +0x2a0
		std::vector<unsigned char> mVisibility; // +0x2a4, byte element accesses proven

	public:
		void setFrameHistory(FrameHistory* history); // INFERRED name; original stores argument at +0x274.
		void removeSubEntity(RbxSubEntity* subEntity); // 0067d2d0; existing Chunk destructor call proves declaration.
		void addSubEntity(RbxSubEntity* subEntity); // INFERRED: appends to the inherited subentity list.
		void clearSubEntities(); // INFERRED: clears inherited subentities; called at 00671fc0.
		void setMesh(MeshPtr mesh); // INFERRED: 0067c520 assigns inherited Entity::mMesh.
		RbxEntity();                            // 0067d1f0
		// INFERRED: names. RenderScene::render 007ab0a0 is exact only when these fields go through inline accessors.
		const AxisAlignedBox& getBounds() const { return mBounds; }
		void setCameraNotified(bool notified) { mCameraNotified = notified; }
		void setLodBudget(Real budget) { mLodBudget = budget; }
		void setMinimumLod(int lod) { mMinimumLod = lod; }
		virtual ~RbxEntity();                   // 0067d420
		virtual void _notifyCurrentCamera(Camera* camera); // slot 24, 0067c570
		virtual void _updateRenderQueue(RenderQueue* queue); // slot 28, 0067d010
		virtual void updateForCamera(Camera* camera); // slot 53; name not recovered
		virtual void setSubEntitiesVisible(bool visible);  // slot 54; name not recovered
		SubEntity* createSubEntity(SubMesh* subMesh, unsigned int lod); // 0067d9b0
		// Direct call 00696269 -> 0067e2f0 proves this exact non-virtual ABI.
		// Its body remains unrecovered; declaration enables its proven SceneManager caller.
		void collect(Camera* camera, Light* light, std::vector<ShadowCaster*>& output);             // 0067e2f0 (registry mangled name: non-const)
	public:
		void mergeBounds(Ogre::AxisAlignedBox box);   // INFERRED: 007a9c40, placeholder name (identity tier), body byte-proved (Inferred_007a9c40.cpp)
	};

	typedef char RbxEntity2008Size[(sizeof(RbxEntity) == 0x2bc) ? 1 : -1];
}
