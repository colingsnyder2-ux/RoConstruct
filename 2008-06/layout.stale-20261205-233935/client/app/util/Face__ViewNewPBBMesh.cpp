// =============================================================================
// Face__ViewNewPBBMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Face__ViewNewPBBMesh.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "ViewNew/PBBMesh.h"
#include "ViewNew/QuadVolumeFace.h"
#include "ViewNew/BrickMesh.h"
#include <G3D/g3dmath.h>
#include <algorithm>

namespace RBX
{
	namespace ViewNew
	{
		class Face
		{
		protected:
			G3D::Vector2 perturbation;
			bool bulge[2];
		public:
			Face()                                                // 004f2030
			{
				perturbation.x = G3D::uniformRandom(-BrickMesh::normalPerturbation, BrickMesh::normalPerturbation);
				perturbation.y = G3D::uniformRandom(-BrickMesh::normalPerturbation, BrickMesh::normalPerturbation);
				bulge[0] = G3D::uniformRandom() > 0.5f;
				bulge[1] = G3D::uniformRandom() > 0.5f;
			}
			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2&, const G3D::Vector3& size, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= BrickMesh::bevel;
				else
					vertex.x += BrickMesh::bevel;
				if (vertex.y > 0)
					vertex.y -= BrickMesh::bevel;
				else
					vertex.y += BrickMesh::bevel;
				for (int i = 0; i < 2; ++i)
				{
					if (bulge[i])
						normal[i] = vertex[i] / size[i] * perturbation[i];
					else
						normal[i] = perturbation[i];
				}
			}
		};

		class Side : public Face
		{
		public:
			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2&, const G3D::Vector3& size, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= BrickMesh::bevel;
				else
					vertex.x += BrickMesh::bevel;
				vertex.z -= BrickMesh::bevel;
				for (int i = 0; i < 2; ++i)
				{
					if (bulge[i])
						normal[i] = vertex[i] / size[i] * perturbation[i];
					else
						normal[i] = perturbation[i];
				}
			}
		};

		PBBBuilder::PBBBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size, RenderSurfaceTypes surfaceTypes)
			: LevelBuilder(level, size, surfaceTypes)
		{
			strips.x = std::max<int>(1, size.x / 6.0f);
			strips.y = std::max<int>(1, size.y / 6.0f);
			strips.z = std::max<int>(1, size.z / 6.0f);
			strips.x = std::min<int>(4, strips.x);
			strips.y = std::min<int>(4, strips.y);
			strips.z = std::min<int>(4, strips.z);
		}

		void PBBBuilder::buildTop(Purpose purpose)
		{
			Face deform;
			buildFace<NORM_Y>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildBottom(Purpose purpose)
		{
			Face deform;
			buildFace<NORM_Y_NEG>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildLeft(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_X_NEG>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildRight(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_X>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildFront(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_Z_NEG>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		void PBBBuilder::buildBack(Purpose purpose)
		{
			Side deform;
			buildFace<NORM_Z>(deform, G3D::Vector2int16(1, 1), purpose);
		}

		PBBMesh::PBBMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			PBBBuilder builder(level, size, RenderSurfaceTypes());
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		PBBMesh::PBBMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			PBBBuilder builder(level, size, RenderSurfaceTypes());
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;
			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}
