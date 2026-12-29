// BrickMesh.cpp
// Builds beveled brick meshes with surface textures and shadow boxes, and caches them.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/BrickMesh.h"
#include "GlobalSettingsValues.h"

#include "rbxview/ViewNewPartMeshTables.h"
#include "ViewNew/SphereMesh.h"
#include "ViewNew/CylinderMesh.h"
#include "ViewNew/HeadMesh.h"
#include "ViewNew/WedgeMesh.h"
#include "ViewNew/TorsoMesh.h"
#include "ViewNew/PBBMesh.h"
#include "ViewNew/MeshFactory.h"
#include "ViewNew/QuadVolume.h"
#include <G3D/Table.h>
#include <G3D/g3dmath.h>
#include <boost/thread/recursive_mutex.hpp>
#include <boost/thread/once.hpp>
#include <map>

// G3D::Table hashes with ::hashCode(key) and compares keys with ==. The key is the 32-bit surface word itself
// (the inline lookups in 004edb20 compare node->hashCode and node->key with the same register).
inline unsigned int hashCode(const RBX::ViewNew::RenderSurfaceTypes& surfaceTypes)
{
	return surfaceTypes.data;
}

namespace RBX
{
	namespace ViewNew
	{
		inline bool operator==(const RenderSurfaceTypes& a, const RenderSurfaceTypes& b)
		{
			return a.data == b.data;
		}

		template<class Mesh, size_t numMeshes>
		class MeshFactory<Mesh, numMeshes>::DecalKey
		{
		private:
			G3D::Vector3 size;          // +0x00
			NormalId face;              // +0x0c
		public:
			DecalKey(NormalId face, const G3D::Vector3& size)
				: size(size),
				  face(face)
			{
			}
			bool operator<(const DecalKey& other) const
			{
				if (face < other.face)
					return true;
				if (face > other.face)
					return false;
				return static_cast<const float*>(size) < static_cast<const float*>(other.size);
			}
		};

		template<class Mesh, size_t numMeshes>
		class MeshFactory<Mesh, numMeshes>::TextureKey : protected MeshFactory<Mesh, numMeshes>::DecalKey
		{
		private:
			G3D::Vector2 studsPerTile;  // +0x10
		public:
			TextureKey(NormalId face, const G3D::Vector3& size, const G3D::Vector2& studsPerTile)
				: DecalKey(face, size),
				  studsPerTile(studsPerTile)
			{
			}
			bool operator<(const TextureKey& other) const
			{
				if (static_cast<const float*>(studsPerTile) < static_cast<const float*>(other.studsPerTile))
					return true;
				if (static_cast<const float*>(studsPerTile) > static_cast<const float*>(other.studsPerTile))
					return false;
				return DecalKey::operator<(other);
			}
		};

		template<class Mesh, size_t numMeshes>
		struct MeshFactory<Mesh, numMeshes>::Variations
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh> meshes[numMeshes];
		};

		template<class Mesh, size_t numMeshes>
		struct MeshFactory<Mesh, numMeshes>::Cache
		{
			G3D::Table<RenderSurfaceTypes, G3D::Table<G3D::Vector3, Variations> > meshes;          // +0x00
			boost::recursive_mutex mutex;                                                        // +0x10
			std::map<DecalKey, G3D::ReferenceCountedPointer<RenderBase::Mesh> > decalCache;      // +0x1c
			std::map<TextureKey, G3D::ReferenceCountedPointer<RenderBase::Mesh> > textureCache;  // +0x3c
			int count;                                                                           // +0x5c

			Cache()                                                                              // 004d91f0..
				: count(0)
			{
			}
		};

		template<class Mesh, size_t numMeshes>
		typename MeshFactory<Mesh, numMeshes>::Cache* MeshFactory<Mesh, numMeshes>::cache;

		template<class Mesh, size_t numMeshes>
		boost::once_flag MeshFactory<Mesh, numMeshes>::cacheFlag = BOOST_ONCE_INIT;

		template<class Mesh, size_t numMeshes>
		void MeshFactory<Mesh, numMeshes>::initCache()
		{
			cache = new Cache();
		}

		template<class Mesh, size_t numMeshes>
		void MeshFactory<Mesh, numMeshes>::releaseUnused()
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			for (typename G3D::Table<RenderSurfaceTypes, G3D::Table<G3D::Vector3, Variations> >::Iterator i = c.meshes.begin(); i != c.meshes.end(); i++)
			{
				G3D::Table<G3D::Vector3, Variations>& sizes = i->value;
				for (typename G3D::Table<G3D::Vector3, Variations>::Iterator j = sizes.begin(); j != sizes.end(); j++)
				{
					for (int k = 0; k < numMeshes; ++k)
					{
						if (j->value.meshes[k].notNull() && j->value.meshes[k].isLastReference())
							j->value.meshes[k] = NULL;
					}
				}
			}
			for (typename std::map<DecalKey, G3D::ReferenceCountedPointer<RenderBase::Mesh> >::iterator i = c.decalCache.begin(); i != c.decalCache.end(); ++i)
			{
				if (i->second.notNull() && i->second.isLastReference())
					i->second = NULL;
			}
			for (typename std::map<TextureKey, G3D::ReferenceCountedPointer<RenderBase::Mesh> >::iterator i = c.textureCache.begin(); i != c.textureCache.end(); ++i)
			{
				if (i->second.notNull() && i->second.isLastReference())
					i->second = NULL;
			}
		}

		template<class Mesh, size_t numMeshes>
		Mesh* MeshFactory<Mesh, numMeshes>::create(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes)
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			if (!c.meshes.containsKey(surfaceTypes))
				c.meshes.set(surfaceTypes, G3D::Table<G3D::Vector3, Variations>());
			G3D::Table<G3D::Vector3, Variations>& sizes = c.meshes[surfaceTypes];
			if (!sizes.containsKey(size))
				sizes.set(size, Variations());
			Variations& variations = sizes[size];
			int index = numMeshes > 1 ? G3D::iRandom(0, numMeshes - 1) : 0;   // PBBMesh: iRandom 00515780 (0, 3)
			G3D::ReferenceCountedPointer<RenderBase::Mesh>& mesh = variations.meshes[index];
			Mesh* result = static_cast<Mesh*>(mesh.pointer());
			if (result == NULL)
			{
				result = new Mesh(size, surfaceTypes);
				mesh = result;
				if (++c.count % 100 == 0)
				{
					G3D::ReferenceCountedPointer<RenderBase::Mesh> keep(mesh);
					releaseUnused();
				}
			}
			return result;
		}

		template<class Mesh, size_t numMeshes>
		Mesh* MeshFactory<Mesh, numMeshes>::createDecal(const G3D::Vector3& size, NormalId face)
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			DecalKey key(face, size);
			typename std::map<DecalKey, G3D::ReferenceCountedPointer<RenderBase::Mesh> >::iterator it = c.decalCache.find(key);
			if (it == c.decalCache.end())
			{
				Mesh* mesh = new Mesh(size, face);
				c.decalCache[key] = mesh;
				return mesh;
			}
			return static_cast<Mesh*>(it->second.pointer());
		}

		template<class Mesh, size_t numMeshes>
		Mesh* MeshFactory<Mesh, numMeshes>::createTexture(const G3D::Vector3& size, NormalId face, const G3D::Vector2& studsPerTile)
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			TextureKey key(face, size, studsPerTile);
			typename std::map<TextureKey, G3D::ReferenceCountedPointer<RenderBase::Mesh> >::iterator it = c.textureCache.find(key);
			if (it == c.textureCache.end())
			{
				Mesh* mesh = new Mesh(size, face, studsPerTile);
				c.textureCache[key] = mesh;
				return mesh;
			}
			return static_cast<Mesh*>(it->second.pointer());
		}

		template<class Mesh, size_t numMeshes>
		void MeshFactory<Mesh, numMeshes>::flushCache()
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			c.meshes.clear();
			c.decalCache.clear();
			c.textureCache.clear();
		}
	}
}
#include "util/ContentProvider.h"
// 0094065c (INFERRED name): a second bevel switch set together with useBevels.
bool bevelsRequested = true;

