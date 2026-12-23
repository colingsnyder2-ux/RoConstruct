// =============================================================================
// TorsoMesh.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/TorsoMesh.cpp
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

// 2008-06 native RBX::ViewNew::TorsoBuilder / TorsoMesh: the unit 004fa050..004fab2f.
// The per-face grid instances (004f7d90..004fa04f, 004fa190) come from ViewNew/QuadVolumeFace.h. The functor
// operator() bodies are class-inline: the original inlines them into the strips (DeformSide 004f7d90 / 004f8790,
// DeformTop 004f80e0, DeformFrontBack 004f8420 / 004f8ae0; functor at [esp+0x80]: inset, [esp+0x84]: shoulderInset).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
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

		// buildface-shadow: explicit specializations for the Deform functors (bodies identical to the
		// canonical QuadVolumeFace.h strip definition); the TorsoBuilder strip is external (EmitFix2008.obj).
		template<>
		void LevelBuilder::buildFace<NORM_X, DeformSide>(DeformSide function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_X>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_X>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_X>(position);
					vertices[(divisions.y + 1) * i + j] = RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_Y, DeformTop>(DeformTop function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Y>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Y>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Y>(position);
					vertices[(divisions.y + 1) * i + j] = RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_Z, DeformFrontBack>(DeformFrontBack function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Z>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Z>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Z>(position);
					vertices[(divisions.y + 1) * i + j] = RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_X_NEG, DeformSide>(DeformSide function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_X_NEG>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_X_NEG>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_X_NEG>(position);
					vertices[(divisions.y + 1) * i + j] = RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

		template<>
		void LevelBuilder::buildFace<NORM_Z_NEG, DeformFrontBack>(DeformFrontBack function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Z_NEG>(halfSize));

			G3D::Vector2 positionStep((rect.x1() - rect.x0()) / divisions.x, (rect.y1() - rect.y0()) / divisions.y);
			G3D::Vector2 textureStep(textureExtent.x / divisions.x, textureExtent.y / divisions.y);

			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			float x = rect.x0();
			float u = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				float y = rect.y0();
				float v = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(x, y, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = u;
					texCoord[axis] = v;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);

					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));

					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;

					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Z_NEG>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Z_NEG>(position);
					vertices[(divisions.y + 1) * i + j] = RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);

					y += positionStep.y;
					v += textureStep.y;
				}
				x += positionStep.x;
				u += textureStep.x;
			}

			for (int i = 0; i < divisions.x; ++i)
			{
				for (int j = 0; j < divisions.y; ++j)
				{
					int k = (divisions.y + 1) * i + j;
					int l = k + divisions.y;
					appendQuadFromVertexIndices(vertices[k + 1], vertices[k], vertices[l + 1], vertices[l + 2]);
				}
			}

			for (unsigned int i = 0; i < count; ++i)
				RenderBase::Mesh::freeVertex(vertices[i]);

			delete[] vertices;
		}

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
