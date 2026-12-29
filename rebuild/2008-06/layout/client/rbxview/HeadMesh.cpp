// HeadMesh.cpp
// Builds the rounded head shape mesh.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: buildFace EndcapTransform spelling at004ff1e0; unique714B body and original references verified.
#include "ViewNew/HeadMesh.h"
#include "ViewNew/QuadVolumeFace.h"

namespace RBX
{
	namespace ViewNew
	{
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
	}
}

#include "ViewNew/CylinderMesh.h"

namespace RBX
{
	namespace ViewNew
	{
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
	}
}