// Compares two vectors component by component.
static int orderedCompare(const G3D::Vector3& a, const G3D::Vector3& b)
{
	if (a.x < b.x)
		return -1;
	if (a.x > b.x)
		return 1;

	if (a.y < b.y)
		return -1;
	if (a.y > b.y)
		return 1;

	if (a.z < b.z)
		return -1;
	if (a.z > b.z)
		return 1;

	return 0;
}

// Orders cache keys by size, surface types and colour.
inline bool Lookup::operator<(const Lookup& other) const
{
	int bySize = orderedCompare(size, other.size);
	if (bySize < 0)
		return true;
	if (bySize > 0)
		return false;
	if (surfaceTypes.data < other.surfaceTypes.data)
		return true;
	if (surfaceTypes.data > other.surfaceTypes.data)
		return false;
	if (color < other.color) // kept as an if: returning the comparison changes the generated code
		return true;
	return false;
}

// Appends a quad to the index list as two triangles.
static void appendQuad(std::vector<unsigned short>& indices, int a, int b, int c, int d)
{
	indices.push_back(a);
	indices.push_back(b);
	indices.push_back(c);
	indices.push_back(a);
	indices.push_back(c);
	indices.push_back(d);
}

namespace RBX
{
	namespace ViewNew
	{
		using namespace G3D;

		// 004d71a0 (INFERRED name)
		void setUseBevels(bool value)
		{
			bevelsRequested = value;
			useBevels = value;
		}

		// 004d71b0 (INFERRED name)
		bool getUseBevels()
		{
			return bevelsRequested;
		}

		const float BrickMesh::normalPerturbation = 0.05f;
		const float BrickMesh::bevel = 0.0f;

		// Allocates four vertices and adds one bevel quad.
		void BrickMesh::appendBevelQuad(RenderBase::Mesh::LevelRef& level, int a, int b, int c, int d, int* corners)
		{
			// The int corners bind to the unsigned append parameters through copies (the original copies all four).
			corners[0] =
			    allocVertex(visibleGeometry.vertexArray[a], visibleGeometry.normalArray[a], texCoordArray[a], true);
			corners[1] =
			    allocVertex(visibleGeometry.vertexArray[b], visibleGeometry.normalArray[b], texCoordArray[b], true);
			corners[2] =
			    allocVertex(visibleGeometry.vertexArray[c], visibleGeometry.normalArray[c], texCoordArray[c], true);
			corners[3] =
			    allocVertex(visibleGeometry.vertexArray[d], visibleGeometry.normalArray[d], texCoordArray[d], true);
			level->indexArray.append(corners[0], corners[1], corners[2], corners[3]);
		}

