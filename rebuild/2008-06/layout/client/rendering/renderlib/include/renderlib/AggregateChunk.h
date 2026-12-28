// AggregateChunk.h
// Declares Chunk, AggregateChunk.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/ReferenceCount.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/GLight.h>
#include <G3D/Array.h>
#include <GLG3D/VAR.h>
#include "ViewNew/RenderBaseMesh.h"
#include "RenderLib/RenderStats.h"     // donor: RenderStats::chunkCount (0097288c) and the aggregate counters
#include <vector>

struct NativeRenderSceneLayout;

namespace G3D
{
	class RenderDevice;
}

namespace Ogre
{
	class RbxSubEntity; // incomplete: only owned through a pointer
	class RbxEntity; // Complete native class: OgreRbx/RbxEntity2008.h; include in callers. 
}

namespace RBX
{
	namespace RenderBase
	{
		class AggregateChunk;
		class MaterialBase; // RTTI .?AVMaterialBase@RenderBase@RBX@@; declared by the material owner (RenderLib/Material2008.h)

		// 00551730: new RenderNew::Material (0x18, ctor 007ad960) when the render-mode global 00942ec4 is 0, new
		// Render::Material (0x18, ctor 007b80a0) when it is 1, else throws std::exception; returns the raw pointer in eax
		// (cdecl, no arguments). Called by the AggregateChunk ctor 005520b5 and the ViewNew part chunks. The name is the
		// donor's analog, not proven by the image; the body is not recovered (the global is unnamed).
		MaterialBase* createMaterial();

		class __declspec(novtable) Chunk : public G3D::ReferenceCountedObject
		{
			friend struct ::NativeRenderSceneLayout;
		public:
			Ogre::RbxEntity* entity;                                  // +0x0c
			Ogre::RbxSubEntity* subEntity;                            // +0x10
		protected:
			float sortValue;                                          // +0x14 (0.0f; slots 8 / 9)
		public:
			const float polygonOffset;                                // +0x18
			float radius;                                             // +0x1c
			G3D::WeakReferenceCountedPointer<AggregateChunk> aggregate; // +0x20

		public:
			virtual ~Chunk();                                         // 004e81d0
			virtual bool cachesShadows() const
			{
				return false;
			}
			virtual void renderShadows(G3D::RenderDevice* rd, const G3D::GLight& light, bool caps, float shadowVertexDistance)
			{
			}
			virtual bool castsShadows() const = 0;
			virtual bool cullable() const = 0;
			virtual G3D::ReferenceCountedPointer<MaterialBase> getMaterial() = 0;
			virtual G3D::ReferenceCountedPointer<Mesh> getMesh() = 0;
			virtual const G3D::CoordinateFrame& cframe() = 0;
#ifdef CHUNK_HEADER_INLINES_SORT_VALUE
			// Inline in the 2008 header: the Part constructor 004ebcc0 inlines the devirtualized pair (fld / fstp
			// [esi+0x14]); 004e5b60 / 004e5b70 are their vtable copies. Transitional switch for units that need the
			// inline form while SceneManager2008.cpp still defines them out of line (proposal: make this unconditional
			// and drop those two definitions).
			virtual void setSortValue(float value)                    // 004e5b60
			{
				sortValue = value;
			}
			virtual float getSortValue() const                        // 004e5b70
			{
				return sortValue;
			}
#else
			virtual void setSortValue(float value);                   // 004e5b60
			virtual float getSortValue() const;                       // 004e5b70
#endif

			// SimpleSceneManager::invalidateModel 004d7320 (inlined there)
			void releaseEntity(); // Inline definition in SceneManager2008.cpp, its only caller unit.

			Chunk(float polygonOffset);                               // 004e8160
		};

		class AggregateChunk : public Chunk
		{
			friend struct ::NativeRenderSceneLayout;
		private:
			G3D::ReferenceCountedPointer<MaterialBase> material;         // +0x28
			G3D::ReferenceCountedPointer<Mesh> mesh;                 // +0x2c
			G3D::CoordinateFrame _cframe;                            // +0x30
			bool _castsShadows;                                      // +0x60
			bool _cullable;                                          // +0x61
			G3D::GLight shadowSource;                                // +0x68
			G3D::VAR shadowVAR;                                      // +0xb8
			// Element type int: renderShadows 00552612 sends it through 005029c0, the G3D library
			// RenderDevice::sendIndices<int>(Primitive, const Array<int>&) (library-replay identity).
			G3D::Array<int> shadowIndexArray;                        // +0xd8
			G3D::Array<unsigned short> shadowIndexArray16;           // +0xe4
		public:
			std::vector<G3D::ReferenceCountedPointer<Chunk> > components; // +0xf0
			static bool randomColors;                                // 009738a0 (read by the ctor 0055203b / 005520a6)

		public:
			virtual ~AggregateChunk();                               // 00552160
			virtual bool cachesShadows() const;                      // 005526d0
			virtual void renderShadows(G3D::RenderDevice* rd, const G3D::GLight& light, bool caps, float shadowVertexDistance); // 00552300
			virtual bool castsShadows() const;                       // 00552690
			virtual bool cullable() const;                           // 005526b0
			virtual G3D::ReferenceCountedPointer<MaterialBase> getMaterial(); // 005526e0
			virtual G3D::ReferenceCountedPointer<Mesh> getMesh();    // 00552720
			virtual const G3D::CoordinateFrame& cframe();            // 00552760

			void makeMesh(); // 00552270: original Bucket::optimize calls at 00540087.
			AggregateChunk(const G3D::ReferenceCountedPointer<Chunk>& firstChunk); // 00551f30
		};
	}
}
