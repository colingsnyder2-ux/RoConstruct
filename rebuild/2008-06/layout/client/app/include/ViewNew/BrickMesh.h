// BrickMesh.h
// The mesh of one brick.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "ViewNew/RenderBaseMesh.h"
#include <boost/thread/once.hpp>
#include "ViewNew/QuadVolume.h"
#include "v8datamodel/BrickColor.h"

namespace RBX
{
	namespace ViewNew
	{
		class BrickMesh : public RenderBase::Mesh
		{
		public:
			static const float normalPerturbation;    // 00826e3c
			static const float bevel;                 // 00826e38 (0.0f; read only by the PBB Face / Side strips)

			struct Cache;
		private:
			static Cache* cache;                      // 00972754
			static boost::once_flag cacheFlag;        // 00972870
			static void initCache();                  // 004e5360
			static void releaseUnused();              // 004e5710
		public:
			static void flushCache();                 // 004e5670
			static G3D::ReferenceCountedPointer<RenderBase::Mesh> create(const G3D::Vector3&, RenderSurfaceTypes, BrickColor); // 004e5a40
			// INFERRED: the names below. The three tables are the atlas index, atlas rectangle and orientation flags of each face.
			BrickMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color, const int* atlasIndices,
			    const G3D::Vector4* rectangles, const int* flags, float margin);                                              // 004e53c0
			void buildBevel(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color);                      // 004e2c80
			void buildBevel(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color, const int* atlasIndices,
			    const G3D::Vector4* rectangles, const int* flags, float margin);                                              // 004e3720
			void appendBevelQuad(LevelRef& level, int a, int b, int c, int d, int* corners);                                   // 004dcaa0
		private:
			static void extendTexture(unsigned destination, unsigned base, unsigned other, float margin); // inlined in 004e3720
		};
	}
}