		static const G3D::Vector2 flatTextureOrigin(0.015625f, 8.0f / 9.0f);
		template <NormalId id>
		static inline G3D::Vector3 faceHalf(const G3D::Vector3& size, float inset)
		{
			const G3D::Vector3& mapped = uvwToObject<id>(size);
			return G3D::Vector3(fabs(mapped.x), fabs(mapped.y), fabs(mapped.z)) - G3D::Vector3(inset, inset, 0);
		}
		template <NormalId id>
		void buildBevelFace(const G3D::Vector3& size, float inset, RenderSurfaceTypes surfacesT, float color,
		    G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, unsigned* corners)
		{
			unsigned surfaces = surfacesT.data;
			unsigned surface = (surfaces >> (3 * id)) & 7;
			Vector3 half = faceHalf<id>(size, inset);
			Vector2 step(0, 0), origin(0, 0);
			switch (surface)
			{
				case 0:
					origin = flatTextureOrigin;
					step = half.xy() * 2.0f;
					break;
				case 1:
					step = Vector2(2, 4);
					break;
				case 2:
					step = Vector2(2, 4);
					origin.y = 1.0f / 3.0f;
					break;
				case 3:
					step = Vector2(2, 2);
					origin.y = 2.0f / 3.0f;
					break;
				case 4:
					step = Vector2(2, 2);
					origin.y = 5.0f / 6.0f;
					break;
			}
			origin.x += color * (1.0f / 32.0f);
			static Vector2 first(0, 0);
			static Vector2 last(0, 0);
			Vector2 faceFirst, faceLast;
			if (!buildingBevel)
			{
				faceFirst.x = rand() * (0.1f / 32767) - 0.05f;
				faceFirst.y = rand() * (0.1f / 32767) - 0.05f;
				faceLast.x = rand() * (1.0f / 32767) > 0.5f ? faceFirst.x : -faceFirst.x;
				faceLast.y = rand() * (1.0f / 32767) > 0.5f ? faceFirst.y : -faceFirst.y;
				first = faceFirst;
				last = faceLast;
			}
			else
			{
				faceFirst = first;
				faceLast = last;
			}
			if (surface == 0)
			{
				Vector3 n0(faceFirst.x, faceFirst.y, 1), n3(faceFirst.x, faceLast.y, 1), n1(faceLast.x, faceFirst.y, 1),
				    n2(faceLast.x, faceLast.y, 1);
				unsigned a;
				{
					Vector3 tn = uvwToObject<id>(n0);
					Vector3 tp = uvwToObject<id>(Vector3(-half.x, -half.y, half.z));
					a = RenderBase::Mesh::allocVertex(tp, tn, origin, true);
				}
				unsigned b;
				{
					Vector3 tn = uvwToObject<id>(n1);
					Vector3 tp = uvwToObject<id>(Vector3(half.x, -half.y, half.z));
					b = RenderBase::Mesh::allocVertex(tp, tn, origin, true);
				}
				unsigned c;
				{
					Vector3 tn = uvwToObject<id>(n2);
					Vector3 tp = uvwToObject<id>(Vector3(half.x, half.y, half.z));
					c = RenderBase::Mesh::allocVertex(tp, tn, origin, true);
				}
				unsigned d;
				{
					Vector3 tn = uvwToObject<id>(n3);
					Vector3 tp = uvwToObject<id>(Vector3(-half.x, half.y, half.z));
					d = RenderBase::Mesh::allocVertex(tp, tn, origin, true);
				}
				level->indexArray.append(a, b, c, d);
				corners[0] = a;
				corners[1] = b;
				corners[2] = c;
				corners[3] = d;
				return;
			}
			Vector2 cell;
			cell.x = -half.x;
			Vector2 delta = (faceLast - faceFirst) * 0.5f / half.xy();
			unsigned rows = 0;
			Vector2 normal;
			normal.x = faceFirst.x;
			static std::vector<int> indices;
			indices.erase(indices.begin(), indices.end());
			unsigned columns;
			for (; cell.x < half.x; ++rows)
			{
				Vector2 next;
				next.x = std::min(cell.x + step.x, half.x);
				columns = 0;
				Vector2 nextNormal;
				nextNormal.x = normal.x + delta.x;
				cell.y = -half.y;
				normal.y = faceFirst.y;
				for (; cell.y < half.y; ++columns)
				{
					next.y = std::min(cell.y + step.y, half.y);
					nextNormal.y = normal.y + delta.y;
					Vector2 t0(origin.x + 1.0f / 1024.0f, origin.y + (next.y - cell.y) * (1.0f / 12.0f));
					Vector2 t1(origin.x - 1.0f / 1024.0f + (next.x - cell.x) * (1.0f / 64.0f),
					    origin.y + (next.y - cell.y) * (1.0f / 12.0f));
					Vector2 t2(origin.x - 1.0f / 1024.0f + (next.x - cell.x) * (1.0f / 64.0f), origin.y);
					Vector2 t3(origin.x + 1.0f / 1024.0f, origin.y);
					Vector3 tn0 = uvwToObject<id>(Vector3(normal.x, normal.y, 1));
					Vector3 tp0 = uvwToObject<id>(Vector3(cell.x, cell.y, half.z));
					unsigned a = RenderBase::Mesh::allocVertex(tp0, tn0, t0, true);
					Vector3 tn1 = uvwToObject<id>(Vector3(nextNormal.x, normal.y, 1));
					Vector3 tp1 = uvwToObject<id>(Vector3(next.x, cell.y, half.z));
					unsigned b = RenderBase::Mesh::allocVertex(tp1, tn1, t1, true);
					Vector3 tn2 = uvwToObject<id>(Vector3(nextNormal.x, nextNormal.y, 1));
					Vector3 tp2 = uvwToObject<id>(Vector3(next.x, next.y, half.z));
					unsigned c = RenderBase::Mesh::allocVertex(tp2, tn2, t2, true);
					Vector3 tn3 = uvwToObject<id>(Vector3(normal.x, nextNormal.y, 1));
					Vector3 tp3 = uvwToObject<id>(Vector3(cell.x, next.y, half.z));
					unsigned d = RenderBase::Mesh::allocVertex(tp3, tn3, t3, true);
					indices.push_back(a);
					indices.push_back(b);
					indices.push_back(c);
					indices.push_back(d);
					level->indexArray.append(a, b, c, d);
					cell.y = next.y;
					normal.y = nextNormal.y;
				}
				cell.x = next.x;
				normal.x = nextNormal.x;
			}
			corners[0] = indices[0];
			corners[1] = indices[(rows - 1) * columns * 4 + 1];
			corners[2] = indices[rows * columns * 4 - 2];
			corners[3] = indices[columns * 4 - 1];
		}

