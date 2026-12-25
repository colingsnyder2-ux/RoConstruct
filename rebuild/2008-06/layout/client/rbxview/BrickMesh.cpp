// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// constructor is declared by brickcache-profile/ViewNew/BrickMesh.h (INFERRED there from the create calls 004e5574 /
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"
#include "ViewNew/BrickMesh.h"

namespace RBX
{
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
		extern bool useBevels;
		extern bool buildingBevel;
		extern float currentBevel;
	}
}

// ---- merged from ClassStaticsView.cpp ----
namespace RBX
{
	namespace ViewNew
	{
		const float BrickMesh::normalPerturbation = 0.05f;
		const float BrickMesh::bevel = 0.0f;
	}
}
