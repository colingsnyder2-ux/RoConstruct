// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// constructor is declared by brickcache-profile/ViewNew/BrickMesh.h (INFERRED there from the create calls 004e5574 /
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"
#include "ViewNew/BrickMesh.h"

// INFERRED: 0094065c is a second bevel switch set together with useBevels.
extern "C" bool g_flag_0094065c;

namespace RBX
{
	namespace ViewNew
	{
		extern bool useBevels;

		// 004d71a0 (INFERRED name)
		void setUseBevels(bool value)
		{
			g_flag_0094065c = value;
			useBevels = value;
		}
	}

	extern bool shadowsEnabled; // 0096de64 (INFERRED name, pbb-surface-profile/RenderLib/ViewBase2008.h)
	// INFERRED: 00942ec4 is the render-mode int; createMaterial 00551730 builds RenderNew materials when it is 0.
	extern int renderMode;

	namespace ViewNew
	{
		// INFERRED: original global float 00972758 (same name as ViewNewBrickCacheRecovery2008.cpp).
		extern float currentBevel;

		BrickMesh::BrickMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color, int a, int b,
		    int c, float scale)
		{
			meshKind = 1;

			if (a && b && c)
				buildBevel(size, surfaceTypes, color, a, b, c, scale);
			else
				buildBevel(size, surfaceTypes, color);

			if (shadowsEnabled && renderMode == 0)
			{
				G3D::Vector3 halfSize = size * 0.5f;
				buildShadowBox(
				    G3D::Vector3(halfSize.x - currentBevel, halfSize.y - currentBevel, halfSize.z - currentBevel),
				    shadowVertices, shadowIndices);
			}
		}
	}
}

// INFERRED: method/global names and constructor argument types, evidenced by original calls.
#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

inline bool Lookup::operator<(const Lookup& o) const
{
	if (size.x != o.size.x)
		return size.x < o.size.x;
	if (size.y != o.size.y)
		return size.y < o.size.y;
	if (size.z != o.size.z)
		return size.z < o.size.z;
	if (surfaceTypes.data != o.surfaceTypes.data)
		return surfaceTypes.data < o.surfaceTypes.data;
	return color.number < o.color.number;
}

namespace RBX
{
	namespace ViewNew
	{
		// INFERRED: original global accesses at 009413c0 / 0097275c / 00972758.
		extern bool buildingBevel;

		const float BrickMesh::normalPerturbation = 0.05f;
		const float BrickMesh::bevel = 0.0f;
	}
}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

// inline (tl lane, 12-13): still emitted (map<Lookup> uses it) with identical bytes, now select-any, so the
// ViewNewBrickMeshBuild2008 inline copy no longer clashes with a nodup copy; this obj links first and keeps the body.

namespace RBX
{
	namespace ViewNew
	{
		// INFERRED: original global accesses at 009413c0 / 0097275c / 00972758.

		G3D::ReferenceCountedPointer<RenderBase::Mesh> BrickMesh::create(
		    const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color)
		{
			Lookup lookup = {size, surfaceTypes, color};
			boost::call_once(initCache, cacheFlag);
			Cache* c = cache;
			boost::recursive_mutex::scoped_lock lock(c->mutex);
			Variations& variation = c->meshes[lookup];
			size_t index = variation.count == 4 ? G3D::iRandom(0, 3) : std::min(3, G3D::iRandom(0, 8));
			G3D::ReferenceCountedPointer<RenderBase::Mesh> thisMesh = variation.meshes[index];
			if (thisMesh.isNull())
			{
				buildingBevel = false;
				if (useBevels)
				{
					currentBevel = 0.065f;
					thisMesh = new BrickMesh(size, surfaceTypes, color, 0, 0, 0, 0.0f);
					currentBevel = 0.0f;
					buildingBevel = true;
					dynamic_cast<BrickMesh*>(thisMesh.getPointer())->buildBevel(size, surfaceTypes, color);
					buildingBevel = false;
				}
				else
				{
					currentBevel = 0.0f;
					thisMesh = new BrickMesh(size, surfaceTypes, color, 0, 0, 0, 0.0f);
				}
				variation.meshes[index] = thisMesh;
				variation.count++;
				if (++c->count % 100 == 0)
				{
					G3D::ReferenceCountedPointer<RenderBase::Mesh> keep = variation.meshes[index];
					releaseUnused();
				}
			}
			return thisMesh;
		}

		G3D::ReferenceCountedPointer<RenderBase::Mesh> createSpecialBrick(const G3D::Vector3& size,
		    RenderSurfaceTypes surfaceTypes, BrickColor color, const int* indices, const float* rectangles, const int* flags,
		    float scale)
		{
			// INFERRED: BrickMesh.h still declares the three table arguments as int
			int a = reinterpret_cast<int>(indices);
			int b = reinterpret_cast<int>(rectangles);
			int c = reinterpret_cast<int>(flags);
			G3D::ReferenceCountedPointer<RenderBase::Mesh> result;
			buildingBevel = false;
			if (useBevels)
			{
				currentBevel = 0.065f;
				result = new BrickMesh(size, surfaceTypes, color, a, b, c, scale);
				currentBevel = 0.0f;
				buildingBevel = true;
				dynamic_cast<BrickMesh*>(result.getPointer())->buildBevel(size, surfaceTypes, color, a, b, c, scale);
				buildingBevel = false;
			}
			else
			{
				currentBevel = 0.0f;
				result = new BrickMesh(size, surfaceTypes, color, a, b, c, scale);
			}
			return result;
		}
	}
}
