// BrickMesh.h
// The mesh of one brick.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "ViewNew/RenderBaseMesh.h"
#include <boost/thread/once.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include <map>
#include <vector>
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

struct Lookup
{
	G3D::Vector3 size;                                // +0x00
	RBX::ViewNew::RenderSurfaceTypes surfaceTypes;    // +0x0c
	RBX::BrickColor color;                            // +0x10

	bool operator<(const Lookup& other) const;
};

struct Variations
{
	int count;                                                       // +0x00
	G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh> meshes[4];   // +0x04

	Variations()
		: count(0)
	{
	}
};

namespace RBX
{
	namespace ViewNew
	{
		struct BrickMesh::Cache
		{
			std::map<Lookup, Variations> meshes;   // +0x00
			boost::recursive_mutex mutex;          // +0x20
			int count;                             // +0x2c

			Cache()                                // 004e5300
				: count(0)
			{
			}
		};

		void buildShadowBox(const G3D::Vector3& halfSize, std::vector<G3D::Vector3>& vertices, std::vector<unsigned short>& indices); // 004e3570
	}
}

namespace RBX
{
	namespace ViewNew
	{
		extern const float atlasRects[72];
		extern const int torsoIndices[6];
		extern const int rightArmIndices[6];
		extern const int leftArmIndices[6];
		extern const int rightLegIndices[6];
		extern const int leftLegIndices[6];
		extern const int torsoFlags[6];
		extern const int rightArmFlags[6];
		extern const int leftArmFlags[6];
		extern const int rightLegFlags[6];
		extern const int leftLegFlags[6];
	}
}

#include "ViewNew/MeshFactory.h"

namespace RBX
{
	namespace ViewNew
	{
		class CylinderBuilder : public LevelBuilder
		{
		public:
			const size_t elements;                                // +0x20
		public:
			CylinderBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size, RenderSurfaceTypes surfaceTypes, size_t slices); // 004fd430
		protected:
			virtual void buildRight(Purpose purpose);             // 004fd590
			virtual void buildTop(Purpose purpose);               // 004fd5c0
			virtual void buildBack(Purpose purpose);              // 004fd5f0
			virtual void buildLeft(Purpose purpose);              // 004fd620
			virtual void buildBottom(Purpose purpose);            // 004fd650
			virtual void buildFront(Purpose purpose);             // 004fd680
		};

		class CylinderAlongXMesh : public RenderBase::Mesh, public MeshFactory<CylinderAlongXMesh, 1>
		{
		public:
			CylinderAlongXMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes);                     // 004fd6b0
			CylinderAlongXMesh(const G3D::Vector3& size, NormalId decalFace);                                  // 004fd800
			CylinderAlongXMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile); // 004fd960
		};
	}
}

#include "util/ContentProvider.h"
#include "util/MeshId.h"

namespace RBX
{
	namespace ViewNew
	{
		class FileMesh : public RenderBase::Mesh
		{
		public:
			FileMesh() {}
			bool loadFromMeshFile(ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile);  // 00500780
		public:
			static G3D::ReferenceCountedPointer<RenderBase::Mesh> create(ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile);  // 00500b90
		};
	}
}


namespace RBX
{
	namespace ViewNew
	{
		class HeadBuilder : public LevelBuilder
		{
		public:
			const float bevel;                                    // +0x20
			const int elements;                                   // +0x24 (signed: the face slots compute (elements + 1) / 2 with cdq / sar)
		public:
			HeadBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level, G3D::Vector3 size, RenderSurfaceTypes surfaceTypes, size_t elements, float bevel); // 004fdaf0
		protected:
			virtual void buildTop(Purpose purpose);               // 00500020
			virtual void buildBottom(Purpose purpose);            // 00500050
			virtual void buildLeft(Purpose purpose);              // 00500080
			virtual void buildRight(Purpose purpose);             // 005000c0
			virtual void buildFront(Purpose purpose);             // 00500100
			virtual void buildBack(Purpose purpose);              // 00500140
		};

