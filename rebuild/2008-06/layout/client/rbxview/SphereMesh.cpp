// SphereMesh.cpp
// Builds sphere meshes for surfaces, decals and tiled textures.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/SphereMesh.h"
#include "ViewNew/QuadVolumeFace.h"

namespace RBX
{
	namespace ViewNew
	{
		// Pushes each vertex out onto the sphere and sets its normal.
		static void SphereTransform(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			G3D::Vector3 newNormal = vertex.direction();
			normal = newNormal;
			vertex = newNormal * radius;
		}

		void SphereBuilder::buildRight(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildTop(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildBack(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Z>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildLeft(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X_NEG>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildBottom(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y_NEG>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		void SphereBuilder::buildFront(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Z_NEG>(&SphereTransform, G3D::Vector2int16(e, e), purpose);
		}

		// Builds the full sphere surface.
		SphereMesh::SphereMesh(const G3D::Vector3& diameter, RenderSurfaceTypes surfaceTypes)
		{
			meshKind = 2;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			SphereBuilder builder(levels.last(), diameter, surfaceTypes, 6);
			builder.build(LevelBuilder::Surface);
		}

		// Builds a sphere face patch for a decal.
		SphereMesh::SphereMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			if (false)
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> tempShadowLevel =
				    new RenderBase::Mesh::Level(G3D::RenderDevice::TRIANGLES);
				SphereBuilder builder(tempShadowLevel, size, RenderSurfaceTypes(), 3);
				builder.build(LevelBuilder::Shadow);
				computeShadowSurface(tempShadowLevel);
			}

			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			SphereBuilder builder(level, size, RenderSurfaceTypes(), 6);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds a sphere face patch with a tiled texture.
		SphereMesh::SphereMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			SphereBuilder builder(level, size, RenderSurfaceTypes(), 6);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}

#include "ViewNew/FileMesh.h"

namespace RBX
{
	namespace ViewNew
	{
		// Fetches and parses a mesh file, scaling its vertices; returns false on failure.
		bool FileMesh::loadFromMeshFile(ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile)
		{
			try
			{
				std::string filename;
				if (provider->requestContentFile(meshFile, filename) != Succeeded)
					return false;

				G3D::ReferenceCountedPointer<Level> level = new Level(G3D::RenderDevice::TRIANGLES);
				levels.append(level);

				std::vector<unsigned int> vertices;

				FILE* f = fopen(filename.c_str(), "r");
				fscanf(f, "version 1.00\n");
				int numFaces;
				fscanf(f, "%d\n", &numFaces);

				for (int i = 0; i < numFaces; i++)
				{
					for (int j = 0; j < 3; j++)
					{
						float vx, vy, vz, nx, ny, nz, tu, tv, tw;
						fscanf(f, "[%f,%f,%f][%f,%f,%f][%f,%f,%f]", &vx, &vy, &vz, &nx, &ny, &nz, &tu, &tv, &tw);

						G3D::Vector3 vertex = G3D::Vector3(vx, vy, vz) * 0.5f;
						G3D::Vector2 tex(tu, 1.0f - tv);
						G3D::Vector3 normal = G3D::Vector3(nx, ny, nz).direction();
						vertices.push_back(allocVertex(vertex * scale, normal, tex, true));
					}

					level->indexArray.append(
					    allocVertex(vertices[0], 1), allocVertex(vertices[1], 1), allocVertex(vertices[2], 1));

					for (int k = 0; k < 3; k++)
						freeVertex(vertices[k]);

					vertices.clear();
				}

				fclose(f);
			}
			catch (std::exception&)
			{
				return false;
			}
			return true;
		}

		// Creates a mesh from a file, or null if loading fails.
		G3D::ReferenceCountedPointer<RenderBase::Mesh> FileMesh::create(
		    ContentProvider* provider, const G3D::Vector3& scale, MeshId meshFile)
		{
			FileMesh* newMesh = new FileMesh;
			G3D::ReferenceCountedPointer<FileMesh> mesh = newMesh;

			if (!newMesh->loadFromMeshFile(provider, scale, meshFile))
				return NULL;
			else
				return mesh;
		}
	}
}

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
