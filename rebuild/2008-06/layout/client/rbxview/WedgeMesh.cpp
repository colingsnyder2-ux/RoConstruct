// WedgeMesh.cpp
// Builds wedge part meshes for surfaces, decals and tiled textures.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/QuadVolumeFace.h"

namespace RBX
{
	namespace ViewNew
	{
		// Generates the vertex grid and quads for the wedge's Z face.
		template<>
		void LevelBuilder::buildFace<NORM_Z, WedgeBuilder>(WedgeBuilder function, G3D::Rect2D rect, const float depth,
		    G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
		{
			const G3D::Vector3 size = G3D::abs(faceToObject<NORM_Z>(halfSize));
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
					const G3D::Vector3 objectNormal = uvwToObject<NORM_Z>(normal);
					const G3D::Vector3 objectPosition = uvwToObject<NORM_Z>(position);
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

		// Generates the vertex grid and quads for the wedge's bottom face.
		template<>
		void LevelBuilder::buildFace<NORM_Y_NEG, WedgeBuilder>(WedgeBuilder function, G3D::Rect2D rect,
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

		class DeformFront
		{
			const float inset;

		public:
			DeformFront(float inset) : inset(inset) {}

			// Folds vertices onto the sloped face and sets its normal.
			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2&, const G3D::Vector3& size,
			    const G3D::Vector2int16&)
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
			DeformSide3(float inset, bool flip) : inset(inset), flip(flip ? -1.0f : 1.0f) {}

			// Shapes the vertices of a triangular side face.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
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
			DeformTop3(float inset) : inset(inset) {}

			// Shapes vertices of a wedge face, mirroring the height and insetting edges.
			void operator()(
			    G3D::Vector3& vertex, G3D::Vector3&, G3D::Vector2&, const G3D::Vector3&, const G3D::Vector2int16&)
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

		static const float bevel = 0.065f; // 00827080

		// Builds all wedge faces.
		WedgeMesh::WedgeMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			WedgeBuilder builder(levels.last(), size, surfaceTypes, 0.0f);
			builder.build(LevelBuilder::Surface);
		}

		// Builds one wedge face for a decal.
		WedgeMesh::WedgeMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			WedgeBuilder builder(level, size, RenderSurfaceTypes(), bevel);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one wedge face with a tiled texture.
		WedgeMesh::WedgeMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			WedgeBuilder builder(level, size, RenderSurfaceTypes(), bevel);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}
	}
}
