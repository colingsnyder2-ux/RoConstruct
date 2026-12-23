// =============================================================================
// SphereMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/SphereMesh.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "ViewNew/SphereMesh.h"
#include "ViewNew/QuadVolumeFace.h"

namespace RBX
{
	namespace ViewNew
	{
		static void SphereTransform(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex, const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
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

		SphereMesh::SphereMesh(const G3D::Vector3& diameter, RenderSurfaceTypes surfaceTypes)
		{
			meshKind = 2;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			SphereBuilder builder(levels.last(), diameter, surfaceTypes, 6);
			builder.build(LevelBuilder::Surface);
		}

		SphereMesh::SphereMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			if (false) {
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> tempShadowLevel = new RenderBase::Mesh::Level(G3D::RenderDevice::TRIANGLES);
				SphereBuilder builder(tempShadowLevel, size, RenderSurfaceTypes(), 3);
				builder.build(LevelBuilder::Shadow);
				computeShadowSurface(tempShadowLevel);
			}

			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			SphereBuilder builder(level, size, RenderSurfaceTypes(), 6);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		SphereMesh::SphereMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			SphereBuilder builder(level, size, RenderSurfaceTypes(), 6);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}