		__forceinline void BrickMesh::extendTexture(unsigned destination, unsigned base, unsigned other, float margin)
		{
			Vector2 direction = texCoordArray[base] - texCoordArray[other];
			direction.unitize(1e-6f);
			float extent = margin * (2.0f / 3.0f);
			texCoordArray[destination] = texCoordArray[base] + Vector2(direction.x * extent, direction.y * extent);
		}
		void BrickMesh::buildBevel(const Vector3& size, RenderSurfaceTypes surfaces, BrickColor color,
		    const int* atlasIndices, const Vector4* rectangles, const int* flags, float margin)
		{
			LevelRef level = new RenderBase::Mesh::Level(RenderDevice::QUADS);
			levels.append(level);
			Vector3 half = size * 0.5f;
			float palette = static_cast<float>(color.getClosestPaletteIndex());
			int quads[16];
			unsigned face[24];

			// Builds the X face and maps its atlas rectangle, honouring flip flags.
			buildBevelFace<NORM_X>(half, currentBevel, surfaces, palette, level, face);
			{
				Vector2 border(rectangles[atlasIndices[3]].z * 6.0f, rectangles[atlasIndices[3]].w * 6.0f);
				border *= margin;
				const float& by = border.y;
				Vector2 a, b, c, d;
				a = Vector2(rectangles[atlasIndices[3]].x + border.x, rectangles[atlasIndices[3]].y + by);
				b = Vector2(rectangles[atlasIndices[3]].x + rectangles[atlasIndices[3]].z - border.x,
				    rectangles[atlasIndices[3]].y + by);
				c = Vector2(rectangles[atlasIndices[3]].x + rectangles[atlasIndices[3]].z - border.x,
				    rectangles[atlasIndices[3]].y + rectangles[atlasIndices[3]].w - by);
				d = Vector2(rectangles[atlasIndices[3]].x + border.x,
				    rectangles[atlasIndices[3]].y + rectangles[atlasIndices[3]].w - by);
				if (flags[3] & 1)
				{
					std::swap(a, b);
					std::swap(c, d);
				}
				if (flags[3] & 2)
				{
					std::swap(a, d);
					std::swap(b, c);
				}
				if (flags[3] & 4)
				{
					Vector2 t = a;
					a = b;
					b = c;
					c = d;
					d = t;
				}
				texCoordArray[(face)[0]] = a;
				texCoordArray[(face)[1]] = b;
				texCoordArray[(face)[2]] = c;
				texCoordArray[(face)[3]] = d;
			}

			// Builds the Y face and maps its atlas rectangle, honouring flip flags.
			buildBevelFace<NORM_Y>(half, currentBevel, surfaces, palette, level, face + 4);
			{
				Vector2 border(rectangles[atlasIndices[4]].z * 6.0f, rectangles[atlasIndices[4]].w * 6.0f);
				border *= margin;
				const float& bx = border.x;
				const float& by = border.y;
				Vector2 a, b, c, d;
				a = Vector2(rectangles[atlasIndices[4]].x + bx, rectangles[atlasIndices[4]].y + by);
				b = Vector2(rectangles[atlasIndices[4]].x + rectangles[atlasIndices[4]].z - bx,
				    rectangles[atlasIndices[4]].y + by);
				c = Vector2(rectangles[atlasIndices[4]].x + rectangles[atlasIndices[4]].z - bx,
				    rectangles[atlasIndices[4]].y + rectangles[atlasIndices[4]].w - by);
				d = Vector2(rectangles[atlasIndices[4]].x + bx,
				    rectangles[atlasIndices[4]].y + rectangles[atlasIndices[4]].w - by);
				if (flags[4] & 1)
				{
					std::swap(a, b);
					std::swap(c, d);
				}
				if (flags[4] & 2)
				{
					std::swap(a, d);
					std::swap(b, c);
				}
				if (flags[4] & 4)
				{
					Vector2 t = a;
					a = b;
					b = c;
					c = d;
					d = t;
				}
				texCoordArray[(face + 4)[0]] = a;
				texCoordArray[(face + 4)[1]] = b;
				texCoordArray[(face + 4)[2]] = c;
				texCoordArray[(face + 4)[3]] = d;
			}

			// Builds the Z face and maps its atlas rectangle, honouring flip flags.
			buildBevelFace<NORM_Z>(half, currentBevel, surfaces, palette, level, face + 8);
			{
				Vector2 border(rectangles[atlasIndices[0]].z * 6.0f, rectangles[atlasIndices[0]].w * 6.0f);
				border *= margin;
				const float& by = border.y;
				Vector2 a, b, c, d;
				a = Vector2(rectangles[atlasIndices[0]].x + border.x, rectangles[atlasIndices[0]].y + by);
				b = Vector2(rectangles[atlasIndices[0]].x + rectangles[atlasIndices[0]].z - border.x,
				    rectangles[atlasIndices[0]].y + by);
				c = Vector2(rectangles[atlasIndices[0]].x + rectangles[atlasIndices[0]].z - border.x,
				    rectangles[atlasIndices[0]].y + rectangles[atlasIndices[0]].w - by);
				d = Vector2(rectangles[atlasIndices[0]].x + border.x,
				    rectangles[atlasIndices[0]].y + rectangles[atlasIndices[0]].w - by);
				if (flags[0] & 1)
				{
					std::swap(a, b);
					std::swap(c, d);
				}
				if (flags[0] & 2)
				{
					std::swap(a, d);
					std::swap(b, c);
				}
				if (flags[0] & 4)
				{
					Vector2 t = a;
					a = b;
					b = c;
					c = d;
					d = t;
				}
				texCoordArray[(face + 8)[0]] = a;
				texCoordArray[(face + 8)[1]] = b;
				texCoordArray[(face + 8)[2]] = c;
				texCoordArray[(face + 8)[3]] = d;
			}
			buildBevelFace<NORM_X_NEG>(half, currentBevel, surfaces, palette, level, face + 12);
			{
				const Vector4* rectangles_Cy = rectangles;
				const Vector4* rectangles_h = rectangles;
				Vector2 border(rectangles_h[atlasIndices[2]].z * 6.0f, rectangles_h[atlasIndices[2]].w * 6.0f);
				border *= margin;
				const float& bx = border.x;
				const float& by = border.y;
				Vector2 a, b, c, d;
				a = Vector2(rectangles[atlasIndices[2]].x + bx, rectangles_Cy[atlasIndices[2]].y + by);
				b = Vector2(rectangles[atlasIndices[2]].x + rectangles[atlasIndices[2]].z - bx,
				    rectangles_Cy[atlasIndices[2]].y + by);
				c = Vector2(rectangles[atlasIndices[2]].x + rectangles[atlasIndices[2]].z - bx,
				    rectangles_Cy[atlasIndices[2]].y + rectangles[atlasIndices[2]].w - by);
				d = Vector2(rectangles[atlasIndices[2]].x + bx,
				    rectangles_Cy[atlasIndices[2]].y + rectangles[atlasIndices[2]].w - by);
				if (flags[2] & 1)
				{
					std::swap(a, b);
					std::swap(c, d);
				}
				if (flags[2] & 2)
				{
					std::swap(a, d);
					std::swap(b, c);
				}
				if (flags[2] & 4)
				{
					Vector2 t = a;
					a = b;
					b = c;
					c = d;
					d = t;
				}
				texCoordArray[(face + 12)[0]] = a;
				texCoordArray[(face + 12)[1]] = b;
				texCoordArray[(face + 12)[2]] = c;
				texCoordArray[(face + 12)[3]] = d;
			}
			buildBevelFace<NORM_Y_NEG>(half, currentBevel, surfaces, palette, level, face + 16);
			{
				const Vector4* rectangles_h = rectangles;
				Vector2 border(rectangles_h[atlasIndices[5]].z * 6.0f, rectangles_h[atlasIndices[5]].w * 6.0f);
				border *= margin;
				Vector2 a, b, c, d;
				a = Vector2(rectangles[atlasIndices[5]].x + border.x, rectangles[atlasIndices[5]].y + border.y);
				b = Vector2(rectangles[atlasIndices[5]].x + rectangles[atlasIndices[5]].z - border.x,
				    rectangles[atlasIndices[5]].y + border.y);
				c = Vector2(rectangles[atlasIndices[5]].x + rectangles[atlasIndices[5]].z - border.x,
				    rectangles[atlasIndices[5]].y + rectangles[atlasIndices[5]].w - border.y);
				d = Vector2(rectangles[atlasIndices[5]].x + border.x,
				    rectangles[atlasIndices[5]].y + rectangles[atlasIndices[5]].w - border.y);
				if (flags[5] & 1)
				{
					std::swap(a, b);
					std::swap(c, d);
				}
				if (flags[5] & 2)
				{
					std::swap(a, d);
					std::swap(b, c);
				}
				if (flags[5] & 4)
				{
					Vector2 t = a;
					a = b;
					b = c;
					c = d;
					d = t;
				}
				texCoordArray[(face + 16)[0]] = a;
				texCoordArray[(face + 16)[1]] = b;
				texCoordArray[(face + 16)[2]] = c;
				texCoordArray[(face + 16)[3]] = d;
			}

			// Builds the negative Z face and maps its atlas rectangle, honouring flip flags.
			buildBevelFace<NORM_Z_NEG>(half, currentBevel, surfaces, palette, level, face + 20);
			Vector2 border(rectangles[atlasIndices[1]].z * 6.0f, rectangles[atlasIndices[1]].w * 6.0f);
			border *= margin;
			const float& by = border.y;
			Vector2 a, b, c, d;
			a = Vector2(rectangles[atlasIndices[1]].x + border.x, rectangles[atlasIndices[1]].y + by);
			b = Vector2(rectangles[atlasIndices[1]].x + rectangles[atlasIndices[1]].z - border.x,
			    rectangles[atlasIndices[1]].y + by);
			c = Vector2(rectangles[atlasIndices[1]].x + rectangles[atlasIndices[1]].z - border.x,
			    rectangles[atlasIndices[1]].y + rectangles[atlasIndices[1]].w - by);
			d = Vector2(rectangles[atlasIndices[1]].x + border.x,
			    rectangles[atlasIndices[1]].y + rectangles[atlasIndices[1]].w - by);
			if (flags[1] & 1)
			{
				std::swap(a, b);
				std::swap(c, d);
			}
			if (flags[1] & 2)
			{
				std::swap(a, d);
				std::swap(b, c);
			}
			if (flags[1] & 4)
			{
				Vector2 t = a;
				a = b;
				b = c;
				c = d;
				d = t;
			}
			texCoordArray[(face + 20)[0]] = a;
			texCoordArray[(face + 20)[1]] = b;
			texCoordArray[(face + 20)[2]] = c;
			texCoordArray[(face + 20)[3]] = d;
			if (currentBevel > 0)
			{
				unsigned copies[24];
				for (int i = 0; i < 24; ++i)
					copies[i] = allocVertex(visibleGeometry.vertexArray[face[i]], visibleGeometry.normalArray[face[i]],
					    texCoordArray[face[i]], true);
				// UV extrapolation and join topology follow the native geometry API trace.
				extendTexture(copies[3], copies[7], copies[6], margin);
				extendTexture(copies[2], copies[4], copies[5], margin);
				extendTexture(copies[23], copies[4], copies[7], margin);
				extendTexture(copies[22], copies[5], copies[6], margin);
				extendTexture(copies[15], copies[5], copies[4], margin);
				extendTexture(copies[14], copies[6], copies[7], margin);
				extendTexture(copies[11], copies[6], copies[5], margin);
				extendTexture(copies[10], copies[7], copies[4], margin);
				extendTexture(copies[1], copies[17], copies[16], margin);
				extendTexture(copies[0], copies[18], copies[19], margin);
				extendTexture(copies[9], copies[18], copies[17], margin);
				extendTexture(copies[8], copies[19], copies[16], margin);
				extendTexture(copies[13], copies[19], copies[18], margin);
				extendTexture(copies[12], copies[16], copies[17], margin);
				extendTexture(copies[21], copies[16], copies[19], margin);
				extendTexture(copies[20], copies[17], copies[18], margin);
				level->indexArray.append(copies[3], copies[2], copies[4], copies[7]);
				level->indexArray.append(copies[11], copies[10], copies[7], copies[6]);
				level->indexArray.append(copies[6], copies[5], copies[15], copies[14]);
				level->indexArray.append(copies[5], copies[4], copies[23], copies[22]);
				appendBevelQuad(level, face[10], face[9], face[0], face[3], quads + 0);
				extendTexture(quads[0 + 3], face[10], face[11], margin);
				extendTexture(quads[0 + 2], face[9], face[8], margin);
				appendBevelQuad(level, face[2], face[1], face[20], face[23], quads + 4);
				extendTexture(quads[4 + 3], face[2], face[3], margin);
				extendTexture(quads[4 + 2], face[1], face[0], margin);
				appendBevelQuad(level, face[22], face[21], face[12], face[15], quads + 8);
				extendTexture(quads[8 + 3], face[22], face[23], margin);
				extendTexture(quads[8 + 2], face[21], face[20], margin);
				appendBevelQuad(level, face[14], face[13], face[8], face[11], quads + 12);
				extendTexture(quads[12 + 3], face[14], face[15], margin);
				extendTexture(quads[12 + 2], face[13], face[12], margin);
				level->indexArray.append(copies[17], copies[16], copies[21], copies[20]);
				level->indexArray.append(copies[13], copies[12], copies[16], copies[19]);
				level->indexArray.append(copies[9], copies[8], copies[19], copies[18]);
				level->indexArray.append(copies[1], copies[0], copies[18], copies[17]);
				level->indexArray.append(copies[7], copies[10], copies[3], copies[3]);
				level->indexArray.append(copies[4], copies[2], copies[23], copies[23]);
				level->indexArray.append(copies[5], copies[22], copies[15], copies[15]);
				level->indexArray.append(copies[11], copies[6], copies[14], copies[14]);
				level->indexArray.append(copies[16], copies[12], copies[21], copies[21]);
				level->indexArray.append(copies[13], copies[19], copies[8], copies[8]);
				level->indexArray.append(copies[0], copies[9], copies[18], copies[18]);
				level->indexArray.append(copies[17], copies[20], copies[1], copies[1]);
				// Each retained join index gains one reference; release the 24 temporary clones.
				allocVertex(copies[3], 1);
				allocVertex(copies[2], 1);
				allocVertex(copies[4], 1);
				allocVertex(copies[7], 1);
				allocVertex(copies[11], 1);
				allocVertex(copies[10], 1);
				allocVertex(copies[7], 1);
				allocVertex(copies[6], 1);
				allocVertex(copies[6], 1);
				allocVertex(copies[5], 1);
				allocVertex(copies[15], 1);
				allocVertex(copies[14], 1);
				allocVertex(copies[5], 1);
				allocVertex(copies[4], 1);
				allocVertex(copies[23], 1);
				allocVertex(copies[22], 1);
				allocVertex(copies[17], 1);
				allocVertex(copies[16], 1);
				allocVertex(copies[21], 1);
				allocVertex(copies[20], 1);
				allocVertex(copies[13], 1);
				allocVertex(copies[12], 1);
				allocVertex(copies[16], 1);
				allocVertex(copies[19], 1);
				allocVertex(copies[9], 1);
				allocVertex(copies[8], 1);
				allocVertex(copies[19], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[1], 1);
				allocVertex(copies[0], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[17], 1);
				allocVertex(copies[7], 1);
				allocVertex(copies[10], 1);
				allocVertex(copies[3], 1);
				allocVertex(copies[3], 1);
				allocVertex(copies[4], 1);
				allocVertex(copies[2], 1);
				allocVertex(copies[23], 1);
				allocVertex(copies[23], 1);
				allocVertex(copies[5], 1);
				allocVertex(copies[22], 1);
				allocVertex(copies[15], 1);
				allocVertex(copies[15], 1);
				allocVertex(copies[11], 1);
				allocVertex(copies[6], 1);
				allocVertex(copies[14], 1);
				allocVertex(copies[14], 1);
				allocVertex(copies[16], 1);
				allocVertex(copies[12], 1);
				allocVertex(copies[21], 1);
				allocVertex(copies[21], 1);
				allocVertex(copies[13], 1);
				allocVertex(copies[19], 1);
				allocVertex(copies[8], 1);
				allocVertex(copies[8], 1);
				allocVertex(copies[0], 1);
				allocVertex(copies[9], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[17], 1);
				allocVertex(copies[20], 1);
				allocVertex(copies[1], 1);
				allocVertex(copies[1], 1);
				for (int i = 0; i < 24; ++i)
					allocVertex(copies[i], static_cast<unsigned>(-1));
			}
		}

