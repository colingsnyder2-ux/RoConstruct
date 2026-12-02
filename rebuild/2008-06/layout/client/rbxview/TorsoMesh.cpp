// =============================================================================
// TorsoMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/TorsoMesh.cpp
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

// 2008-06 native RBX::ViewNew::TorsoBuilder / TorsoMesh (inactive): the unit 004fa050..004fab2f.
// The per-face grid instances (004f7d90..004fa04f, 004fa190) come from ViewNew/QuadVolumeFace.h. The functor
// operator() bodies are class-inline: the original inlines them into the strips (DeformSide 004f7d90 / 004f8790,
// DeformTop 004f80e0, DeformFrontBack 004f8420 / 004f8ae0; functor at [esp+0x80]: inset, [esp+0x84]: shoulderInset).
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/QuadVolumeFace.h"

namespace RBX
{
	namespace ViewNew
	{
		class DeformFrontBack
		{
			const float inset;
			const float shoulderInset;
		public:
			DeformFrontBack(float inset, float shoulderInset)
				: inset(inset),
				  shoulderInset(shoulderInset)
			{
			}
			void operator()(G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					if (vertex.x > 0)
					{
						vertex.x -= shoulderInset;
						tex.x -= shoulderInset;
					}
					else
					{
						vertex.x += shoulderInset;
						tex.x += shoulderInset;
					}
				}
				else
					vertex.y += inset;
			}
		};

		class DeformSide
		{
			const float inset;
			const float shoulderInset;
		public:
			DeformSide(float inset, float shoulderInset)
				: inset(inset),
				  shoulderInset(shoulderInset)
			{
			}
			void operator()(G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					vertex.z -= shoulderInset;
				}
				else
					vertex.y += inset;
			}
		};

		class DeformTop
		{
			const float inset;
			const float shoulderInset;
		public:
			DeformTop(float inset, float shoulderInset)
				: inset(inset),
				  shoulderInset(shoulderInset)
			{
			}
			void operator()(G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
				{
					vertex.x -= inset + shoulderInset;
					tex.x -= shoulderInset;
				}
				else
				{
					vertex.x += inset + shoulderInset;
					tex.x += shoulderInset;
				}
				if (vertex.y > 0)
					vertex.y -= inset;
				else
					vertex.y += inset;
			}
		};

		void TorsoBuilder::buildRight(Purpose purpose)
		{
			buildFace<NORM_X>(DeformSide(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildTop(Purpose purpose)
		{
			buildFace<NORM_Y>(DeformTop(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(DeformFrontBack(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildLeft(Purpose purpose)
		{
			buildFace<NORM_X_NEG>(DeformSide(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		void TorsoBuilder::buildBottom(Purpose purpose)
		{
			buildFace<NORM_Y_NEG>(*this, 1, 1, purpose);
		}

		void TorsoBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(DeformFrontBack(bevel, shoulderInset), G3D::Vector2int16(1, 1), purpose);
		}

		static const float bevel = 0.065f; // 008270f8

		TorsoMesh::TorsoMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			float shoulderInset = size.z * 0.3f;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			TorsoBuilder builder(levels.last(), size, surfaceTypes, 0.0f, shoulderInset);
			builder.build(LevelBuilder::Surface);
		}

		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), bevel, shoulderInset);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), bevel, shoulderInset);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}

// 2008-06 native RBX::ViewNew::WedgeBuilder / WedgeMesh (inactive): the unit 004f6e30..004f7d8f.
// The per-face grid instances (004f4e60..004f6a80, 004f6fa0, 004f7390) come from ViewNew/QuadVolumeFace.h. The functor
// operator() bodies are class-inline: the original inlines them into the strips (DeformSide3 004f4e60 / 004f54d0,
// DeformTop3 004f51a0, DeformFront 004f5810), whose x87 code they are read from (functor at [esp+0x80]: inset, flip).
#include "ViewNew/WedgeMesh.h"

namespace RBX
{
	namespace ViewNew
	{
		class DeformFront
		{
			const float inset;
		public:
			DeformFront(float inset)
				: inset(inset)
			{
			}
			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2&, const G3D::Vector3& size, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= inset;
				else
					vertex.x += inset;
				if (vertex.y > 0)
					vertex.z = inset - vertex.z;
				else
					vertex.y += inset;
				normal.z = size.y;
				normal.y = size.z;
			}
		};

		class DeformSide3
		{
			const float inset;
			const float flip;
		public:
			DeformSide3(float inset, bool flip)
				: inset(inset),
				  flip(flip ? -1.0f : 1.0f)
			{
			}
			void operator()(G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.y > 0)
				{
					vertex.y -= inset;
					vertex.x = (fabs(vertex.x) - inset) * flip;
				}
				else
				{
					vertex.y += inset;
					if (vertex.x > 0)
						vertex.x -= inset;
					else
						vertex.x += inset;
				}
			}
		};

		class DeformTop3
		{
			const float inset;
		public:
			DeformTop3(float inset)
				: inset(inset)
			{
			}
			void operator()(G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
			{
				if (vertex.x > 0)
					vertex.x -= 2 * inset;
				else
					vertex.x += inset;
				vertex.y = (vertex.y > 0 ? vertex.y : -vertex.y) - inset;
			}
		};

		void WedgeBuilder::buildRight(Purpose purpose)
		{
			buildFace<NORM_X>(DeformSide3(bevel, true), G3D::Vector2int16(1, 1), purpose);
		}

		void WedgeBuilder::buildTop(Purpose purpose)
		{
			buildFace<NORM_Y>(DeformTop3(bevel), G3D::Vector2int16(1, 1), purpose);
		}

		void WedgeBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(*this, 1, 1, purpose);
		}

		void WedgeBuilder::buildLeft(Purpose purpose)
		{
			buildFace<NORM_X_NEG>(DeformSide3(bevel, false), G3D::Vector2int16(1, 1), purpose);
		}

		void WedgeBuilder::buildBottom(Purpose purpose)
		{
			buildFace<NORM_Y_NEG>(*this, 1, 1, purpose);
		}

		void WedgeBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(DeformFront(bevel), G3D::Vector2int16(1, 1), purpose);
		}


		WedgeMesh::WedgeMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			WedgeBuilder builder(levels.last(), size, surfaceTypes, 0.0f);
			builder.build(LevelBuilder::Surface);
		}

		WedgeMesh::WedgeMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			WedgeBuilder builder(level, size, RenderSurfaceTypes(), bevel);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		WedgeMesh::WedgeMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			WedgeBuilder builder(level, size, RenderSurfaceTypes(), bevel);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}
