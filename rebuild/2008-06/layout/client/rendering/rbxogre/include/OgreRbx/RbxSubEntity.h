// RbxSubEntity.h
// Declares RbxSubEntity, RbxSubEntityShadowRenderable.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <OgreSubEntity.h>
#include <OgreShadowCaster.h>
#include <OgreMatrix4.h>
#include <OgreHardwareVertexBuffer.h>

namespace RBX
{
	namespace RenderNew
	{
		class RenderScene;   // RenderLib/RenderSceneNew2008.h
	}
	class AdornRbxGfx;       // RbxGraphics/AdornRbxGfx2008.h
}

namespace Ogre
{
	class RbxSubEntity : public SubEntity, public ShadowCaster
	{
		friend class RbxEntity;   // updateForCamera reads mTransform (+0xf0)
		friend class RbxSceneManager;   // renderSingleObject 0069bc50 copies mTransform (+0xf0)
		// RenderScene::render 007ab0a0 writes mCastShadows (+0x13c, 007ac5b1 / 007ac61c / 007ac630), mShadowSubMesh
		// (+0x140 = Mesh +0x80, 007ac600) and mTransform (+0xf0, rep movsd of a Matrix4 at 007aca5f).
		friend class RBX::RenderNew::RenderScene;
		// INFERRED: AdornRbxGfx::addMesh 00671f00 copies a Matrix4 into mTransform (+0xf0, rep movsd at 00671f54).
		friend class RBX::AdornRbxGfx;

	public:
		class RbxSubEntityShadowRenderable : public ShadowRenderable
		{

		protected:
			HardwareVertexBufferSharedPtr mPositionBuffer;                  // +0x4c
			HardwareVertexBufferSharedPtr mWBuffer;                         // +0x58
			const VertexData* mCurrentVertexData;                           // +0x64
			unsigned short mOriginalPosBufferBinding;                       // +0x68
			RbxSubEntity* mSubEntity;                                       // +0x6c (size 0x70)

		public:
			RbxSubEntityShadowRenderable(Entity* parent, HardwareIndexBufferSharedPtr* indexBuffer,
			                             const VertexData* vertexData, bool createSeparateLightCap,
			                             RbxSubEntity* subEntity, bool isLightCap = false);   // 006851d0
			~RbxSubEntityShadowRenderable();                                 // 006853a0 (??_G 00685640)
			void getWorldTransforms(Matrix4* xform) const;                   // slot 4  00685450
			const Quaternion& getWorldOrientation(void) const;               // slot 5  00685460
			const Vector3& getWorldPosition(void) const;                     // slot 6  00685470
			HardwareVertexBufferSharedPtr getPositionBuffer(void);           // 00684fa0
			bool isVisible(void) const;                                      // slot 16 00685480
		};

		RbxSubEntity(Entity* parent);                                        // 00685660
		RbxSubEntity(Entity* parent, SubMesh* subMesh, int lod);             // 00685850
		virtual ~RbxSubEntity();                                             // 00685910 (??_G 00685a20)

		// Renderable / SubEntity overrides
		void getRenderOperation(RenderOperation& op);                        // slot 3  00684fd0
		void getWorldTransforms(Matrix4* xform) const;                       // slot 4  00685710
		const Quaternion& getWorldOrientation(void) const;                   // slot 5  00685730
		// 006857e0: inline emission preserves the original static guard/read order.
		const Vector3& getWorldPosition(void) const
		{
			static Vector3 position = mTransform.getTrans();
			return position;
		}
		Real getSquaredViewDepth(const Camera* cam) const;                   // slot 8  00685010
		virtual void setCustomValue(Real value);                             // slot 18 00685820
		virtual Real getCustomValue(void) const;                             // slot 19 00685830

		// ShadowCaster overrides
		bool getCastShadows(void) const;                                     // 00685700
		EdgeData* getEdgeList(void);                                         // 00685170
		bool hasEdgeList(void);                                              // 006851a0
		const AxisAlignedBox& getWorldBoundingBox(bool derive = false) const;   // 00685490
		const AxisAlignedBox& getLightCapBounds(void) const;                 // 00685100
		const AxisAlignedBox& getDarkCapBounds(const Light& light, Real dirLightExtrusionDist) const;   // 00685590
		ShadowRenderableListIterator getShadowVolumeRenderableIterator(
			ShadowTechnique shadowTechnique, const Light* light, HardwareIndexBufferSharedPtr* indexBuffer,
			bool extrudeVertices, Real extrusionDistance, unsigned long flags = 0);   // 00685a40 (not built)
		Real getPointExtrusionDistance(const Light* l) const;                // 00685110

		void setMaterial(const MaterialPtr& material);                       // 006850a0
		void setSubMesh(int lod, SubMesh* subMesh);                          // 006850b0
		// INFERRED: AdornRbxGfx::addMesh 00671f00 calls a 10-byte out-of-line setter 004208f0 (identical-code-folded,
		// `mov [ecx+0x54], arg; ret 4`) with Mesh::getSubMesh(i): SubEntity::mSubMesh (+0x54, lod 0) on this class.
		void setSubMesh(SubMesh* subMesh);                                   // 004208f0
		SubMesh* getSubMesh(int lod);                                        // 006850d0
		void setLod(int lod);                                                // 006850f0
		// INFERRED: names. RenderScene::render 007ab0a0 is exact only when these fields go through inline accessors.
		void setTransform(const Matrix4& transform) { mTransform = transform; }
		void setShadowSubMesh(SubMesh* subMesh) { mShadowSubMesh = subMesh; }
		void setCastShadows(bool castShadows) { mCastShadows = castShadows; }
		SubMesh* getCoarsestSubMesh(void);                                   // 00685140

	protected:
		Matrix4 mTransform;                                                  // +0xf0
		SubMesh* mLodSubMeshes[1];                                           // +0x130 (lod 1)
		int mLod;                                                            // +0x134
		Real mCustomValue;                                                   // +0x138
		bool mCastShadows;                                                   // +0x13c
		SubMesh* mShadowSubMesh;                                             // +0x140
		ShadowRenderableList mShadowRenderables;                             // +0x144 (size 0x15c)
		SubMesh* getCurrentSubMesh(void) const;                              // codegen helper, inlined into 00685a40
	};
}
