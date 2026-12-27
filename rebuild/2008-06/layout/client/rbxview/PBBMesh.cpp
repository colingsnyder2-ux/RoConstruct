// PBBMesh.cpp
// Builds box part meshes and their shadow geometry.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /GS- /EHsc /MD /fp:fast /I{headers}/variants/pbb-surface-profile /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
#include "ViewNew/PBBMesh.h"
#include "ViewNewBrickBuild2008/BrickMeshCache2008.h"
#include "RenderLib/ViewBase2008.h"
#include "util/GuidRegistry.h"

namespace RBX
{
	namespace ViewNew
	{
		// Builds the full box mesh with surface types, plus a shadow box when shadows are on.
		PBBMesh::PBBMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
				    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
				levels.push_back(level);

				PBBBuilder builder(level, size, surfaceTypes);
				builder.build(LevelBuilder::Surface);
			}

			if (ViewBase::getShadowsEnabled())
				buildShadowBox(size * 0.5f, shadowVertices, shadowIndices);
		}

		// Builds only one box face for a decal.
		PBBMesh::PBBMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			PBBBuilder builder(level, size, RenderSurfaceTypes());
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one box face with tiled texture coordinates.
		PBBMesh::PBBMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			PBBBuilder builder(level, size, RenderSurfaceTypes());
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;
			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}

struct RefBase
{
	virtual void destroy(int del) = 0;
};

struct RefNode
{
	RefBase* obj;
	RefNode* next;
};

struct RefCount
{
	void* vt;
	long count;
	RefNode* nodes;
};

// Releases a counted reference, notifying weak holders and destroying the object at zero.
static void releaseRef(RefCount** slot)
{
	RefCount* rc = *slot;
	if (!rc)
		return;
	if (rc->count != 1)
	{
		*slot = 0;
		return;
	}
	if (InterlockedDecrement(&rc->count) == 0)
	{
		RefNode* n = rc->nodes;
		while (n)
		{
			RefNode* cur = n;
			cur->obj->destroy(0);
			n = n->next;
			operator delete(cur);
		}
		(*(void (**)(RefCount*, int))(*(void***)rc))(rc, 1);
	}
	*slot = 0;
}