		// Builds the whole beveled brick: six faces, edge strips and corners.
		void BrickMesh::buildBevel(const Vector3& size, RenderSurfaceTypes surfaces, BrickColor color)
		{
			LevelRef level = new RenderBase::Mesh::Level(RenderDevice::QUADS);
			RenderBase::Mesh::Level* meshLevel = level.getPointer();
			levels.append(level);
			Vector3 half = size * 0.5f;
			float palette = static_cast<float>(color.getClosestPaletteIndex());
			unsigned face[24];
			buildBevelFace<NORM_X>(half, currentBevel, surfaces, palette, level, face);
			buildBevelFace<NORM_Y>(half, currentBevel, surfaces, palette, level, face + 4);
			buildBevelFace<NORM_Z>(half, currentBevel, surfaces, palette, level, face + 8);
			buildBevelFace<NORM_X_NEG>(half, currentBevel, surfaces, palette, level, face + 12);
			buildBevelFace<NORM_Y_NEG>(half, currentBevel, surfaces, palette, level, face + 16);
			buildBevelFace<NORM_Z_NEG>(half, currentBevel, surfaces, palette, level, face + 20);
			if (currentBevel > 0)
			{
				Vector2 uv;
				uv.y = flatTextureOrigin.y;
				uv.x = palette * (1.0f / 32.0f) + flatTextureOrigin.x;
				unsigned copies[24];
				for (int i = 0; i < 24; ++i)
					copies[i] = allocVertex(
					    visibleGeometry.vertexArray[face[i]], visibleGeometry.normalArray[face[i]], uv, true);
				meshLevel->indexArray.append(copies[3], copies[2], copies[4], copies[7]);
				meshLevel->indexArray.append(copies[11], copies[10], copies[7], copies[6]);
				meshLevel->indexArray.append(copies[6], copies[5], copies[15], copies[14]);
				meshLevel->indexArray.append(copies[5], copies[4], copies[23], copies[22]);
				meshLevel->indexArray.append(copies[10], copies[9], copies[0], copies[3]);
				meshLevel->indexArray.append(copies[2], copies[1], copies[20], copies[23]);
				meshLevel->indexArray.append(copies[12], copies[15], copies[22], copies[21]);
				meshLevel->indexArray.append(copies[14], copies[13], copies[8], copies[11]);
				meshLevel->indexArray.append(copies[17], copies[16], copies[21], copies[20]);
				meshLevel->indexArray.append(copies[13], copies[12], copies[16], copies[19]);
				meshLevel->indexArray.append(copies[9], copies[8], copies[19], copies[18]);
				meshLevel->indexArray.append(copies[1], copies[0], copies[18], copies[17]);
				meshLevel->indexArray.append(copies[7], copies[10], copies[3], copies[3]);
				meshLevel->indexArray.append(copies[4], copies[2], copies[23], copies[23]);
				meshLevel->indexArray.append(copies[5], copies[22], copies[15], copies[15]);
				meshLevel->indexArray.append(copies[11], copies[6], copies[14], copies[14]);
				meshLevel->indexArray.append(copies[16], copies[12], copies[21], copies[21]);
				meshLevel->indexArray.append(copies[13], copies[19], copies[8], copies[8]);
				meshLevel->indexArray.append(copies[0], copies[9], copies[18], copies[18]);
				meshLevel->indexArray.append(copies[17], copies[20], copies[1], copies[1]);
				allocVertex(copies[3], 1);
				allocVertex(copies[2], 1);
				allocVertex(copies[4], 1);
				allocVertex(copies[7], 1);
				allocVertex(copies[11], 1);
				allocVertex(copies[10], 1);
				allocVertex(copies[7], 1);
				allocVertex(copies[6], 1);
				allocVertex(copies[6], 1);
				allocVertex(copies[5], 1);
				allocVertex(copies[15], 1);
				allocVertex(copies[14], 1);
				allocVertex(copies[5], 1);
				allocVertex(copies[4], 1);
				allocVertex(copies[23], 1);
				allocVertex(copies[22], 1);
				allocVertex(copies[10], 1);
				allocVertex(copies[9], 1);
				allocVertex(copies[0], 1);
				allocVertex(copies[3], 1);
				allocVertex(copies[2], 1);
				allocVertex(copies[1], 1);
				allocVertex(copies[20], 1);
				allocVertex(copies[23], 1);
				allocVertex(copies[12], 1);
				allocVertex(copies[15], 1);
				allocVertex(copies[22], 1);
				allocVertex(copies[21], 1);
				allocVertex(copies[14], 1);
				allocVertex(copies[13], 1);
				allocVertex(copies[8], 1);
				allocVertex(copies[11], 1);
				allocVertex(copies[17], 1);
				allocVertex(copies[16], 1);
				allocVertex(copies[21], 1);
				allocVertex(copies[20], 1);
				allocVertex(copies[13], 1);
				allocVertex(copies[12], 1);
				allocVertex(copies[16], 1);
				allocVertex(copies[19], 1);
				allocVertex(copies[9], 1);
				allocVertex(copies[8], 1);
				allocVertex(copies[19], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[1], 1);
				allocVertex(copies[0], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[17], 1);
				allocVertex(copies[7], 1);
				allocVertex(copies[10], 1);
				allocVertex(copies[3], 1);
				allocVertex(copies[3], 1);
				allocVertex(copies[4], 1);
				allocVertex(copies[2], 1);
				allocVertex(copies[23], 1);
				allocVertex(copies[23], 1);
				allocVertex(copies[5], 1);
				allocVertex(copies[22], 1);
				allocVertex(copies[15], 1);
				allocVertex(copies[15], 1);
				allocVertex(copies[11], 1);
				allocVertex(copies[6], 1);
				allocVertex(copies[14], 1);
				allocVertex(copies[14], 1);
				allocVertex(copies[16], 1);
				allocVertex(copies[12], 1);
				allocVertex(copies[21], 1);
				allocVertex(copies[21], 1);
				allocVertex(copies[13], 1);
				allocVertex(copies[19], 1);
				allocVertex(copies[8], 1);
				allocVertex(copies[8], 1);
				allocVertex(copies[0], 1);
				allocVertex(copies[9], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[18], 1);
				allocVertex(copies[17], 1);
				allocVertex(copies[20], 1);
				allocVertex(copies[1], 1);
				allocVertex(copies[1], 1);
				for (int i = 0; i < 24; ++i)
					allocVertex(copies[i], static_cast<unsigned>(-1));
			}
		}

