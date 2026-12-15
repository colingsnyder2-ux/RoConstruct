// Browser copy of native-classes/ViewNewWedgeMesh.cpp (RBX::ViewNew::WedgeBuilder / WedgeMesh), linked ahead of it.
// One change: DeformFront (the wedge slope, 004f5810) returns a unit normal. The original writes the face-space normal
// (0, size.z, size.y) unnormalised: the strip at 004f5810 has no fsqrt, and Mesh::allocVertex 00548000 /
// GeometryBuilder::createVertexData copy normals verbatim; no 2008 code sets Entity::mNormaliseNormals (+0x258, rgmain
// setNormaliseNormals) for part entities, so the Ogre GL RenderSystem here lights it with |N| up to ~10: the sloped face of
// any wedge thicker than ~1.4 studs saturated to flat white (no colour or surface texture; reported, reproduced with
// WedgeParts of 4x1.2x2 .. 6x10x12 in all orientations), while 2008 showed the slope in the part colour. A unit normal
// keeps its direction, so the slope is lit like every other face. Sides/top/back/bottom are unchanged.
// 2008-06 native RBX::ViewNew::WedgeBuilder / WedgeMesh (inactive): the unit 004f6e30..004f7d8f.
// The per-face grid instances (004f4e60..004f6a80, 004f6fa0, 004f7390) come from ViewNew/QuadVolumeFace.h. The functor
// operator() bodies are class-inline: the original inlines them into the strips (DeformSide3 004f4e60 / 004f54d0,
// DeformTop3 004f51a0, DeformFront 004f5810), whose x87 code they are read from (functor at [esp+0x80]: inset, flip).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/QuadVolumeFace.h"

namespace RBX
{
	namespace ViewNew
	{
		// STOPGAP: Wedge strip targets 004f66d0/004f6a80 match this scalar-local order; other functors keep the shared template.
		template<>
		void LevelBuilder::buildFace<NORM_Z, WedgeBuilder>(WedgeBuilder function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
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
					vertices[(divisions.y + 1) * i + j] = RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);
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

		template<>
		void LevelBuilder::buildFace<NORM_Y_NEG, WedgeBuilder>(WedgeBuilder function, G3D::Rect2D rect, const float depth, G3D::Vector2 textureOrigin, G3D::Vector2 textureExtent, const int axis, G3D::Vector2int16 divisions)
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
					vertices[(divisions.y + 1) * i + j] = RenderBase::Mesh::allocVertex(objectPosition, objectNormal, tex, true);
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
				// BROWSER: unit length (see the header). The original stops here (004f5810: no fsqrt), leaving |normal| =
				// |(size.z, size.y)| in half-studs, 1.2 to 10+ for ordinary wedges.
				normal = normal.direction();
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

		static const float bevel = 0.065f; // 00827080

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
