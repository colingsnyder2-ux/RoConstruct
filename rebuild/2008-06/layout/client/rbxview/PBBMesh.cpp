// PBBMesh.cpp
// Builds box part meshes and their shadow geometry.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/PBBMesh.h"
#include "ViewNew/BrickMeshCache.h"
#include "RenderLib/ViewBase.h"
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

#include "ViewNew/BevelMesh.h"

namespace RBX
{
	namespace ViewNew
	{
		// Builds the faces, then adds edge quads and corner triangles when the box is bevelled.
		void BevelMesh::Builder::build(Purpose purpose)
		{
			LevelBuilder::build(purpose);
			if (bevel > 0.0f)
			{
				appendQuadFromIndexArray(0, 3, 5, 4);
				appendQuadFromIndexArray(4, 7, 8, 11);
				appendQuadFromIndexArray(11, 10, 1, 0);
				appendQuadFromIndexArray(7, 6, 12, 15);
				appendQuadFromIndexArray(16, 19, 10, 9);
				appendQuadFromIndexArray(3, 2, 21, 20);
				appendQuadFromIndexArray(19, 18, 2, 1);
				appendQuadFromIndexArray(6, 5, 20, 23);
				appendQuadFromIndexArray(15, 14, 9, 8);
				appendQuadFromIndexArray(14, 13, 17, 16);
				appendQuadFromIndexArray(18, 17, 22, 21);
				appendQuadFromIndexArray(23, 22, 13, 12);
				appendQuadFromIndexArray(0, 4, 11);
				appendQuadFromIndexArray(5, 3, 20);
				appendQuadFromIndexArray(1, 10, 19);
				appendQuadFromIndexArray(2, 18, 21);
				appendQuadFromIndexArray(15, 8, 7);
				appendQuadFromIndexArray(12, 6, 23);
				appendQuadFromIndexArray(14, 16, 9);
				appendQuadFromIndexArray(13, 22, 17);
			}
		}
	}
}