		// Builds an eight-corner box used to cast the brick's shadow.
		void buildShadowBox(
		    const G3D::Vector3& halfSize, std::vector<G3D::Vector3>& vertices, std::vector<unsigned short>& indices)
		{
			vertices.reserve(8);
			indices.reserve(36);
			vertices.push_back(G3D::Vector3(-halfSize.x, -halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(-halfSize.x, -halfSize.y, halfSize.z));
			vertices.push_back(G3D::Vector3(-halfSize.x, halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(-halfSize.x, halfSize.y, halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, -halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, -halfSize.y, halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, halfSize.y, -halfSize.z));
			vertices.push_back(G3D::Vector3(halfSize.x, halfSize.y, halfSize.z));
			appendQuad(indices, 7, 5, 4, 6);
			appendQuad(indices, 2, 0, 1, 3);
			appendQuad(indices, 7, 6, 2, 3);
			appendQuad(indices, 1, 0, 4, 5);
			appendQuad(indices, 3, 1, 5, 7);
			appendQuad(indices, 6, 4, 0, 2);
		}

		BrickMesh::Cache* BrickMesh::cache;
		boost::once_flag BrickMesh::cacheFlag = BOOST_ONCE_INIT;

		void BrickMesh::initCache()
		{
			cache = new Cache();
		}

		// Builds a brick mesh, textured from the atlas when given, plus its shadow geometry.
		BrickMesh::BrickMesh(const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color,
		    const int* atlasIndices, const G3D::Vector4* rectangles, const int* flags, float margin)
		{
			meshKind = 1;

			if (atlasIndices && rectangles && flags)
				buildBevel(size, surfaceTypes, color, atlasIndices, rectangles, flags, margin);
			else
				buildBevel(size, surfaceTypes, color);

			if (shadowsEnabled && renderMode == 0)
			{
				G3D::Vector3 halfSize = size * 0.5f;
				buildShadowBox(
				    G3D::Vector3(halfSize.x - currentBevel, halfSize.y - currentBevel, halfSize.z - currentBevel),
				    shadowVertices, shadowIndices);
			}
		}

		// Creates a brick with special textures, adding a second detail level when bevels are on.
		G3D::ReferenceCountedPointer<RenderBase::Mesh> createSpecialBrick(const G3D::Vector3& size,
		    RenderSurfaceTypes surfaceTypes, BrickColor color, const int* atlasIndices, const float* rectangles,
		    const int* flags, float margin)
		{
			G3D::ReferenceCountedPointer<RenderBase::Mesh> result;
			buildingBevel = false;
			if (useBevels)
			{
				currentBevel = 0.065f;
				result = new BrickMesh(size, surfaceTypes, color, atlasIndices,
				    reinterpret_cast<const Vector4*>(rectangles), flags, margin);
				currentBevel = 0.0f;
				buildingBevel = true;
				dynamic_cast<BrickMesh*>(result.getPointer())
				    ->buildBevel(size, surfaceTypes, color, atlasIndices, reinterpret_cast<const Vector4*>(rectangles),
				        flags, margin);
				buildingBevel = false;
			}
			else
			{
				currentBevel = 0.0f;
				result = new BrickMesh(size, surfaceTypes, color, atlasIndices,
				    reinterpret_cast<const Vector4*>(rectangles), flags, margin);
			}
			return result;
		}

		// Empties the brick mesh cache.
		void BrickMesh::flushCache()
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			c.meshes.clear();
		}

		// Drops cached meshes that only the cache still references.
		void BrickMesh::releaseUnused()
		{
			boost::call_once(&initCache, cacheFlag);
			Cache& c = *cache;
			boost::recursive_mutex::scoped_lock lock(c.mutex);
			for (std::map<Lookup, Variations>::iterator i = c.meshes.begin(); i != c.meshes.end(); ++i)
			{
				for (int k = 0; k < 4; ++k)
				{
					if (i->second.meshes[k].notNull() && i->second.meshes[k].isLastReference())
						i->second.meshes[k] = NULL;
				}
			}
		}

		// Returns a cached brick mesh, keeping a few random variations per key.
		G3D::ReferenceCountedPointer<RenderBase::Mesh> BrickMesh::create(
		    const G3D::Vector3& size, RenderSurfaceTypes surfaceTypes, BrickColor color)
		{
			Lookup lookup = {size, surfaceTypes, color};
			boost::call_once(initCache, cacheFlag);
			Cache* c = cache;
			boost::recursive_mutex::scoped_lock lock(c->mutex);
			Variations& variation = c->meshes[lookup];
			size_t index = variation.count == 4 ? G3D::iRandom(0, 3) : std::min(3, G3D::iRandom(0, 8));
			G3D::ReferenceCountedPointer<RenderBase::Mesh> thisMesh = variation.meshes[index];
			if (thisMesh.isNull())
			{
				buildingBevel = false;
				if (useBevels)
				{
					currentBevel = 0.065f;
					thisMesh = new BrickMesh(size, surfaceTypes, color, NULL, NULL, NULL, 0.0f);
					currentBevel = 0.0f;
					buildingBevel = true;
					dynamic_cast<BrickMesh*>(thisMesh.getPointer())->buildBevel(size, surfaceTypes, color);
					buildingBevel = false;
				}
				else
				{
					currentBevel = 0.0f;
					thisMesh = new BrickMesh(size, surfaceTypes, color, NULL, NULL, NULL, 0.0f);
				}
				variation.meshes[index] = thisMesh;
				variation.count++;
				if (++c->count % 100 == 0)
				{
					G3D::ReferenceCountedPointer<RenderBase::Mesh> keep = variation.meshes[index];
					releaseUnused();
				}
			}
			return thisMesh;
		}

// INFERRED: table names from the updateMesh call-site order (torso, left/right arm, left/right leg); data identical to
// exe.

		const float atlasRects[72] = {0.333333343f, 0.0f, 0.166666672f, 0.333333343f, 0.0f, 0.333333343f, 0.333333343f,
		    0.333333343f, 0.5f, 0.0f, 0.166666672f, 0.333333343f, 0.666666687f, 0.0f, 0.333333343f, 0.333333343f, 0.0f,
		    0.166666672f, 0.333333343f, 0.166666672f, 0.0f, 0.0f, 0.333333343f, 0.166666672f, 0.333333343f,
		    0.333333343f, 0.166666672f, 0.333333343f, 0.5f, 0.333333343f, 0.166666672f, 0.333333343f, 0.666666687f,
		    0.333333343f, 0.166666672f, 0.333333343f, 0.833333313f, 0.333333343f, 0.166666672f, 0.333333343f, 0.0f,
		    0.666666687f, 0.166666672f, 0.166666672f, 0.0f, 0.833333313f, 0.166666672f, 0.166666672f, 0.333333343f,
		    0.666666687f, 0.166666672f, 0.333333343f, 0.5f, 0.666666687f, 0.166666672f, 0.333333343f, 0.666666687f,
		    0.666666687f, 0.166666672f, 0.333333343f, 0.833333313f, 0.666666687f, 0.166666672f, 0.333333343f,
		    0.166666672f, 0.666666687f, 0.166666672f, 0.166666672f, 0.166666672f, 0.833333313f, 0.166666672f,
		    0.166666672f};
		const int torsoIndices[6] = {3, 1, 2, 0, 4, 5}; // 941568
		const int rightArmIndices[6] = {7, 9, 6, 8, 10, 11}; // 941580
		const int leftArmIndices[6] = {14, 12, 13, 15, 16, 17}; // 941598
		const int rightLegIndices[6] = {7, 9, 6, 8, 10, 11}; // 9415b0
		const int leftLegIndices[6] = {14, 12, 13, 15, 16, 17}; // 9415c8
		const int torsoFlags[6] = {2, 2, 2, 2, 2, 1}; // 9415e0
		const int rightArmFlags[6] = {2, 2, 2, 2, 2, 1}; // 9415f8
		const int leftArmFlags[6] = {2, 2, 2, 2, 2, 1}; // 941610
		const int rightLegFlags[6] = {2, 2, 2, 2, 2, 1}; // 941628
		const int leftLegFlags[6] = {2, 2, 2, 2, 2, 1}; // 941640

		template class MeshFactory<SphereMesh, 1>;
		template class MeshFactory<CylinderAlongXMesh, 1>;
		template class MeshFactory<HeadMesh, 1>;
		template class MeshFactory<WedgeMesh, 1>;
		template class MeshFactory<TorsoMesh, 1>;
		template class MeshFactory<PBBMesh, 4>;

		LevelBuilder::LevelBuilder(G3D::ReferenceCountedPointer<RenderBase::Mesh::Level>& level, G3D::Vector3 size,
		    RenderSurfaceTypes surfaceTypes)
		    : halfSize(size * 0.5f), surfaceTypes(surfaceTypes), level(level), textureScale(2.0f, 2.0f)
		{
		}

		// Builds all six faces.
		void LevelBuilder::build(Purpose purpose)
		{
			buildTop(purpose);
			buildBottom(purpose);
			buildLeft(purpose);
			buildRight(purpose);
			buildFront(purpose);
			buildBack(purpose);
		}

		// Appends a triangle, expressed as a degenerate quad if needed.
		void LevelBuilder::appendQuadFromVertexIndices(unsigned int a, unsigned int b, unsigned int c)
		{
			switch (level->primitive)
			{
				case G3D::RenderDevice::TRIANGLES:
					level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(b, 1),
					    RenderBase::Mesh::allocVertex(c, 1));
					break;
				case G3D::RenderDevice::QUADS:
					level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(a, 1),
					    RenderBase::Mesh::allocVertex(b, 1), RenderBase::Mesh::allocVertex(c, 1));
					break;
			}
		}