		class HeadMesh : public RenderBase::Mesh, public MeshFactory<HeadMesh, 1>
		{
		public:
			HeadMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes);                      // 00500180
			HeadMesh(const G3D::Vector3& size, NormalId decalFace);                                   // 00500350
			HeadMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile); // 005004d0
		};
	}
}


namespace RBX
{
	namespace ViewNew
	{
		class SphereBuilder : public LevelBuilder
		{
		public:
			const int elements;                                   // +0x20
		public:
			SphereBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size, RenderSurfaceTypes surfaceTypes, int elements)
				: LevelBuilder(level, size, surfaceTypes),
				  elements(elements)
			{
			}
		protected:
			virtual void buildRight(Purpose purpose);             // 004fce90
			virtual void buildTop(Purpose purpose);               // 004fcec0
			virtual void buildBack(Purpose purpose);              // 004fcef0
			virtual void buildLeft(Purpose purpose);              // 004fcf20
			virtual void buildBottom(Purpose purpose);            // 004fcf50
			virtual void buildFront(Purpose purpose);             // 004fcf80
		};

		class SphereMesh : public RenderBase::Mesh, public MeshFactory<SphereMesh, 1>
		{
		public:
			SphereMesh(const G3D::Vector3& diameter, RenderSurfaceTypes surfaceTypes);                       // 004fcfb0
			SphereMesh(const G3D::Vector3& size, NormalId decalFace);                                        // 004fd110
			SphereMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile);    // 004fd270
		};
	}
}

#include "ViewNew/BevelMesh.h"

namespace RBX
{
	namespace ViewNew
	{
		class TorsoBuilder : public BevelMesh::Builder
		{
		public:
			const float shoulderInset;                            // +0x24
		public:
			TorsoBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size, RenderSurfaceTypes surfaceTypes, float bevel, float shoulderInset)
				: Builder(level, size, surfaceTypes, bevel),
				  shoulderInset(shoulderInset)
			{
			}
		protected:
			virtual void buildRight(Purpose purpose);             // 004fa050
			virtual void buildTop(Purpose purpose);               // 004fa090
			virtual void buildBack(Purpose purpose);              // 004fa0d0
			virtual void buildLeft(Purpose purpose);              // 004fa110
			virtual void buildBottom(Purpose purpose);            // 004faaf0
			virtual void buildFront(Purpose purpose);             // 004fa150
		};

		class TorsoMesh : public BevelMesh, public MeshFactory<TorsoMesh, 1>
		{
		public:
			TorsoMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes);                      // 004fa590
			TorsoMesh(const G3D::Vector3& size, NormalId decalFace);                                   // 004fa700
			TorsoMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile); // 004fa880
		};
	}
}


namespace RBX
{
	namespace ViewNew
	{
		class WedgeBuilder : public BevelMesh::Builder
		{
		public:
			WedgeBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size, RenderSurfaceTypes surfaceTypes, float bevel)
				: Builder(level, size, surfaceTypes, bevel)
			{
			}
		protected:
			virtual void buildRight(Purpose purpose);             // 004f6e90
			virtual void buildTop(Purpose purpose);               // 004f6ee0
			virtual void buildBack(Purpose purpose);              // 004f7d30
			virtual void buildLeft(Purpose purpose);              // 004f6f20
			virtual void buildBottom(Purpose purpose);            // 004f7d60
			virtual void buildFront(Purpose purpose);             // 004f6f60
		};

		class WedgeMesh : public BevelMesh, public MeshFactory<WedgeMesh, 1>
		{
		public:
			WedgeMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes);                      // 004f7780
			WedgeMesh(const G3D::Vector3& size, NormalId decalFace);                                   // 004f78d0
			WedgeMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile); // 004f7a30
		};
	}
}
