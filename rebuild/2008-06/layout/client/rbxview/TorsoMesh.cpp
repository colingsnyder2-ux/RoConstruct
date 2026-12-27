// TorsoMesh.cpp
// Builds the tapered character torso mesh for surfaces, decals and textures.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/QuadVolumeFace.h"
#include "util/GuidRegistry.h"

namespace RBX
{
	namespace ViewNew
	{
		class DeformFrontBack
		{
			const float inset;
			const float shoulderInset;

		public:
			DeformFrontBack(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			// Shapes torso vertices with edge insets and tapered shoulders, adjusting texture coordinates.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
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
			DeformSide(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			// Shapes top or side vertices, pulling the upper edge back for the shoulder.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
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
			DeformTop(float inset, float shoulderInset) : inset(inset), shoulderInset(shoulderInset) {}

			// Shapes vertices of another torso face, narrowing them and shifting texture coordinates.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2& tex, const G3D::Vector3&, const G3D::Vector2int16&)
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

		// Generates the vertex grid and quads for the torso's bottom face.
		template<>
		void LevelBuilder::buildFace<NORM_Y_NEG, TorsoBuilder>(TorsoBuilder function, G3D::Rect2D rect,
		    const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis,
		    G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Y_NEG>(halfSize));
			float pointX = 0.0f, uvX = 0.0f, pointY = 0.0f, uvY = 0.0f;
			float stepX = (rect.x1() - rect.x0()) / divisions.x;
			float stepY = (rect.y1() - rect.y0()) / divisions.y;
			float textureStepX = textureExtent.x / divisions.x;
			float textureStepY = textureExtent.y / divisions.y;
			unsigned int count = (divisions.x + 1) * (divisions.y + 1);
			unsigned int* vertices = new unsigned int[count];

			pointX = rect.x0();
			uvX = textureOrigin.x;
			for (int i = 0; i <= divisions.x; ++i)
			{
				pointY = rect.y0();
				uvY = textureOrigin.y;
				for (int j = 0; j <= divisions.y; ++j)
				{
					G3D::Vector3 position(pointX, pointY, depth);
					G3D::Vector2 texCoord;
					texCoord[1 - axis] = uvX;
					texCoord[axis] = uvY;
					G3D::Vector3 normal(0.0f, 0.0f, 1.0f);
					function(position, normal, texCoord, size, G3D::Vector2int16(i, j));
					if (textureExtent == G3D::Vector2::zero())
						texCoord = textureOrigin;
					const G3D::Vector2 tex = texCoord * 0.5f;
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Y_NEG>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Y_NEG>(position);
					vertices[(divisions.y + 1) * i + j] =
					    RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);
					pointY += stepY;
					uvY += textureStepY;
				}
				pointX += stepX;
				uvX += textureStepX;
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

		// Builds all torso faces.
		TorsoMesh::TorsoMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			float shoulderInset = size.z * 0.3f;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			TorsoBuilder builder(levels.last(), size, surfaceTypes, 0.0f, shoulderInset);
			builder.build(LevelBuilder::Surface);
		}

		// Builds one torso face for a decal.
		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), bevel, shoulderInset);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one torso face with a tiled texture.
		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), bevel, shoulderInset);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}