		// Appends a quad as two triangles or one quad.
		void LevelBuilder::appendQuadFromVertexIndices(unsigned int a, unsigned int b, unsigned int c, unsigned int d)
		{
			switch (level->primitive)
			{
				case G3D::RenderDevice::TRIANGLES:
					level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(b, 1),
					    RenderBase::Mesh::allocVertex(c, 1));
					level->indexArray.append(RenderBase::Mesh::allocVertex(c, 1), RenderBase::Mesh::allocVertex(d, 1),
					    RenderBase::Mesh::allocVertex(a, 1));
					break;
				case G3D::RenderDevice::QUADS:
					level->indexArray.append(RenderBase::Mesh::allocVertex(a, 1), RenderBase::Mesh::allocVertex(b, 1),
					    RenderBase::Mesh::allocVertex(c, 1), RenderBase::Mesh::allocVertex(d, 1));
					break;
			}
		}

		void LevelBuilder::appendQuadFromIndexArray(int a, int b, int c)
		{
			appendQuadFromVertexIndices(level->indexArray[a], level->indexArray[b], level->indexArray[c]);
		}

		void LevelBuilder::appendQuadFromIndexArray(int a, int b, int c, int d)
		{
			appendQuadFromVertexIndices(
			    level->indexArray[a], level->indexArray[b], level->indexArray[c], level->indexArray[d]);
		}

		// Builds only the face for the given side.
		void LevelBuilder::buildFace(NormalId normalId, Purpose purpose)
		{
			switch (normalId)
			{
				case NORM_X:
					buildRight(purpose);
					break;
				case NORM_Y:
					buildTop(purpose);
					break;
				case NORM_Z:
					buildBack(purpose);
					break;
				case NORM_X_NEG:
					buildLeft(purpose);
					break;
				case NORM_Y_NEG:
					buildBottom(purpose);
					break;
				case NORM_Z_NEG:
					buildFront(purpose);
					break;
			}
		}
	}
}
