// MeshBuilders.cpp
// ViewNew WedgeBuilder, HeadBuilder, CylinderBuilder, and LevelBuilder mesh geometry.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define CHUNK_HEADER_INLINES_SORT_VALUE

#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/SpecialShape.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/Workspace.h"
#include "RenderLib/TextureProxy.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/BrickMesh.h"
#include "v8tree/ServiceFind.h"
#include "OgreRbx/OgreException.h"
#include "RenderLib/RenderSceneNew.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Lighting.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/RbxSceneManager.h"
#include "v8datamodel/Sky.h"
#include <OgreMaterialManager.h>
#include <OgreLogManager.h>
#include "rbxview/ViewG3D.h"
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

		static const float bevel = 0.065f;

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

		class CylinderTransform
		{
			const float bevel;
			const int halfVertexCount;

		public:
			// Takes the face vertex count and keeps half of it, one half for each bevelled rim.
			CylinderTransform(float bevel, int vertexCount) : bevel(bevel), halfVertexCount((vertexCount + 1) / 2) {}

			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex, const G3D::Vector3& radius,
			    const G3D::Vector2int16& ivertex);
		};

		class EndcapTransform
		{
			const float bevel;

		public:
			EndcapTransform(float bevel) : bevel(bevel) {}

			void operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex, const G3D::Vector3& radius,
			    const G3D::Vector2int16& ivertex);
		};

		HeadBuilder::HeadBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level, G3D::Vector3 size,
		    RenderSurfaceTypes surfaceTypes, size_t elements, float bevel)
		    : LevelBuilder(
		          level, G3D::Vector3(std::min(size.x, size.z), size.y, std::min(size.x, size.z)), surfaceTypes),
		      bevel(bevel),
		      elements(elements)
		{
		}

		// Bends side face vertices into a rounded cylinder with bevelled top and bottom.
		void CylinderTransform::operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			// The side faces wrap a quarter turn (pi/4 each way), the bevel rims a quarter circle (pi/2).
			float angleX = vertex.x / radius.x * 0.7853982f;
			float angleY = float(ivertex.y - halfVertexCount + 1) * 1.5707964f / float(halfVertexCount - 1);
			vertex.x = (radius.x - (1.0f - cosf(angleY)) * bevel) * sinf(angleX);
			if (ivertex.y >= halfVertexCount)
				vertex.y = radius.y - (1.0f - sinf(angleY)) * bevel;
			else
				vertex.y = (sinf(angleY) + 1.0f) * bevel - radius.y;
			vertex.z = (radius.z - (1.0f - cosf(angleY)) * bevel) * cosf(angleX);
			normal.x = cosf(angleY) * sinf(angleX);
			normal.y = sinf(angleY);
			normal.z = cosf(angleY) * cosf(angleX);
			float arc = 1.5707964f * bevel;
			float factor = arc / (radius.y + arc - bevel);
			if (ivertex.y >= halfVertexCount)
				tex.y *= factor;
			else
				tex.y = 2.0f * radius.y - (1.0f - (tex.y - radius.y) / radius.y) * radius.y * factor;
		}

		// Shapes the top and bottom caps into a rounded end.
		void EndcapTransform::operator()(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			float ratio;
			if (fabs(vertex.y) >= fabs(vertex.x))
			{
				if (vertex.y == 0)
					ratio = 0;
				else
				{
					ratio = fabs(vertex.y) / vertex.xy().length();
					ratio *= 1.0 - bevel / radius.y;
				}
			}
			else
			{
				if (vertex.x == 0)
					ratio = 0;
				else
				{
					ratio = fabs(vertex.x) / vertex.xy().length();
					ratio *= 1.0 - bevel / radius.x;
				}
			}
			vertex.x *= ratio;
			vertex.y *= ratio;
		}

		void HeadBuilder::buildTop(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y>(EndcapTransform(bevel), G3D::Vector2int16(e, e), purpose);
		}

		void HeadBuilder::buildBottom(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_Y_NEG>(EndcapTransform(bevel), G3D::Vector2int16(e, e), purpose);
		}

		void HeadBuilder::buildLeft(Purpose purpose)
		{
			buildFace<NORM_X_NEG>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		void HeadBuilder::buildRight(Purpose purpose)
		{
			buildFace<NORM_X>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		void HeadBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		void HeadBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(CylinderTransform(bevel, elements), elements, elements, purpose);
		}

		// Builds the full surfaced head mesh.
		HeadMesh::HeadMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			float bevel = std::min(size.x, size.z) * 0.25f;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level = levels.last();
			HeadBuilder builder(level, size, surfaceTypes, 9, bevel);
			builder.build(LevelBuilder::Surface);
		}

		// Builds the bevelled head mesh with the face decal on the given side.
		// INFERRED: constructor identified from the HeadMesh factory call.
		HeadMesh::HeadMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			float bevel = std::min(size.x, size.z) * 0.25f;
			RenderBase::Mesh::Level* created = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> reference(created);
				levels.push_back(reference);
			}
			HeadBuilder builder(created, size, RenderSurfaceTypes(), 9, bevel);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds just one face of the head for a decal.
		HeadMesh::HeadMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			float bevel = std::min(size.x, size.z) * 0.25f;
			RenderBase::Mesh::Level* created = new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			{
				G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> reference(created);
				levels.push_back(reference);
			}
			HeadBuilder builder(created, size, RenderSurfaceTypes(), 9, bevel);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;
			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

		// Squeezes a square grid vertex into a disc for the cylinder end caps.
		static void EndcapTransform(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			float scale;
			if (fabs(vertex.y) >= fabs(vertex.x))
				scale = vertex.y == 0.0f ? 0.0f : float(fabs(vertex.y)) / vertex.xy().length();
			else
				scale = vertex.x == 0.0f ? 0.0f : float(fabs(vertex.x)) / vertex.xy().length();
			vertex.x *= scale;
			vertex.y *= scale;
		}

		static inline G3D::Vector2 unitDirection(const G3D::Vector2& v)
		{
			float invLength = 1.0f / v.length();
			return G3D::Vector2(v.x * invLength, v.y * invLength);
		}

		// Wraps a face vertex around the cylinder and sets its outward normal.
		static void CylinderTransform(G3D::Vector3& vertex, G3D::Vector3& normal, G3D::Vector2& tex,
		    const G3D::Vector3& radius, const G3D::Vector2int16& ivertex)
		{
			G3D::Vector2 direction = unitDirection(vertex.yz());
			vertex.y = radius.x * direction.x;
			vertex.z = radius.y * direction.y;
			normal = G3D::Vector3(0.0f, direction.x, direction.y);
		}

		CylinderBuilder::CylinderBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level,
		    G3D::Vector3 size, RenderSurfaceTypes surfaceTypes, size_t slices)
		    : LevelBuilder(level, size, surfaceTypes),
		      elements(std::max<size_t>(slices / 4, 1))
		{
		}

		void CylinderBuilder::buildRight(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X>(&EndcapTransform, G3D::Vector2int16(e, e), purpose);
		}

		void CylinderBuilder::buildTop(Purpose purpose)
		{
			buildFace<NORM_Y>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		void CylinderBuilder::buildBack(Purpose purpose)
		{
			buildFace<NORM_Z>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		void CylinderBuilder::buildLeft(Purpose purpose)
		{
			int e = elements;
			buildFace<NORM_X_NEG>(&EndcapTransform, G3D::Vector2int16(e, e), purpose);
		}

		void CylinderBuilder::buildBottom(Purpose purpose)
		{
			buildFace<NORM_Y_NEG>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		void CylinderBuilder::buildFront(Purpose purpose)
		{
			buildFace<NORM_Z_NEG>(&CylinderTransform, G3D::Vector2int16(elements, 1), purpose);
		}

		// Builds the full cylinder mesh with surface types.
		CylinderAlongXMesh::CylinderAlongXMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			meshKind = 3;
			levels.push_back(new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS));

			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& lastLevel = levels.last();

			CylinderBuilder builder(lastLevel, size, surfaceTypes, 12);
			builder.build(LevelBuilder::Surface);
		}

		// Builds only one face of the cylinder for a decal.
		CylinderAlongXMesh::CylinderAlongXMesh(const G3D::Vector3& size, NormalId decalFace)
		{
			meshKind = 3;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			CylinderBuilder builder(level, size, RenderSurfaceTypes(), 12);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one cylinder face with tiled texture coordinates.
		CylinderAlongXMesh::CylinderAlongXMesh(
		    const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			meshKind = 3;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			CylinderBuilder builder(level, size, RenderSurfaceTypes(), 12);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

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

			// Shapes the top face's vertices, narrowing them and shifting texture coordinates.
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

		static const float torsoBevel = 0.065f;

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

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), torsoBevel, shoulderInset);
			builder.buildFace(decalFace, LevelBuilder::Decal);
		}

		// Builds one torso face with a tiled texture.
		TorsoMesh::TorsoMesh(const G3D::Vector3& size, NormalId textureFace, const G3D::Vector2& studsPerTile)
		{
			float shoulderInset = size.z * 0.3f;
			G3D::ReferenceCountedPointer<RenderBase::Mesh::Level> level =
			    new RenderBase::Mesh::Level(G3D::RenderDevice::QUADS);
			levels.push_back(level);

			TorsoBuilder builder(level, size, RenderSurfaceTypes(), torsoBevel, shoulderInset);
			builder.textureScale = mapToUvw_Legacy(size, textureFace).xy() * 2.0f / studsPerTile;

			builder.buildFace(textureFace, LevelBuilder::Decal);
		}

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
