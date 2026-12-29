// BrickMesh.cpp
// Ogre brick/bevel/part meshes, RbxEntity/RbxSubEntity/VisualEngine, and GUI widgets.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/BrickMesh.h"
#include "GlobalSettingsValues.h"
#include "ViewNew/PBBMesh.h"
#include "OgreRbx/RbxEntity.h"
#include "OgreRbx/RbxSubEntity.h"
#include "OgreRbx/RbxSubMesh.h"
#include "OgreRbx/RbxSceneNode.h"
#include "OgreRbx/VisualEngine.h"
#include "OgreRbx/RbxSky.h"
#include <OgreSceneManager.h>
#include <OgreBillboardSet.h>
#include <OgreBillboard.h>
#include <OgreManualObject.h>
#include <OgreMaterialManager.h>
#include <OgreTextureManager.h>
#include <OgreMeshManager.h>
#include <OgreStringConverter.h>
#include <OgreViewport.h>
#include <G3D/BinaryInput.h>
#include <G3D/fileutils.h>
#include <GLG3D/LightingParameters.h>
#include "gui/GuiDraw.h"
#include "AppDraw/Textures.h"
#include "humanoid/Humanoid.h"
#include "AppDraw/DrawAdorn.h"
#include "Network/Players.h" // findLocalCharacter 0049aca0 (getLocalHumanoidFromContext 005d9bb0)
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Teams.h"
#include "util/Color.h"        // Color::lightGreen 005d7560
#include "v8datamodel/ForceField.h"
#include "v8datamodel/JointInstance.h"
#include "humanoid/HumanoidStates.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/Selection.h" // FilteredSelection<PartInstance> (getIgnorePrims 005db9e0)
#include "v8tree/ServiceFind.h"
#include "v8kernel/Kernel.h"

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

#define NOMINMAX // VisualEngine.h pulls <windows.h>; std::max below

namespace Ogre
{
	// INFERRED spelling and derived argument.
	void RbxEntity::addSubEntity(RbxSubEntity* subEntity)
	{
		mSubEntityList.push_back(subEntity);
	}
}

// INFERRED names. Shadow settings; written by CRobloxWnd, only read here.
bool nativeShadowThrottle = true;
int nativeShadowMode = 2;
float nativeLodLowMs = 50.0f;
float nativeLodHighMs = 100.0f;

namespace Ogre
{
	// INFERRED name: writes the non-owning FrameHistory pointer.
	void RbxEntity::setFrameHistory(FrameHistory* history)
	{
		mHistory = history;
	}

	// Sets default level-of-detail and culling values.
	RbxEntity::RbxEntity()
	{
		mLodBudget = 20.0f;
		mInitialised = true;
		mHistory = 0;
		mVisibilityCulling = true;
		mRecordHistory = true;
		mMinimumLod = 888;
	}

	// Deletes its sub-entities.
	RbxEntity::~RbxEntity()
	{
		for (int i = 0; i < static_cast<int>(getNumSubEntities()); ++i)
		{
			RbxSubEntity* subEntity = dynamic_cast<RbxSubEntity*>(mSubEntityList[i]);
			if (subEntity)
				delete subEntity;
		}
		mSubEntityList.clear();
	}

	void RbxEntity::setSubEntitiesVisible(bool visible)
	{
		for (int i = 0; i < static_cast<int>(mSubEntityList.size()); ++i)
			mSubEntityList[i]->setVisible(visible);
	}

	// Creates a sub-entity for a submesh and copies its material.
	SubEntity* RbxEntity::createSubEntity(SubMesh* subMesh, unsigned int lod)
	{
		RbxSubEntity* subEntity = new RbxSubEntity(this, subMesh, lod);
		if (subMesh->isMatInitialised())
			subEntity->setMaterialName(subMesh->getMaterialName());
		mSubEntityList.push_back(subEntity);
		return subEntity;
	}

	// INFERRED: RankedShadow name.
	struct RankedShadow
	{
		RbxSubEntity* sub;
		float priority;

		bool operator<(const RankedShadow& rhs) const { return priority < rhs.priority; }
	};

	struct RankedSubIndex
	{
		unsigned index;
		float priority;

		bool operator<(const RankedSubIndex& rhs) const
		{
			return priority < rhs.priority;
		}
	};

	// Values of mVisibility.
	enum
	{
		VisibleSubEntity = 1,
		CulledByCamera = 2,
		DroppedForFrameTime = 3
	};

	// Culls parts against the camera and drops the farthest ones when frame time rises.
	void RbxEntity::updateForCamera(Camera* camera)
	{
		RbxSceneNode* node = dynamic_cast<RbxSceneNode*>(getParentNode());
		std::vector<RankedSubIndex> order;
		bool adaptive = nativeShadowThrottle && mHistory;
		if (adaptive)
		{
			order.resize(mSubEntityList.size());
			order.erase(order.begin(), order.end());
		}
		if (mSubEntityList.size())
		{
			mVisibility.resize(mSubEntityList.size(), 0);
			memset(&mVisibility[0], 0, mVisibility.size());
		}
		for (int i = 0; i < static_cast<int>(mSubEntityList.size()); ++i)
		{
			RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[i]);
			Vector3 translation = sub->mTransform.getTrans();
			bool visible = true;
			SubMesh* mesh = sub->SubEntity::getSubMesh();
			if (!mesh)
				mesh = sub->getSubMesh(1);
			Sphere bounds = node->getSphere(mesh);
			bounds.setCenter(bounds.getCenter() + translation);
			if (mVisibilityCulling)
				visible = camera->isVisible(bounds);
			sub->setVisible(visible);
			if (!visible)
				mVisibility[i] = CulledByCamera;
			else
			{
				mVisibility[i] = VisibleSubEntity;
				if (adaptive)
				{
					RankedSubIndex item;
					item.index = i;
					float depth = Math::Sqrt(sub->getSquaredViewDepth(camera));
					item.priority =
					    static_cast<float>(depth - bounds.getRadius() - (sub->getCustomValue() == 1.0f) * 1000000.0);
					order.push_back(item);
				}
			}
		}
		if (adaptive)
		{
			int selected = order.size();
			if (mHistory->getCount() > 30)
			{
				const FrameHistory::Frame& last = *mHistory->get(0);
				float median = mHistory->median(20);
				float inverse = 1.0f / median;
				float change = Math::Abs((median - last.time) * inverse);
				if (!(change <= 0.2f))
				{
					if (last.values[1] < last.values[0])
					{
						selected = order.size();
						selected = (int)(last.values[1] < static_cast<float>(selected) ? last.values[1]
						                                                               : static_cast<float>(selected));
					}
					else
						selected = order.size();
				}
				else
				{
					if (median > nativeLodLowMs)
					{
						// Native truncates this fraction before applying its budget math.
						int minimumFraction = static_cast<int>(mLodBudget * 0.01f);
						float low = nativeLodLowMs;
						float high = nativeLodHighMs;
						if (median > nativeLodHighMs)
							selected = static_cast<int>(minimumFraction * last.values[1]);
						else
						{
							float factor = 1.0f -
							    Math::Sin((median - low) * Math::HALF_PI / (high - low), false) * (1.0f - minimumFraction);
							selected = static_cast<int>(factor * last.values[1]);
						}
						if (selected < static_cast<float>(mSubEntityList.size()) * minimumFraction)
							selected = static_cast<int>(static_cast<float>(mSubEntityList.size()) * minimumFraction);
						if (Math::Abs(last.values[1] - selected) < 40.0f)
							selected = static_cast<int>(last.values[1]);
						if (selected < mMinimumLod)
							selected = mMinimumLod;
						if (selected > static_cast<int>(order.size()))
							selected = order.size();
					}
					else
					{
						if (last.values[1] < last.values[0])
						{
							selected = static_cast<int>(last.values[1]);
							float growth = (nativeLodLowMs - median) * inverse;
							int grown = static_cast<int>((growth > 1.2f ? 1.2f : growth) * selected);
							if (grown >= selected + 40)
								selected = grown;
							if (selected > static_cast<int>(order.size()))
								selected = order.size();
						}
						else
							selected = order.size();
					}
				}
			}
			if (selected < static_cast<int>(order.size()))
			{
				std::sort(order.begin(), order.end());
				for (int i = selected; i < static_cast<int>(order.size()); ++i)
				{
					RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[order[i].index]);
					sub->setVisible(false);
					mVisibility[order[i].index] = DroppedForFrameTime;
				}
			}
			if (mRecordHistory)
			{
				FrameHistory::Frame sample;
				mHistory->push(sample);
				FrameHistory::Frame& last = *mHistory->get(0);
				last.values[0] = order.size();
				last.values[1] = selected;
			}
		}
	}

	// Collects the shadow casters this entity contributes for a camera and light.
	void RbxEntity::collect(Camera* camera, Light* light, std::vector<ShadowCaster*>& output)
	{
		output.erase(output.begin(), output.end());
		bool updated = mCameraNotified;
		if (!updated)
		{
			updateForCamera(camera);
			mCameraNotified = true;
		}
		const Vector3& minimum = mBounds.getMinimum();
		// Leftover: none of these distances is used.
		const Vector3* corners = mBounds.getAllCorners();
		for (int i = 0; i < 8; ++i)
			if (camera->isVisible(corners[i]))
				corners[i].distance(camera->getDerivedPosition());
		float farDistance, distance;
		{
			std::vector<Plane> planes;
			planes.push_back(Plane(Vector3(1, 0, 0), Vector3(mBounds.getMaximum().x, 0, 0)));
			planes.push_back(Plane(Vector3(-1, 0, 0), Vector3(minimum.x, 0, 0)));
			planes.push_back(Plane(Vector3(0, 1, 0), Vector3(0, mBounds.getMaximum().y, 0)));
			planes.push_back(Plane(Vector3(0, -1, 0), Vector3(0, minimum.y, 0)));
			planes.push_back(Plane(Vector3(0, 0, 1), Vector3(0, 0, mBounds.getMaximum().z)));
			planes.push_back(Plane(Vector3(0, 0, -1), Vector3(0, 0, minimum.z)));
			const Vector3* frustum = camera->getWorldSpaceCorners();
			Ray rays[4];
			for (int i = 0; i < 4; ++i)
			{
				rays[i].setOrigin(frustum[i]);
				Vector3 direction = frustum[i + 4] - frustum[i];
				direction.normalise();
				rays[i].setDirection(direction);
			}
			distance = -1.0f;
			for (int i = 0; i < 4; ++i)
			{
				const Ray& ray = rays[i];
				float nearest = 1000000000.0f;
				for (int j = 0; j < 6; ++j)
				{
					if (planes[j].getSide(ray.getOrigin()) == Plane::NEGATIVE_SIDE)
					{
						std::pair<bool, Real> hit = ray.intersects(planes[j]);

						if (hit.first)
							nearest = std::min(nearest, hit.second);
					}
				}
				if (nearest != 1000000000.0 && nearest < 10000.0f)
					distance = std::max(nearest, distance);
			}
			farDistance = camera->getNearClipDistance() + distance;
		}
		float oldFar;
		if (farDistance > 0)
		{
			oldFar = camera->getFarClipDistance();
			camera->setFarClipDistance(farDistance);
		}
		// Point light volumes are only needed when the light is off screen; a light whose range is off screen
		// leaves lightVisible and volumes unset.
		bool lightVisible;
		const PlaneBoundedVolumeList* volumes;
		if (light->getType() == Light::LT_DIRECTIONAL)
		{
			AxisAlignedBox aabb; // computed but never read
			const Vector3* corners = camera->getWorldSpaceCorners();
			Vector3 min, max;

			const Vector3& dir = light->getDerivedDirection();

			Vector3 extrude = dir * -10000.0f;
			const Vector3& e = extrude;
			const Vector3& c0 = corners[0];
			min = max = c0;
			min.makeFloor(c0 + extrude);
			max.makeCeil(c0 + extrude);
			const Vector3& e2 = extrude;
			for (size_t c = 1; c < 8; ++c)
			{
				min.makeFloor(corners[c]);
				max.makeCeil(corners[c]);
				min.makeFloor(corners[c] + e);
				max.makeCeil(corners[c] + e2);
			}
			aabb.setExtents(min, max);
			lightVisible = false;
			volumes = &light->_getFrustumClipVolumes(camera);
		}
		else
		{
			Sphere sphere(light->getDerivedPosition(), light->getAttenuationRange());
			if (camera->isVisible(sphere))
			{
				lightVisible = camera->isVisible(light->getDerivedPosition());
				if (!lightVisible)
					volumes = &light->_getFrustumClipVolumes(camera);
				else
					volumes = 0;
			}
		}
		for (int i = 0; i < static_cast<int>(getNumSubEntities()); ++i)
		{
			RbxSubEntity* sub = dynamic_cast<RbxSubEntity*>(mSubEntityList[i]);
			if (!sub->getCastShadows())
				continue;
			if (sub->getMaterial()->getTechnique(0)->getPass(0)->isTransparent())
				continue;
			// Mode 0 casts only custom value 1 and up, mode 1 from 0.5, mode 2 everything.
			switch (nativeShadowMode)
			{
			case 0:
				if (sub->getCustomValue() < 1.0f)
					continue;
				break;
			case 1:
				if (sub->getCustomValue() < 0.5f)
					continue;
				break;
			}
			if (sub->isVisible())
				output.push_back(sub);
			else
			{
				if (mVisibility[i] == DroppedForFrameTime)
					continue;
				if (lightVisible && light->getType() != Light::LT_DIRECTIONAL)
					continue;
				PlaneBoundedVolumeList::const_iterator it, iend;
				iend = volumes->end();
				for (it = volumes->begin(); it != iend; ++it)
				{
					if (it->intersects(sub->getWorldBoundingBox()))
					{
						output.push_back(sub);
						break;
					}
				}
			}
		}
		if (farDistance > 0)
			camera->setFarClipDistance(oldFar);
		if (nativeShadowThrottle && mHistory && nativeShadowMode >= 1)
		{
			// values[0] / [1]: parts that passed culling / parts kept visible (see updateForCamera).
			const FrameHistory::Frame& lastFrame = *mHistory->get(0);
			float lastCandidates = lastFrame.values[0];
			float lastSelected = lastFrame.values[1];
			float ratio = lastSelected / lastCandidates;
			int desired = static_cast<int>(output.size() * ratio);
			if ((ratio < 1.0f || desired > 2 * lastSelected) && output.size() + lastSelected > 1000.0f)
			{
				std::vector<RankedShadow> order;
				for (int i = 0; i < static_cast<int>(output.size()); ++i)
				{
					RbxSubEntity* sub = static_cast<RbxSubEntity*>(output[i]);
					SubMesh* mesh = sub->getCoarsestSubMesh();
					RankedShadow item;
					item.sub = sub;
					float depth = Math::Sqrt(sub->getSquaredViewDepth(camera));
					item.priority = static_cast<float>(depth - static_cast<RbxSubMesh*>(mesh)->radius -
					                                   (sub->getCustomValue() == 1.0f) * 1000000.0 -
					                                   (sub->getCustomValue() == 0.5f) * 100);
					order.push_back(item);
				}
				std::sort(order.begin(), order.end());
				int guaranteed = 0;
				for (int i = 0; i < static_cast<int>(order.size()); ++i)
				{
					if (!(order[i].priority >= 1.0f))
						break;
					++guaranteed;
				}
				desired = std::max(desired, guaranteed);
				desired = std::min(desired, 2 * static_cast<int>(lastSelected));
				if (desired + lastSelected < 1000.0f)
					desired = static_cast<int>(1000.0f - lastSelected);
				int keep = desired;
				output.resize(keep, 0);
				for (int i = 0; i < keep; ++i)
					output[i] = order[i].sub;
			}
		}
	}

	// Entity::_updateRenderQueue without the skeleton / vertex-animation parts (Roblox's fork has none):
	// a manual LOD hands over to its LOD entity, otherwise every visible sub-entity goes to the queue.
	void RbxEntity::_updateRenderQueue(RenderQueue* queue)
	{
		if (!mInitialised)
			return;
		if (mMeshLodIndex > 0 && mMesh->isLodManual())
		{
			mLodEntityList[mMeshLodIndex - 1]->_updateRenderQueue(queue);
			return;
		}
		SubEntityList::iterator i, iend = mSubEntityList.end();
		for (i = mSubEntityList.begin(); i != iend; ++i)
		{
			if ((*i)->isVisible())
			{
				if (mRenderQueueIDSet)
					queue->addRenderable(*i, mRenderQueueID);
				else
					queue->addRenderable(*i);
			}
		}
	}

	// The per-frame camera notification runs the camera work once until something clears the flag.
	void RbxEntity::_notifyCurrentCamera(Camera* camera)
	{
		if (!mCameraNotified)
		{
			updateForCamera(camera);
			mCameraNotified = true;
		}
	}

	// INFERRED: member name.
	void RbxEntity::setMesh(MeshPtr mesh)
	{
		mMesh = mesh;
	}

	// INFERRED name: clears Entity::mSubEntityList.
	void RbxEntity::clearSubEntities()
	{
		mSubEntityList.clear();
	}

	// Removes and deletes one sub-entity.
	void RbxEntity::removeSubEntity(RbxSubEntity* subEntity)
	{
		for (SubEntityList::iterator it = mSubEntityList.begin(); it != mSubEntityList.end(); ++it)
		{
			if (*it == subEntity)
			{
				mSubEntityList.erase(it);
				break;
			}
		}
		delete subEntity;
	}
}

void Ogre::RbxEntity::mergeBounds(Ogre::AxisAlignedBox box)
{
	mBounds = box;
}

namespace Ogre
{
	// Loads the sky textures and creates the sun, moon and star materials and geometry.
	RbxSky::RbxSky(SceneManager* sceneManager, const String& path, bool enabled)
	    : mSunRaysVisible(false),
	      mEnabled(enabled)
	{
		if (mEnabled)
		{
			mMoonTexture = TextureManager::getSingleton().load(path + "moon.jpg", "General");
			mSunTexture = TextureManager::getSingleton().load(path + "sun.jpg", "General");
			mSunRaysTexture = TextureManager::getSingleton().load(path + "sun-rays.jpg", "General");
			const String& prefix = sceneManager->getName();

			mSunMaterial = MaterialManager::getSingleton().create(prefix + "sunMatl", "General");
			mSunMaterial->setSceneBlending(SBF_ONE, SBF_ONE);
			TextureUnitState* texture = mSunMaterial->getTechnique(0)->getPass(0)->createTextureUnitState();
			texture->setColourOperationEx(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setAlphaOperation(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setTextureName(mSunTexture->getName());
			mSunMaterial->setDepthWriteEnabled(false);
			mSunMaterial->setLightingEnabled(false);
			mSunRaysMaterial = mSunMaterial->clone(prefix + "sunRaysMatl");
			mSunRaysMaterial->getTechnique(0)->getPass(0)->getTextureUnitState(0)->setTextureName(
			    mSunRaysTexture->getName());

			mMoonMaterial = MaterialManager::getSingleton().create(prefix + "moonMatl", "General");
			mMoonMaterial->setSceneBlending(SBF_SOURCE_ALPHA, SBF_ONE);
			texture = mMoonMaterial->getTechnique(0)->getPass(0)->createTextureUnitState();
			texture->setColourOperationEx(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setAlphaOperation(LBX_MODULATE, LBS_TEXTURE, LBS_CURRENT);
			texture->setTextureName(mMoonTexture->getName());
			texture->setTextureName(mMoonTexture->getName());
			mMoonMaterial->setDepthWriteEnabled(false);
			mMoonMaterial->setLightingEnabled(false);

			mSun = sceneManager->createBillboardSet(prefix + "sun", 1);
			mSun->setDefaultDimensions(1000.0f, 1000.0f);
			mSun->createBillboard(Vector3::ZERO);
			mSun->createBillboard(Vector3::ZERO);
			mSun->createBillboard(Vector3::ZERO);
			mSun->setMaterialName(prefix + "sunMatl");
			mSunRays = sceneManager->createBillboardSet(prefix + "sunRays", 1);
			mSunRays->setDefaultDimensions(1000.0f, 1000.0f);
			mSunRays->createBillboard(Vector3::ZERO);
			mSunRays->setMaterialName(prefix + "sunRaysMatl");
			mMoon = sceneManager->createBillboardSet(prefix + "moon", 1);
			mMoon->setDefaultDimensions(500.0f, 500.0f);
			mMoon->createBillboard(Vector3::ZERO);
			mMoon->setMaterialName(prefix + "moonMatl");
			mSkyNode = sceneManager->createSceneNode(prefix + "skyNode");
			mSunNode = mSkyNode->createChildSceneNode(prefix + "sunNode");
			mMoonNode = mSkyNode->createChildSceneNode(prefix + "moonNode");
			mSunNode->attachObject(mSun);
			mSunNode->attachObject(mSunRays);
			mMoonNode->attachObject(mMoon);
			mSun->setCastShadows(false);
			mSunRays->setCastShadows(false);
			mMoon->setCastShadows(false);

			int i;
			if (G3D::fileExists(path + "real.str"))
			{
				G3D::BinaryInput input(path + "real.str", G3D::G3D_LITTLE_ENDIAN, true);
				String header = input.readString(5);
				int count = input.readInt16();
				mStarPositions.resize(count);
				mStarIntensities.resize(count);
				for (i = 0; i < count; ++i)
				{
					float x = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					float y = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					float z = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					mStarPositions[i] = Vector3(x, y, z) * 1000.0f;
					double intensity = (2.0f * input.readInt16() + 1.0f) / 65535.0f;
					mStarIntensities[i] = intensity * intensity + 0.3f;
				}
			}
			else
			{
				mStarPositions.resize(3000);
				mStarIntensities.resize(mStarPositions.size());
				for (i = mStarPositions.size() - 1; i >= 0; --i)
				{
					G3D::Vector3 point = G3D::Vector3::random();
					mStarPositions[i] = Vector3(point.x * 1000.0f, point.y * 1000.0f, point.z * 1000.0f);
					double intensity = std::rand() / static_cast<float>(RAND_MAX);
					mStarIntensities[i] = intensity * intensity + 0.3f;
				}
			}
			mStarsNode = sceneManager->createSceneNode(prefix + "starsNode");
			for (int size = 1; size <= 3; ++size)
			{
				mStarsMaterial = MaterialManager::getSingleton().create(
				    prefix + "starsMatl" + StringConverter::toString(size), "General");
				mStarsMaterial->setDepthWriteEnabled(false);
				mStarsMaterial->setLightingEnabled(false);
				mStarsMaterial->setPointSize(size + 0.2f);
				String objectName = prefix + "st" + StringConverter::toString(size);
				ManualObject* stars = new ManualObject(objectName);
				stars->begin(mStarsMaterial->getName(), RenderOperation::OT_POINT_LIST);
				for (int i = 0; i < static_cast<int>(mStarPositions.size()); ++i)
				{
					if (mStarIntensities[i] * 3.0f > size - 1 && mStarIntensities[i] * 3.0f <= size)
						stars->position(mStarPositions[i][0], mStarPositions[i][1], mStarPositions[i][2]);
				}
				stars->end();
				stars->setMaterialName(0, mStarsMaterial->getName());
				mStarsNode->attachObject(stars);
				stars->setCastShadows(false);
			}
		}
	}

	RbxSky::~RbxSky() {}

	// Keeps the sky centred on the camera and queues it behind the scene.
	void RbxSky::update(Camera* camera, RenderQueue* queue, RenderQueueGroupID)
	{
		Vector3 position = camera->getDerivedPosition();
		mMoonNode->setPosition(mMoonPosition + position);
		mSunNode->setPosition(mSunPosition + position);
		mStarsNode->setPosition(position);
		queue->getQueueGroup(RENDER_QUEUE_1)->setShadowsEnabled(false);
		queue->getQueueGroup(RENDER_QUEUE_2)->setShadowsEnabled(false);
		mMoon->setRenderQueueGroup(RENDER_QUEUE_1);
		mMoon->_notifyCurrentCamera(camera);
		mMoon->_updateRenderQueue(queue);
		mSun->setRenderQueueGroup(RENDER_QUEUE_2);
		mSun->_notifyCurrentCamera(camera);
		mSun->_updateRenderQueue(queue);
		if (mSunRaysVisible)
		{
			mSunRays->setRenderQueueGroup(RENDER_QUEUE_2);
			mSunRays->_notifyCurrentCamera(camera);
			mSunRays->_updateRenderQueue(queue);
		}
		if (mStarsVisible)
		{
			SceneNode::ObjectIterator i = mStarsNode->getAttachedObjectIterator();
			while (i.hasMoreElements())
			{
				ManualObject* stars = dynamic_cast<ManualObject*>(i.getNext());
				stars->setRenderQueueGroup(RENDER_QUEUE_1);
				stars->_notifyCurrentCamera(camera);
				stars->_updateRenderQueue(queue);
			}
		}
	}

	// Sets the background colour and updates the sun, moon and stars.
	void RbxSky::setLighting(VisualEngine* engine, const G3D::LightingParameters& lighting)
	{
		engine->viewport->setBackgroundColour(
		    ColourValue(lighting.skyAmbient.r, lighting.skyAmbient.g, lighting.skyAmbient.b, 1.0f));
		if (mEnabled)
		{
			updateMoonAndStars(engine, lighting);
			updateSun(engine, lighting);
		}
	}

	// Shows and fades the stars and places the moon based on the lighting.
	void RbxSky::updateMoonAndStars(VisualEngine*, const G3D::LightingParameters& lighting)
	{
		if (lighting.moonPosition.y > -.3f)
		{
			mStarsVisible = true;
			MeshPtr mesh(MeshManager::getSingleton().getByName("starsMesh"));
			if (!mesh.isNull())
			{
				if (0.3f < lighting.skyAmbient.r && lighting.skyAmbient.r < .7f)
				{
					for (int i = 0; i < 3; ++i)
					{
						MaterialManager& manager = MaterialManager::getSingleton();
						MaterialPtr material(manager.getByName(mesh->getSubMesh(static_cast<unsigned short>(i))->getMaterialName()));
						material->setSceneBlending(SBF_ONE_MINUS_DEST_COLOUR, SBF_ZERO);
					}
				}
				else
				{
					for (int i = 0; i < 3; ++i)
					{
						MaterialManager& manager = MaterialManager::getSingleton();
						MaterialPtr material(manager.getByName(mesh->getSubMesh(static_cast<unsigned short>(i))->getMaterialName()));
						material->setSceneBlending(SBT_REPLACE);
					}
				}
			}
		}
		else
			mStarsVisible = false;
		G3D::Vector3 moon = lighting.physicallyCorrect ? lighting.trueMoonPosition : lighting.moonPosition;
		float alpha = std::min(1.f - lighting.skyAmbient.g + .1f, 1.f);
		G3D::Vector3 world = moon * 2700.f;
		mMoonNode->setPosition(world.x, world.y, world.z);
		mMoon->getBillboard(0)->setColour(ColourValue(alpha, alpha, alpha, 1.f));
		mMoonPosition = Vector3(world.x, world.y, world.z);
	}

	// Positions and tints the sun, fading it near the horizon.
	void RbxSky::updateSun(VisualEngine*, const G3D::LightingParameters& lighting)
	{
		G3D::Vector3 sun = lighting.physicallyCorrect ? lighting.trueSunPosition : lighting.sunPosition;
		G3D::Color3 color = lighting.emissiveScale * 0.8f;
		if (sun.y < 0)
		{
			float factor = G3D::max(0.0f, (sun.y + 0.1f) * 10.0f);
			color *= factor;
		}
		sun *= 2700.0f;
		mSunNode->setPosition(sun.x, sun.y, sun.z);
		mSun->getBillboard(0)->setColour(ColourValue(color.r, color.g, color.b));
		mSun->getBillboard(1)->setColour(ColourValue(color.r, color.g, color.b));
		mSun->getBillboard(2)->setColour(ColourValue(color.r, color.g, color.b));
		mSunPosition = Vector3(sun.x, sun.y, sun.z);
		if (0 < sun.x && sun.y >= -0.1)
		{
			float brightness =
			    static_cast<float>(0.25599999237060506 *
			                       G3D::max(0.0f, G3D::min(1.0f, 1.0f - sun.y / static_cast<float>(sqrt(2.0)) * 2.0f)));
			G3D::Color4 rays = G3D::Color4(1, 1, 1, 1) * brightness;
			mSunRays->getBillboard(0)->setColour(ColourValue(rays.r, rays.g, rays.b, rays.a));
			mSunRaysVisible = true;
		}
		else
			mSunRaysVisible = false;
	}

	RbxSceneNode::SphereMap* RbxSceneNode::spheres;

	// Copies the local transform as the derived one and uses a huge bounding box.
	void RbxSceneNode::_update(bool updateChildren, bool parentHasChanged)
	{
		mDerivedOrientation = mOrientation;
		mDerivedPosition = mPosition;
		mDerivedScale = mScale;
		mWorldAABB.setExtents(-10000, -10000, -10000, 10000, 10000, 10000);
	}

	// Merges the bounds of attached objects and child nodes.
	void RbxSceneNode::_updateBounds(void)
	{
		mWorldAABB.setNull();
		ObjectMap::iterator i;
		for (i = mObjectsByName.begin(); i != mObjectsByName.end(); ++i)
			mWorldAABB.merge(i->second->getWorldBoundingBox(true));
		ChildNodeMap::iterator child;
		for (child = mChildren.begin(); child != mChildren.end(); ++child)
			mWorldAABB.merge(static_cast<SceneNode*>(child->second)->_getWorldAABB());
	}

	// Queues visible objects for rendering and visits child nodes.
	void RbxSceneNode::_findVisibleObjects(Camera* cam, RenderQueue* queue, VisibleObjectsBoundsInfo* visibleBounds,
	    bool includeChildren, bool displayNodes, bool onlyShadowCasters)
	{
		ObjectMap::iterator iobj;
		ObjectMap::iterator iobjend = mObjectsByName.end();
		for (iobj = mObjectsByName.begin(); iobj != iobjend; ++iobj)
		{
			iobj->second->_notifyCurrentCamera(cam);
			if (iobj->second->isVisible() && (!onlyShadowCasters || iobj->second->getCastShadows()))
			{
				iobj->second->_updateRenderQueue(queue);
				if (visibleBounds)
				{
					visibleBounds->merge(
					    iobj->second->getWorldBoundingBox(true), iobj->second->getWorldBoundingSphere(true), cam);
				}
			}
		}

		if (includeChildren)
		{
			ChildNodeMap::iterator child, childend;
			childend = mChildren.end();
			for (child = mChildren.begin(); child != childend; ++child)
			{
				SceneNode* sceneChild = static_cast<SceneNode*>(child->second);
				sceneChild->_findVisibleObjects(
				    cam, queue, visibleBounds, includeChildren, displayNodes, onlyShadowCasters);
			}
		}

		if (displayNodes)
			queue->addRenderable(this);

		if (mShowBoundingBox || (mCreator && mCreator->getShowBoundingBoxes()))
			_addBoundingBoxToQueue(queue);
	}

	// Stores the transform for a key.
	void RbxSceneNode::setTransform(unsigned int key, const Matrix4& transform)
	{
		TransformMap::iterator i = transforms.find(key);
		if (i == transforms.end())
		{
			std::pair<TransformMap::iterator, bool> result;
			result = transforms.insert(std::make_pair(key, new Matrix4));
			i = result.first;
		}
		*i->second = transform;
	}

	// Returns a keyed transform, or the node's own cached one.
	const Matrix4& RbxSceneNode::getTransform(unsigned long key) const
	{
		if (key)
		{
			TransformMap::const_iterator i = transforms.find(key);
			if (i == transforms.end())
				throw std::runtime_error("Transform map error");
			return *i->second;
		}
		if (mCachedTransformOutOfDate)
		{
			mCachedTransform.makeTransform(_getDerivedPosition(), _getDerivedScale(), _getDerivedOrientation());
			mCachedTransformOutOfDate = false;
		}
		return mCachedTransform;
	}

	bool RbxSceneNode::hasTransform(unsigned long key) const
	{
		TransformMap::const_iterator i = transforms.find(key);
		return i != transforms.end();
	}

	void RbxSceneNode::initializeSpheres()
	{
		if (!spheres)
			spheres = new SphereMap;
	}

	// Stores the bounding sphere for a submesh.
	void RbxSceneNode::setSphere(SubMesh* key, const Sphere& sphere)
	{
		initializeSpheres();
		SphereMap::iterator i = spheres->find(key);
		if (i == spheres->end())
		{
			std::pair<SphereMap::iterator, bool> result;
			result = spheres->insert(std::make_pair(key, Sphere()));
			i = result.first;
		}
		i->second = sphere;
	}

	// Returns the stored sphere for a key or throws.
	const Sphere& RbxSceneNode::getSphere(const void* key) const
	{
		SphereMap::const_iterator i = spheres->find(key);
		if (i == spheres->end())
			throw std::runtime_error("bsphere map error");
		return i->second;
	}

	bool RbxSceneNode::hasSphere(const void* key) const
	{
		SphereMap::const_iterator i = spheres->find(key);
		return i != spheres->end();
	}

	// Frees the stored transforms.
	RbxSceneNode::~RbxSceneNode()
	{
		for (TransformMap::iterator i = transforms.begin(); i != transforms.end(); ++i)
			delete i->second;
		transforms.clear();
	}

	// Removes the sphere stored under the key, returning whether one existed.
	// INFERRED: name and pointer type; original 00682150 erases from the sphere map.
	bool eraseSphere(const void* key)
	{
		if (!RbxSceneNode::spheres)
			return false;
		RbxSceneNode::SphereMap::iterator i = RbxSceneNode::spheres->find(key);
		if (i != RbxSceneNode::spheres->end())
		{
			RbxSceneNode::spheres->erase(i);
			return true;
		}
		return false;
	}
}

namespace RBX
{
	GuiItem::GuiItem() : guiSize(0, 0)
	{
		setName("Unnamed GuiItem");
	}

	// Drops focus if the focused item is being removed.
	void GuiItem::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
	{
		if (instance.get() == focus.get())
			loseFocus();
		Instance::onDescendentRemoving(instance);
	}

	inline GuiItem* GuiItem::getFocus()
	{
		return focus.get();
	}

	// Changes the menu state and notifies only when it differs.
	void UnifiedWidget::setMenuState(MenuState state)
	{
		if (menuState != state)
		{
			menuState = state;
			onMenuStateChanged();
		}
	}

	// Handles mouse input over the title of an open menu, closing it back to hover on release.
	GuiResponse UnifiedWidget::processShown_InTitle(const GuiEvent& event)
	{
		loseFocus();

		if (menuState == SHOWN)
		{
			if (event.eventType == UIEvent::MOUSE_LEFT_BUTTON_UP)
				setMenuState(HOVER);
			return GuiResponse::used();
		}
		else
		{
			if (event.eventType == UIEvent::MOUSE_LEFT_BUTTON_UP)
				setMenuState(SHOWN);
			return GuiResponse::used();
		}
	}

	// Opens the menu on click while hovering and reacts to the mouse leaving.
	GuiResponse UnifiedWidget::processHover(const GuiEvent& event)
	{
		loseFocus();

		if (getMyRect().pointInRect(event.mousePosition))
		{
			switch (event.eventType)
			{
				case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
					setMenuState(SHOWN_APPEARING);
					return GuiResponse::used();
				case UIEvent::MOUSE_LEFT_BUTTON_UP:
					setMenuState(SHOWN);
					return GuiResponse::used();
			}

			return GuiResponse::used();
		}

		setMenuState(NOTHING);
		return GuiResponse::notUsed();
	}

	// Opens or highlights an idle widget when the mouse reaches it.
	GuiResponse UnifiedWidget::processNothing(const GuiEvent& event)
	{
		loseFocus();

		if (getMyRect().pointInRect(event.mousePosition))
		{
			switch (event.eventType)
			{
				case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
				case UIEvent::MOUSE_LEFT_BUTTON_UP:
					setMenuState(SHOWN_APPEARING);
					return GuiResponse::used();
				case UIEvent::MOUSE_MOVE:
					setMenuState(HOVER);
					return GuiResponse::used();
			}

			return GuiResponse::notUsed();
		}

		setMenuState(NOTHING);
		return GuiResponse::notUsed();
	}

	// Routes an event to the focused child first, otherwise to the other children.
	GuiResponse GuiItem::process(const GuiEvent& event)
	{
		if ((int)event.eventType >= 1 && event.eventType == UIEvent::MOUSE_IDLE)
			return GuiResponse::notUsed();
		if (focus)
		{
			if (focus->canLoseFocus())
			{
				GuiResponse result = processNonFocus(event);
				if (result.wasUsed())
					return result;
			}
			GuiResponse result = focus->process(event);
			if (result.wasUsed())
				return result;
			loseFocus();
		}
		return processNonFocus(event);
	}

	const G3D::Color4& GuiItem::disabledFill()
	{
		static G3D::Color4 c(0.7f, 0.7f, 0.7f, 0.5f);
		return c;
	}

	const G3D::Color4& GuiItem::translucentBackdrop()
	{
		static const G3D::Color4 c(0.6f, 0.6f, 0.6f, 0.6f);
		return c;
	}

	// Offers the event to unfocused children and moves focus to the one that uses it.
	GuiResponse GuiItem::processNonFocus(const GuiEvent& event)
	{
		for (size_t i = 0; i < numChildren(); ++i)
		{
			GuiItem* item = dynamic_cast<GuiItem*>(getChild(i));
			if (item && item != focus.get())
			{
				GuiResponse response = item->process(event);
				if (response.wasUsed())
				{
					loseFocus();
					focus = shared_from(item);
					focus->loseFocus();
					return response;
				}
			}
		}
		return GuiResponse::notUsed();
	}

	GuiItem* GuiItem::getGuiItem(int index)
	{
		return dynamic_cast<GuiItem*>(getChild(index));
	}

	const GuiItem* GuiItem::getGuiParent() const
	{
		return dynamic_cast<const GuiItem*>(getParent());
	}

	const G3D::Color4& GuiItem::menuEnabledFill()
	{
		static G3D::Color4 c(0.3f, 0.3f, 0.3f, 1.0f);
		return c;
	}

	const G3D::Color4& GuiItem::menuDisabledFill()
	{
		static G3D::Color4 c(0.6f, 0.6f, 0.6f, 1.0f);
		return c;
	}

	// Handles mouse input outside the title of an open menu, forwarding it to the menu items.
	GuiResponse UnifiedWidget::processShown_OutOfTitle(const GuiEvent& event)
	{
		UnifiedWidget* oldFocus = dynamic_cast<UnifiedWidget*>(getFocus());

		switch (event.eventType)
		{
			case UIEvent::MOUSE_LEFT_BUTTON_DOWN:
			case UIEvent::MOUSE_LEFT_BUTTON_UP:
			{
				GuiResponse response = GuiItem::process(event);
				if (response.wasNotUsed() || response.wasFinished())
				{
					if (response.wasFinished())
						loseFocus();
					setMenuState(NOTHING);
				}
				return response;
			}
			case UIEvent::MOUSE_MOVE:
			{
				MenuState oldFocusMenuState = oldFocus ? oldFocus->menuState : NOTHING;
				GuiItem::process(event);
				if (oldFocus)
				{
					UnifiedWidget* newFocus = dynamic_cast<UnifiedWidget*>(getFocus());
					if (newFocus && newFocus != oldFocus)
						newFocus->setMenuState(oldFocusMenuState);
				}
				return GuiResponse::used();
			}
		}

		return GuiResponse::notUsed();
	}

	// Picks in-title or out-of-title handling for an open menu from the mouse position.
	GuiResponse UnifiedWidget::processShown(const GuiEvent& event)
	{
		if (getMyRect().pointInRect(event.mousePosition))
			return processShown_InTitle(event);

		return processShown_OutOfTitle(event);
	}

	// Sets horizontal layout, clear backdrop and visible.
	void TopMenuBar::init()
	{
		layoutStyle = Layout::HORIZONTAL;
		backdropColor = G3D::Color4::clear();
		visible = true;
	}

	// Sums or maxes child sizes according to the layout direction.
	G3D::Vector2 TopMenuBar::getSize() const
	{
		G3D::Vector2 result(0.0f, 0.0f);
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
			if (item)
			{
				G3D::Vector2 size = item->getSize();
				switch (layoutStyle)
				{
					case Layout::HORIZONTAL:
						result.x += size.x;
						result.y = G3D::max(result.y, size.y);
						break;
					case Layout::VERTICAL:
						result.x = G3D::max(result.x, size.x);
						result.y += size.y;
						break;
				}
			}
		}
		return result;
	}

	// Returns where a child sits by stacking the sizes of the children before it.
	G3D::Vector2 TopMenuBar::getChildPosition(const GuiItem* child) const
	{
		G3D::Vector2 position = getPosition();
		G3D::Vector2 size = getSize();
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
			if (item)
			{
				G3D::Vector2 childSize = item->getSize();
				if (item == child)
				{
					int crossAxis = (layoutStyle + 1) % 2;
					position[crossAxis] += (size[crossAxis] - childSize[crossAxis]) * 0.5f;
					return position;
				}
				switch (layoutStyle)
				{
					case Layout::HORIZONTAL:
					case Layout::VERTICAL:
						position[layoutStyle] += item->getSize()[layoutStyle];
						break;
				}
			}
		}
		return position;
	}

	// Gives children the event and swallows mouse events over an opaque backdrop.
	GuiResponse TopMenuBar::process(const GuiEvent& event)
	{
		if (isVisible())
		{
			GuiResponse response = GuiItem::process(event);
			if (response.wasUsed())
				return response;
			if (backdropColor.a > 0.0f && event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN &&
			    event.eventType <= UIEvent::MOUSE_IDLE && getMyRect().pointInRect(event.mousePosition))
				return GuiResponse::used();
		}
		return GuiResponse::notUsed();
	}

	G3D::Vector2 GuiRoot::canvasSize;

	void GuiRoot::render2dItem(Adorn* adorn, GuiItem* item)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));
		item->render2d(adorn);
	}

	// Names the panel and copies layout, backdrop, alignment and offset settings.
	void RelativePanel::init(const Layout& layout)
	{
		setName("RelativePanel");
		layoutStyle = layout.layoutStyle;
		backdropColor = layout.backdropColor;
		xLocation = layout.xLocation;
		yLocation = layout.yLocation;
		offset = layout.offset;
	}

	// Positions the panel on the canvas by its alignment and inset offset.
	G3D::Vector2 RelativePanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		Rect me(getSize());
		canvas = canvas.inset(offset);
		return canvas.positionChild(me, xLocation, yLocation).low;
	}

	// Positions the panel at a percentage point of the canvas.
	G3D::Vector2 PercentPanel::getPosition() const
	{
		Rect canvas(GuiRoot::getCanvasSize());
		G3D::Vector2 pixelPosition = GuiRoot::toPixelSize(position);
		return canvas.positionPoint(pixelPosition, xLocation, yLocation);
	}

	int TextDisplay::getFontSize() const
	{
		return fontSize;
	}

	std::string TextDisplay::getLabel() const
	{
		return label;
	}

	void TextDisplay::render2d(Adorn* adorn)
	{
		label2d(adorn, getLabel(), fontColor, borderColor, align);
	}

	// Sets default size, font, colours and left alignment.
	void TextDisplay::init()
	{
		setGuiSize(G3D::Vector2(180.0f, 30.0f));
		fontSize = 18;
		fontColor = G3D::Color3::purple();
		borderColor = G3D::Color4::zero();
		align = Adorn::XALIGN_LEFT;
	}

	// Creates a named text label with default styling.
	TextDisplay::TextDisplay(const std::string& name, const std::string& text)
	{
		init();
		setName(name);
		label = text;
	}

	GuiRoot::GuiRoot() : GuiItem()
	{
		setName("GuiRoot");
	}

	// Converts percentage coordinates to pixels, keeping a 4:3 region of the canvas.
	G3D::Vector2 GuiRoot::toPixelSize(const G3D::Vector2& percent)
	{
		G3D::Vector2 pixelSize(0, 0);
		if (canvasSize.y > 0.75f * canvasSize.x)
			pixelSize = (0.01f * percent) * G3D::Vector2(canvasSize.x, 0.75f * canvasSize.x);
		else
			pixelSize = (0.01f * percent) * G3D::Vector2(1.33f * canvasSize.y, canvasSize.y);
		return pixelSize;
	}

	// Records the canvas size and draws every GUI child.
	void GuiRoot::render2d(Adorn* adorn)
	{
		setCanvasSize(G3D::Vector2(G3D::Vector2int16(adorn->getWidth(), adorn->getHeight())));

		for (unsigned int i = 0; i < numChildren(); ++i)
		{
			Instance* instance = getChild(i);
			GuiItem* item = dynamic_cast<GuiItem*>(instance);

			if (item != NULL)
				item->render2d(adorn);
		}
	}

	bool GuiRoot::askSetParent(const Instance*) const
	{
		return true;
	}

	int GuiRoot::normalizedFontSize(int fontSize)
	{
		static G3D::Vector2 percentSize(100.0f, 75.0f);
		return G3D::iRound(floorf(fontSize * toPixelSize(percentSize).x * 0.001f));
	}

	const G3D::Color4& GuiItem::menuSelect()
	{
		static G3D::Color4 c(0.7f, 0.7f, 0.7f, 1.0f);
		return c;
	}

	Rect GuiItem::getMyRect() const
	{
		G3D::Vector2 position = getPosition();
		return Rect(position, position + getSize());
	}

	// Draws a text label with fill and border colours, placed inside the item's rect by horizontal align.
	void GuiItem::label2d(Adorn* adorn, const std::string& label, const G3D::Color4& fill, const G3D::Color4& border,
	    Adorn::XAlign align) const
	{
		if (label.empty())
			return;

		Rect myRect = getMyRect();

		G3D::Vector2 size = myRect.size();
		G3D::Vector2 pos = myRect.center();

		switch (align)
		{
			case Adorn::XALIGN_LEFT:
			default:
				pos.x = myRect.low.x + size.x * 0.1f;
				break;

			case Adorn::XALIGN_RIGHT:
				pos.x = myRect.high.x - size.x * 0.1f;
				break;

			case Adorn::XALIGN_CENTER:
				break;
		}

		adorn->drawFont2D(
		    label, pos, getFontSize(), fill, border, align, Adorn::YALIGN_CENTER, Adorn::PROPORTIONAL_SPACING);
	}

	G3D::Vector2 UnifiedWidget::childOffset() const
	{
		return G3D::Vector2(0.0f, 28.0f);
	}

	// Draws the bar's backdrop, if it has one, then its GUI children, only while visible.
	void TopMenuBar::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			if (backdropColor != G3D::Color4::clear())
				adorn->rect2d(getMyRect2D(), backdropColor);

			for (size_t i = 0; i < numChildren(); i++)
			{
				GuiItem* current = dynamic_cast<GuiItem*>(getChild(i));
				if (current)
					current->render2d(adorn);
			}
		}
	}

	// Sets up a named menu bar with the given layout, giving it a grey backdrop if translucent.
	TopMenuBar::TopMenuBar(const std::string& name, Layout::Style style, bool translucent)
	{
		layoutStyle = Layout::HORIZONTAL;
		backdropColor = G3D::Color4::clear();
		visible = true;
		setName(name);
		layoutStyle = style;
		if (translucent)
		{
			backdropColor = translucentBackdrop();
		}
	}

	void UnifiedWidget::render2dMe(Adorn* adorn)
	{
		adorn->rect2d(getMyRect2D(), menuState != NOTHING ? menuSelect() : G3D::Color4(G3D::Color3::white()));
		adorn->outlineRect2d(getMyRect2D(), 1.0f, G3D::Color3::black());
		label2d(adorn, getName(), G3D::Color3::black(), G3D::Color4::clear(), Adorn::XALIGN_CENTER);
	}

	// Draws child items when the widget's state shows them.
	void UnifiedWidget::render2dChildren(Adorn* adorn)
	{
		if (showChildren())
		{
			for (size_t i = 0; i < numChildren(); ++i)
			{
				GuiItem* item = dynamic_cast<GuiItem*>(getChild(i));
				if (item)
					item->render2d(adorn);
			}
		}
	}

	void UnifiedWidget::render2d(Adorn* adorn)
	{
		if (isVisible())
		{
			render2dMe(adorn);
			render2dChildren(adorn);
		}
	}

	G3D::Vector2 UnifiedWidget::firstChildPosition() const
	{
		G3D::Vector2 position = getPosition();
		G3D::Vector2 size = getSize();
		position.x = (size.x + 4.0f) + position.x;
		int rowHeight = int(size.y) + 4;
		int maxRows = (int(GuiRoot::getCanvasSize().y) - 120) / rowHeight;
		int row = (int(position.y) - 20) / rowHeight;
		int half = int(numChildren()) / 2;
		maxRows -= half;
		row = std::max(half, row);
		row = std::min(maxRows, row);
		position.y = float((row - half) * rowHeight + 20);
		return position;
	}

	// firstChildPosition (slot 26), then childOffset (slot 27) per GuiItem child before `child`.
	G3D::Vector2 UnifiedWidget::getChildPosition(const GuiItem* child) const
	{
		G3D::Vector2 position = firstChildPosition();
		for (size_t i = 0; i < numChildren(); ++i)
		{
			const GuiItem* item = dynamic_cast<const GuiItem*>(getChild(i));
			if (item)
			{
				if (item == child)
					return position;
				position += childOffset();
			}
		}
		return position;
	}

	bool UnifiedWidget::canLoseFocus()
	{
		return true;
	}

	int UnifiedWidget::getFontSize() const
	{
		return 10;
	}

	void UnifiedWidget::onMenuStateChanged() {}

	void UnifiedWidget::onLoseFocus()
	{
		menuState = NOTHING;
	}

	void UnifiedWidget::init()
	{
		setGuiSize(G3D::Vector2(140.0f, 24.0f));
		menuState = NOTHING;
	}

	// Dispatches mouse events to the handler for the current menu state.
	GuiResponse UnifiedWidget::process(const GuiEvent& event)
	{
		if (isVisible() && event.eventType >= UIEvent::MOUSE_RIGHT_BUTTON_DOWN &&
		    event.eventType <= UIEvent::MOUSE_IDLE)
		{
			switch (menuState)
			{
				case NOTHING:
					return processNothing(event);
				case HOVER:
					return processHover(event);
				case SHOWN_APPEARING:
				case SHOWN:
					return processShown(event);
				default:
					return GuiResponse::notUsed();
			}
		}
		else
		{
			return GuiResponse::notUsed();
		}
	}

	extern ContentProvider* guiContentProvider;

	// Returns a texture proxy for the content id, or null without error if the content is not available.
	static G3D::ReferenceCountedPointer<TextureProxyBase> silentGetTextureProxyBase(Adorn* adorn, const ContentId& id)
	{
		if (guiContentProvider->hasContent(id))
			return Textures::getTextureProxy(adorn, id);
		else
			return NULL;
	}

	// Returns the image size, reading it from the normal texture the first time it is available.
	G3D::Vector2 GuiDrawImage::getImageSize() const
	{
		if (size.isZero() && normal.notNull())
		{
			G3D::Vector2 imageSize = normal->getSize();
			const_cast<GuiDrawImage*>(this)->size = imageSize;
		}

		return size;
	}

	void GuiDrawImage::setImageFromName(Adorn* adorn, const std::string& name)
	{
		ContentId id = ContentId::fromAssets("Textures\\" + name + ".png");
		setImage(adorn, id);
	}

	// Draws the given texture in the rect, falling back to the normal image with overlay colours.
	void GuiDrawImage::draw(Adorn* adorn, G3D::ReferenceCountedPointer<TextureProxyBase> texture, const Rect& rect,
	    const G3D::Color4& behind, const G3D::Color4& inFront)
	{
		G3D::Rect2D rect2D = rect.toRect2D();

		if (texture.notNull())
		{
			adorn->setTexture(0, texture);
			adorn->rect2d(rect2D, G3D::Color4(1.0f, 1.0f, 1.0f, 1.0f));
			adorn->setTexture(0, NULL);
		}
		else if (normal.notNull())
		{
			adorn->rect2d(rect2D, behind);
			draw(adorn, normal, rect, G3D::Color4::clear(), G3D::Color4::clear());
			adorn->rect2d(rect2D, inFront);
		}
	}

	// Picks the texture and tint that match the enabled flag and widget state, then draws it.
	void GuiDrawImage::render2d(Adorn* adorn, bool enabled, Rect& rect, Widget::WidgetState state)
	{
		if (!enabled)
		{
			draw(adorn, disable, rect, G3D::Color4::clear(), G3D::Color4(1.0f, 1.0f, 1.0f, 0.5f));
		}
		else if (state == Widget::NOTHING)
		{
			draw(adorn, normal, rect, G3D::Color4::clear(), G3D::Color4::clear());
		}
		else if (state != Widget::HOVER && state != Widget::DOWN_AWAY)
		{
			draw(adorn, down, rect, G3D::Color3::blue(), G3D::Color4::clear());
		}
		else
		{
			draw(adorn, hover, rect, G3D::Color3::yellow(), G3D::Color4::clear());
		}
	}

	// Switches to a new texture id and reloads all state images and the cached size.
	bool GuiDrawImage::setImage(Adorn* adorn, const TextureId& textureId)
	{
		if (textureId != currentTexture)
		{
			currentTexture = textureId;

			normal = NULL;
			hover = NULL;
			down = NULL;
			disable = NULL;

			size = G3D::Vector2(0.0f, 0.0f);

			normal = silentGetTextureProxyBase(adorn, currentTexture);

			if (normal.notNull())
			{
				std::string id = textureId.toString();
				std::string base = id.substr(0, id.size() - 4);

				hover = silentGetTextureProxyBase(adorn, ContentId(base + "_ovr.png"));
				down = silentGetTextureProxyBase(adorn, ContentId(base + "_dn.png"));
				disable = silentGetTextureProxyBase(adorn, ContentId(base + "_ds.png"));
			}
		}

		return normal.notNull();
	}
}

namespace RBX
{
	char sHumanoid[] = "Humanoid"; // 009537e8 (.data; doDeclare 0048a2c0, classDescriptor 005c0860)

	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint;     // 0097a4cc
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection;   // 0097a4e8
	extern Reflection::PropDescriptor<Humanoid, bool> propJump;                    // 0097a26c
	extern Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint;     // 0097a4b0
	extern Reflection::PropDescriptor<Humanoid, bool> propSit;                     // 0097a3ec
	extern Reflection::PropDescriptor<Humanoid, bool> propStrafe;                  // 0097a5c0
	extern Reflection::PropDescriptor<Humanoid, float> propHealth;
	extern Reflection::PropDescriptor<Humanoid, float> propMaxHealth;

	static Reflection::BoundFuncDesc<Humanoid, void(float), 1> func_TakeDamage(&Humanoid::takeDamage, "TakeDamage",
	    "amount",
	    Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a288

	Humanoid::Humanoid()
	    : health(100.0f),
	      maxHealth(100.0f),
	      walkMode(DIRECTION_MOVE),
	      walkTimer(0),
	      walkRotationalVelocity(0.0f),
	      jump(false),
	      imDead(false),
	      hadHeadJoint(false),
	      sit(false),
	      strafe(false),
	      world(NULL)
	{
		setName("Humanoid");
	}

	Humanoid::~Humanoid() {}

	bool Humanoid::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const ModelInstance*>(instance) != NULL;
	}

	// Returns the model that is the humanoid's parent, or null.
	ModelInstance* Humanoid::getCharacterFromHumanoid(Humanoid* humanoid)
	{
		if (humanoid)
		{
			if (ModelInstance* character = dynamic_cast<ModelInstance*>(humanoid->getParent()))
				return character;
		}

		return NULL;
	}

	PartInstance* Humanoid::getTorsoSlow() const
	{
		return dynamic_cast<PartInstance*>(getParent()->findFirstChildByName("Torso"));
	}

	// Returns the humanoid inside a model, or null if the object is not a character.
	Humanoid* Humanoid::modelIsCharacter(const Instance* testModel)
	{
		if (testModel)
		{
			if (const ModelInstance* model = dynamic_cast<const ModelInstance*>(testModel))
				return model->findModifierOfType<Humanoid>();
		}

		return NULL;
	}

	Humanoid* Humanoid::getLocalHumanoidFromContext(const Instance* context)
	{
		return modelIsCharacter(Network::Players::findLocalCharacter(context));
	}

	// Adds or removes the humanoid from the world kernel when it enters or leaves the workspace.
	void Humanoid::onAncestorChanged(const AncestorChanged& event)
	{
		Instance::onAncestorChanged(event);
		World* worldInWorkspace = Workspace::getWorldIfInWorkspace(this);
		if (worldInWorkspace != world)
		{
			if (world)
				world->getKernel().removeConnector2ndPass(this);
			world = worldInWorkspace;
			if (world)
			{
				currentState.reset(HUMAN::HumanoidState::createDefault(this));
				world->getKernel().insertConnector2ndPass(this);
				onLocalHumanoidEnteringWorkspace();
			}
		}
	}

	// Points a custom camera at the local player's humanoid when it enters the workspace.
	void Humanoid::onLocalHumanoidEnteringWorkspace()
	{
		Workspace* workspace = ServiceProvider::find<Workspace>(this);
		if (this == modelIsCharacter(Network::Players::findLocalCharacter(this)))
		{
			if (workspace->getCamera()->getCameraType() == Camera::CUSTOM_CAMERA &&
			    workspace->getCamera()->getCameraSubject() != this)
				workspace->getCamera()->setCameraSubject(this);
		}
	}

	// Draws the name and health overlay above every character except the local one.
	void Humanoid::render2d(Adorn* adorn)
	{
		if (this != modelIsCharacter(Network::Players::findLocalCharacter(this)))
		{
			Workspace* workspace = Workspace::findWorkspace(this);
			if (workspace)
				renderMultiplayer(adorn, workspace->getGCamera());
		}
	}

	G3D::CoordinateFrame Humanoid::getTopOfHead() const
	{
		return G3D::CoordinateFrame(G3D::Vector3(0.0f, 0.5f, 0.0f));
	}

	// Returns the fixed offset and orientation of a held tool relative to the right arm.
	G3D::CoordinateFrame Humanoid::getRightArmGrip() const
	{
		G3D::CoordinateFrame cframe;
		cframe.lookAt(G3D::Vector3(0.0f, -1.0f, 0.0f), G3D::Vector3(0.0f, 0.0f, -1.0f));
		cframe.translation = G3D::Vector3(0.0f, -1.0f, 0.0f);

		return cframe;
	}

	PartInstance* Humanoid::findRightArm() const
	{
		return static_cast<PartInstance*>(getParent() ? getParent()->findFirstChildByName("Right Arm") : NULL);
	}

	void Humanoid::renderWaypoint(Adorn* adorn, const G3D::Vector3& waypoint)
	{
		DrawAdorn::cylinder(adorn, G3D::CoordinateFrame(waypoint), 1, 0.2f, 1.0f, G3D::Color3::green());
	}

	void Humanoid::computeForce(const float dt, bool throttling)
	{
		if (world)
			currentState->onComputeForce(dt);
	}

	inline G3D::Vector3 Humanoid::getIntendedMovementVector()
	{
		return getIntendedMovementVector(false);
	}

	G3D::Vector3 Humanoid::updateWalkDirection()
	{
		return getIntendedMovementVector(true);
	}

	float Humanoid::getIntendedRotationAboutYAxis()
	{
		return currentState.get() ? currentState->getIntendedRotationAboutYAxis() : 0.0f;
	}

	// Resets state and moves the step listener from the old run service to the new one.
	void Humanoid::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
	{
		if (oldProvider)
		{
			currentState.reset();
			Listener<RunService, Stepped>* listener = this;
			if (RunService* runService = oldProvider->create<RunService>())
				runService->Notifier<RunService, Stepped>::removeListener(listener);
		}

		if (newProvider)
		{
			Listener<RunService, Stepped>* listener = this;
			if (RunService* runService = newProvider->create<RunService>())
				runService->Notifier<RunService, Stepped>::addListener(listener);
		}
	}

	// Clamps and stores health, firing Died the first time it reaches zero.
	void Humanoid::setHealth(float value)
	{
		float clamped = G3D::clamp(value, 0.0f, maxHealth);
		if (health != clamped)
		{
			health = clamped;
			raisePropertyChanged(propHealth);
			if (health == 0.0f && !imDead)
			{
				imDead = true;
				event_Died.fire(this);
			}
		}
	}

	// Sets maximum health and notifies if it changed.
	void Humanoid::setMaxHealth(float value)
	{
		if (maxHealth != value)
		{
			maxHealth = value;
			raisePropertyChanged(propMaxHealth);
		}
	}

	// Stores the walk direction flattened to the ground plane and normalised.
	void Humanoid::setWalkDirection(const G3D::Vector3& value)
	{
		if (walkDirection != value)
		{
			if (value == G3D::Vector3::zero())
			{
				walkDirection = value;
			}
			else
			{
				walkDirection = G3D::Vector3(value.x, 0.0f, value.z).direction();
				walkMode = DIRECTION_MOVE;
			}

			raisePropertyChanged(propWalkDirection);
		}
	}

	// Sets the walk target point and switches to point or click-to-move walking.
	void Humanoid::setWalkToPoint(const G3D::Vector3& value)
	{
		if (walkToPoint != value)
		{
			walkToPoint = value;
			raisePropertyChanged(propWalkToPoint);
		}

		walkMode = (walkMode == HAS_PART) ? CLICK_TO_MOVE : HAS_POINT;
		walkTimer = (walkMode == CLICK_TO_MOVE) ? 240 : 0;
	}

	// Sets whether the character strafes, notifying on change.
	void Humanoid::setStrafe(bool value)
	{
		if (strafe != value)
		{
			strafe = value;
			raisePropertyChanged(propStrafe);
		}
	}

	// Sets the jump request flag, notifying on change.
	void Humanoid::setJump(bool value)
	{
		if (jump != value)
		{
			jump = value;
			raisePropertyChanged(propJump);
		}
	}

	// Sets the sit flag, notifying on change.
	void Humanoid::setSit(bool value)
	{
		if (sit != value)
		{
			sit = value;
			raisePropertyChanged(propSit);
		}
	}

	inline RBX::Primitive* Humanoid::getTorsoPrimitive() const
	{
		PartInstance* part = getTorso();
		return part ? part->getPrimitive() : 0;
	}

	// Returns the direction the character wants to move from its walk direction or walk target.
	G3D::Vector3 Humanoid::getIntendedMovementVector(bool setWalkMode)
	{
		G3D::Vector3 result = G3D::Vector3::zero();

		if (walkMode == DIRECTION_MOVE)
		{
			result = walkDirection;
		}
		else if (walkMode == CLICK_TO_MOVE)
		{
			PartInstance* torso = getTorso();
			G3D::Vector3 worldPosition;

			if (torso && hasWalkToPoint(worldPosition))
			{
				G3D::Vector3 delta = worldPosition - torso->getCoordinateFrame().translation;
				worldPosition.x = delta.x;
				worldPosition.y = delta.y + 3.0f;
				worldPosition.z = delta.z;
				float distance = (worldPosition.z * worldPosition.z + worldPosition.x * worldPosition.x) +
				                 worldPosition.y * worldPosition.y;
				worldPosition.y = 0.0f; // 005d9a50 stores y = 0 before the single sqrtf compare
				if (sqrtf(distance) < 2.0f)
				{
					if (setWalkMode)
						walkMode = DIRECTION_MOVE;

					result = G3D::Vector3::zero();
				}
				else
				{
					result = worldPosition.unit();
				}
			}
		}

		return result;
	}

	PartInstance* Humanoid::getLocalHeadFromContext(const Instance* context)
	{
		return getHeadFromCharacter(Network::Players::findLocalCharacter(context));
	}

	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkToPoint("WalkToPoint", "Control",
	    &Humanoid::getWalkToPoint, &Humanoid::setWalkToPoint,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4cc
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propWalkDirection("WalkDirection", "Control",
	    &Humanoid::getWalkDirection, &Humanoid::setWalkDirection,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4e8
	Reflection::PropDescriptor<Humanoid, float> propWalkRotationalVelocity("WalkRotationalVelocity", "Control",
	    &Humanoid::getWalkRotationalVelocity, &Humanoid::setWalkRotationalVelocity,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a2d8
	Reflection::PropDescriptor<Humanoid, bool> propJump("Jump", "Control", &Humanoid::getJump, &Humanoid::setJump,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a26c
	Reflection::PropDescriptor<Humanoid, G3D::Vector3> propTargetPoint("TargetPoint", "Control",
	    &Humanoid::getTargetPoint, &Humanoid::setTargetPoint,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a4b0
	Reflection::PropDescriptor<Humanoid, bool> propSit(
	    "Sit", "Control", &Humanoid::getSit, &Humanoid::setSit, Reflection::PropertyDescriptor::STREAMING); // 0097a3ec
	Reflection::PropDescriptor<Humanoid, bool> propStrafe("Strafe", "Control", &Humanoid::getStrafe,
	    &Humanoid::setStrafe, Reflection::PropertyDescriptor::STREAMING); // 0097a5c0
	Reflection::PropDescriptor<Humanoid, float> propHealth("Health", "Game", &Humanoid::getHealth, &Humanoid::setHealth,
	    Reflection::PropertyDescriptor::STANDARD); // 0097a460
	Reflection::PropDescriptor<Humanoid, float> propMaxHealth("MaxHealth", "Game", &Humanoid::getMaxHealth,
	    &Humanoid::setMaxHealth, Reflection::PropertyDescriptor::STANDARD); // 0097a3d0

	Reflection::BoundFuncDesc<Humanoid, void(G3D::Vector3, boost::shared_ptr<Instance>), 2> func_MoveTo(
	    &Humanoid::moveTo2, "MoveTo", "location", "part",
	    Reflection::FunctionDescriptor::NeedTrustedCaller); // 0097a408

	Reflection::SignalDesc<Humanoid, void(void)> Humanoid::event_Died("Died");
	Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Running("Running", "speed");
	Reflection::SignalDesc<Humanoid, void(float)> Humanoid::event_Climbing("Climbing", "speed");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Jumping("Jumping", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_FreeFalling("FreeFalling", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_GettingUp("GettingUp", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Strafing("Strafing", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_FallingDown("FallingDown", "active");
	Reflection::SignalDesc<Humanoid, void(bool)> Humanoid::event_Seated("Seated", "active");

	// Projects the head position to screen and draws the name and health bar when near and visible.
	void Humanoid::renderMultiplayer(Adorn* adorn, const G3D::GCamera& camera)
	{
		PartInstance* head = getHead();
		if (head)
		{
			G3D::Vector3 headPosition = head->getCoordinateFrame().translation;
			headPosition.y += 1.5f;
			G3D::Vector3 screen = camera.project(headPosition, adorn->getViewport());
			float distance = (camera.getCoordinateFrame().translation - headPosition).magnitude();

			if (distance < 100.0f && head->getTransparencyXml() < 0.99f)
			{
				int fontSize = 8;
				if (distance < 20.0f)
					fontSize = 12;
				else if (distance < 50.0f)
					fontSize = 10;

				Teams* teams = ServiceProvider::find<Teams>(this);
				G3D::Color3 color = teams ? teams->getTeamColorForHumanoid(this) : G3D::Color3::white();

				adorn->drawFont2D(getParent()->getName(), screen.xy(), fontSize, G3D::Color4(color, 1.0f),
				    G3D::Color4(G3D::Color3::black(), 1.0f), Adorn::XALIGN_CENTER, Adorn::YALIGN_BOTTOM,
				    Adorn::PROPORTIONAL_SPACING);

				float width = (float)(fontSize * 4);
				G3D::Vector2 low(screen.x - 0.5f * width, screen.y);
				G3D::Vector2 high = low + G3D::Vector2(width, (float)(fontSize / 2));
				float healthX = low.x + relativeHealth() * width;

				Rect greenBarRect(low, G3D::Vector2(healthX, high.y));
				Rect redBarRect(G3D::Vector2(healthX, low.y), high);

				adorn->rect2d(greenBarRect.toRect2D(), Color::lightGreen());
				adorn->rect2d(redBarRect.toRect2D(), G3D::Color3::red());
			}
		}
	}

	namespace HUMAN
	{
		const int HumanoidState::transitionTable[][18] = {
		    {11, 13, 13, 13, 10, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 1, 13, 1},
		    {11, 13, 13, 13, 10, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 2},
		    {11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 3, 13, 13, 13, 3, 3, 13, 3},
		    {11, 13, 13, 13, 10, 13, 0, 13, 13, 13, 13, 5, 13, 13, 13, 13, 13, 4},
		    {11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 13, 6, 13, 13, 13, 13, 13, 5},
		    {11, 13, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 6, 13, 6},
		    {11, 2, 13, 13, 10, 13, 0, 13, 9, 13, 3, 13, 13, 13, 13, 7, 13, 7},
		    {11, 2, 8, 13, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 8},
		    {11, 2, 13, 6, 10, 13, 13, 13, 9, 13, 3, 13, 6, 13, 13, 13, 6, 9},
		    {11, 2, 13, 13, 10, 13, 0, 13, 13, 6, 9, 9, 13, 13, 13, 13, 13, 10},
		    {11, 2, 13, 13, 13, 6, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 11}};
	}

	// INFERRED: the gate expects a dynamic initialiser for this pointer.
	float (Humanoid::* const forceGetMaxHealth)() const = &Humanoid::getMaxHealth;

	void collectAllDescendantCharacterPrims(boost::shared_ptr<Instance> descendent, std::vector<Primitive*>& primitives)
	{
		if (PartInstance* part = dynamic_cast<PartInstance*>(descendent.get()))
			primitives.push_back(part->getPrimitive());
	}

	// Collects the physics primitives of every part in the character model.
	void Humanoid::getPrimitives(std::vector<Primitive*>& primitives)
	{
		if (this)
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(getParent()))
				model->visitDescendents(boost::bind(&collectAllDescendantCharacterPrims, _1, boost::ref(primitives)));
	}

	Reflection::RefPropDescriptor<Humanoid, PartInstance> propTorso(
	    "Torso", "Data", &Humanoid::getTorso, &Humanoid::setTorso, Reflection::PropertyDescriptor::UI); // 0097a538
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propLeftLeg("LeftLeg", "Data", &Humanoid::getLeftLeg,
	    &Humanoid::setLeftLeg, Reflection::PropertyDescriptor::UI); // 0097a3b0
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propRightLeg("RightLeg", "Data", &Humanoid::getRightLeg,
	    &Humanoid::setRightLeg, Reflection::PropertyDescriptor::UI); // 0097a5dc
	Reflection::RefPropDescriptor<Humanoid, PartInstance> propWalkToPart("WalkToPart", "Control",
	    &Humanoid::getWalkToPart, &Humanoid::setWalkToPart,
	    Reflection::PropertyDescriptor::STREAMING); // 0097a328

	// Returns the Head part, finding and caching it on first use.
	PartInstance* Humanoid::getHead() const
	{
		if (!head && getParent())
			head = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Head"));

		return head.get();
	}

	// Returns the Torso part, finding and caching it on first use.
	PartInstance* Humanoid::getTorso() const
	{
		if (!torso && getParent())
			torso = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Torso"));

		return torso.get();
	}

	// Returns the Left Leg part, finding and caching it on first use.
	PartInstance* Humanoid::getLeftLeg() const
	{
		if (!leftLeg && getParent())
			leftLeg = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Leg"));

		return leftLeg.get();
	}

	// Returns the Right Leg part, finding and caching it on first use.
	PartInstance* Humanoid::getRightLeg() const
	{
		if (!rightLeg && getParent())
			rightLeg = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Leg"));

		return rightLeg.get();
	}

	// Returns the Left Arm part, finding and caching it on first use.
	PartInstance* Humanoid::getLeftArm() const
	{
		if (!leftArm && getParent())
			leftArm = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Left Arm"));

		return leftArm.get();
	}

	// Returns the Right Arm part, finding and caching it on first use.
	PartInstance* Humanoid::getRightArm() const
	{
		if (!rightArm && getParent())
			rightArm = shared_from_dynamic_cast<PartInstance>(getParent()->findFirstChildByName("Right Arm"));

		return rightArm.get();
	}

	void Humanoid::takeDamage(float amount)
	{
		if (getTorso() && !ForceField::isProtected(getTorso()))
			setHealth(health - amount);
	}

	// Sets the part to walk toward and switches to part-following walk mode.
	void Humanoid::setWalkToPart(PartInstance* value)
	{
		if (walkToPart.get() != value)
		{
			walkToPart = shared_from(value);
			raisePropertyChanged(propWalkToPart);
		}

		walkMode = (walkMode == HAS_POINT) ? CLICK_TO_MOVE : HAS_PART;
		walkTimer = (walkMode == CLICK_TO_MOVE) ? 240 : 0;
	}

	// Sets the left leg part and notifies on change.
	void Humanoid::setLeftLeg(PartInstance* value)
	{
		if (leftLeg.get() != value)
		{
			leftLeg = shared_from(value);
			raisePropertyChanged(propLeftLeg);
		}
	}

	// Sets the right leg part and notifies on change.
	void Humanoid::setRightLeg(PartInstance* value)
	{
		if (rightLeg.get() != value)
		{
			rightLeg = shared_from(value);
			raisePropertyChanged(propRightLeg);
		}
	}

	// Sets the torso part and notifies on change.
	void Humanoid::setTorso(PartInstance* value)
	{
		if (torso.get() != value)
		{
			torso = shared_from(value);
			raisePropertyChanged(propTorso);
		}
	}

	ContactManager* Humanoid::getContactManager()
	{
		return world ? &world->getContactManager() : NULL;
	}

	// Script entry for MoveTo that requires the given instance to be a Part.
	void Humanoid::moveTo2(G3D::Vector3 worldPosition, boost::shared_ptr<Instance> part)
	{
		PartInstance* p = dynamic_cast<PartInstance*>(part.get());
		if (!p)
			throw std::runtime_error("Argument error: A Part is required");

		moveTo(worldPosition, p);
	}

	const G3D::CoordinateFrame Humanoid::getLocation() const
	{
		return getHead() ? getHead()->getCoordinateFrame() : G3D::CoordinateFrame();
	}

	// Walks to a world position, stored relative to a part so it follows that part.
	void Humanoid::moveTo(const G3D::Vector3& worldPosition, PartInstance* part)
	{
		if (part)
		{
			G3D::Vector3 local = part->getCoordinateFrame().pointToObjectSpace(worldPosition);

			walkToPoint = local + G3D::Vector3::unitX();
			walkToPart.reset();
			setWalkToPart(part);
			setWalkToPoint(local);
		}
	}

	// Updates the aim point, ignoring changes too small for its distance from the torso.
	void Humanoid::setTargetPoint(const G3D::Vector3& value)
	{
		float tolerance = 1.0f;
		if (getTorso())
		{
			float distance = Math::taxiCabMagnitude(getTorso()->getCoordinateFrame().translation - value);
			tolerance = std::max(2.0f, distance) * 0.01f;
		}

		if (Math::taxiCabMagnitude(value - targetPoint) > tolerance)
		{
			targetPoint = value;
			raisePropertyChanged(propTargetPoint);
		}
	}

	// Gives the walk target in world space if the target part is still in the workspace.
	bool Humanoid::hasWalkToPoint(G3D::Vector3& worldPosition) const
	{
		if (walkToPart && Workspace::findWorkspace(this) && Workspace::contextInWorkspace(walkToPart.get()))
		{
			worldPosition = walkToPart->getCoordinateFrame().pointToWorldSpace(walkToPoint);
			return true;
		}
		else
		{
			return false;
		}
	}

	PartInstance* Humanoid::getHeadFromCharacter(const ModelInstance* character)
	{
		return character ? dynamic_cast<PartInstance*>(character->findFirstChildByName("Head")) : NULL;
	}

	JointInstance* Humanoid::findRightShoulder() const
	{
		PartInstance* torso = getTorso();
		return torso ? rbx_static_cast<JointInstance*>(torso->findFirstChildByName("Right Shoulder")) : NULL;
	}

	// Creates a motor joint for animated limbs, otherwise a snap joint.
	boost::shared_ptr<JointInstance> newJoint(bool animated)
	{
		if (animated)
		{
			boost::shared_ptr<Motor> m = Creatable<Instance>::create<Motor>();
			m->setMaxVelocity(0.1f);
			return m;
		}
		else
		{
			boost::shared_ptr<Snap> s = Creatable<Instance>::create<Snap>();
			return s;
		}
	}

	// Joins the limbs and head to the torso.
	void Humanoid::buildJoints()
	{
		ModelInstance* character = getCharacterFromHumanoid(this);
		if (!character)
			return;

		PartInstance* head = getHead();
		PartInstance* torso = getTorso();
		PartInstance* rightArm = getRightArm();
		PartInstance* leftArm = getLeftArm();
		PartInstance* rightLeg = getRightLeg();
		PartInstance* leftLeg = getLeftLeg();

		if (!torso)
			return;

		boost::shared_ptr<JointInstance> rightShoulder = newJoint(true);
		boost::shared_ptr<JointInstance> leftShoulder = newJoint(true);
		boost::shared_ptr<JointInstance> rightHip = newJoint(true);
		boost::shared_ptr<JointInstance> leftHip = newJoint(true);
		boost::shared_ptr<JointInstance> neck = newJoint(false);

		rightShoulder->setName("Right Shoulder");
		leftShoulder->setName("Left Shoulder");
		rightHip->setName("Right Hip");
		leftHip->setName("Left Hip");
		neck->setName("Neck");

		rightShoulder->setPart0(torso);
		leftShoulder->setPart0(torso);
		rightHip->setPart0(torso);
		leftHip->setPart0(torso);
		neck->setPart0(torso);

		rightShoulder->setPart1(rightArm);
		leftShoulder->setPart1(leftArm);
		rightHip->setPart1(rightLeg);
		leftHip->setPart1(leftLeg);
		neck->setPart1(head);

		G3D::Matrix3 xPos = normalIdToMatrix3(NORM_X);
		G3D::Matrix3 xNeg = normalIdToMatrix3(NORM_X_NEG);
		G3D::Matrix3 yPos = normalIdToMatrix3(NORM_Y);

		G3D::CoordinateFrame rightShoulderP(xPos, G3D::Vector3(1.0f, 0.5f, 0.0f));
		G3D::CoordinateFrame leftShoulderP(xNeg, G3D::Vector3(-1.0f, 0.5f, 0.0f));
		G3D::CoordinateFrame rightHipP(xPos, G3D::Vector3(1.0f, -1.0f, 0.0f));
		G3D::CoordinateFrame leftHipP(xNeg, G3D::Vector3(-1.0f, -1.0f, 0.0f));
		G3D::CoordinateFrame neckP(yPos, G3D::Vector3(0.0f, 1.0f, 0.0f));

		G3D::CoordinateFrame rightArmP(xPos, G3D::Vector3(-0.5f, 0.5f, 0.0f));
		G3D::CoordinateFrame leftArmP(xNeg, G3D::Vector3(0.5f, 0.5f, 0.0f));
		G3D::CoordinateFrame rightLegP(xPos, G3D::Vector3(0.5f, 1.0f, 0.0f));
		G3D::CoordinateFrame leftLegP(xNeg, G3D::Vector3(-0.5f, 1.0f, 0.0f));
		G3D::CoordinateFrame headP(yPos, G3D::Vector3(0.0f, -0.5f, 0.0f));

		rightShoulder->setC0(rightShoulderP);
		leftShoulder->setC0(leftShoulderP);
		rightHip->setC0(rightHipP);
		leftHip->setC0(leftHipP);
		neck->setC0(neckP);

		rightShoulder->setC1(rightArmP);
		leftShoulder->setC1(leftArmP);
		rightHip->setC1(rightLegP);
		leftHip->setC1(leftLegP);
		neck->setC1(headP);

		rightShoulder->setParent(torso);
		leftShoulder->setParent(torso);
		rightHip->setParent(torso);
		leftHip->setParent(torso);
		neck->setParent(torso);
	}

	namespace HUMAN
	{
		Balancing::Balancing(Humanoid* humanoid, float kP, float kD) : HumanoidState(humanoid), kP(kP), kD(kD) {}

		const char sRunning[] = "Running";
		const char sLanded[] = "Landed";
		const char sClimbing[] = "Climbing";

		Running::Running(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.25f;
		}

		Landed::Landed(Humanoid* humanoid) : Base(humanoid)
		{
			value0c = 0.45f;
		}

		Climbing::Climbing(Humanoid* humanoid) : Base(humanoid) {}
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sRunning>::getName() const
	{
		return Name::declare<HUMAN::sRunning>();
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sLanded>::getName() const
	{
		return Name::declare<HUMAN::sLanded>();
	}

	template<>
	const Name& Named<HUMAN::RunningBase, HUMAN::sClimbing>::getName() const
	{
		return Name::declare<HUMAN::sClimbing>();
	}

	namespace HUMAN
	{
		// Updates running physics and fires Running with the speed when it settles.
		void Running::onStep(float dt, Controller* controller)
		{
			RunningBase::onStep(dt, controller);
			if (onFloorStep())
				value0c = 0.25f;
			if (speedSettled())
				Humanoid::event_Running.fire(getHumanoid(), desiredVelocity.length());
		}

		// Updates climbing physics and fires Climbing with the speed when it settles.
		void Climbing::onStep(float dt, Controller* controller)
		{
			RunningBase::onStep(dt, controller);
			if (speedSettled())
				Humanoid::event_Climbing.fire(getHumanoid(), desiredVelocity.length());
		}
	}

	// 0045c600 (INFERRED name)
	void setCharacterRenderImportance(Instance* instance);

	// Draws the click-to-move destination marker for the local player's humanoid.
	void Humanoid::render3dAdorn(Adorn* adorn)
	{
		if (walkMode == CLICK_TO_MOVE)
		{
			const Instance* localCharacter = Network::Players::findLocalCharacter(this);
			const ModelInstance* model = localCharacter ? dynamic_cast<const ModelInstance*>(localCharacter) : NULL;
			Humanoid* localHumanoid = model ? model->findModifierOfType<Humanoid>() : NULL;

			if (this == localHumanoid && Workspace::findWorkspace(this))
			{
				G3D::Vector3 worldPosition;
				if (hasWalkToPoint(worldPosition))
				{
					PartInstance* head = getHead();
					if (head && head->getAlphaModifier() != 0.0f)
						renderWaypoint(adorn, worldPosition);
				}

				if (ModelInstance* character = getCharacterFromHumanoid(this))
					character->for_eachChild(&setCharacterRenderImportance);
			}
		}

		if (currentState.get())
			currentState->render3dAdorn(adorn);
	}

	// Returns the root body of the torso for index zero, otherwise null.
	Body* Humanoid::getBody(int i)
	{
		if (i == 0)
		{
			PartInstance* part = getTorso();
			Body* body = part ? part->getPrimitive()->getBody() : NULL;
			if (body)
				return (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10));
		}

		return NULL;
	}

	Primitive* Humanoid::getLeftLegPrimitive() const
	{
		PartInstance* part = getLeftLeg();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getRightLegPrimitive() const
	{
		PartInstance* part = getRightLeg();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getHeadPrimitive() const
	{
		PartInstance* part = getHead();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getLeftArmPrimitive() const
	{
		PartInstance* part = getLeftArm();
		return part ? part->getPrimitive() : NULL;
	}

	Primitive* Humanoid::getRightArmPrimitive() const
	{
		PartInstance* part = getRightArm();
		return part ? part->getPrimitive() : NULL;
	}

	Body* Humanoid::getTorsoBody()
	{
		PartInstance* part = getTorso();
		return part ? part->getPrimitive()->getBody() : NULL;
	}

	Body* Humanoid::getRootBody()
	{
		Body* body = getTorsoBody();
		return body ? (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10)) : NULL;
	}

	// Returns the compass heading the torso faces, or zero without a torso.
	float Humanoid::getTorsoHeading() const
	{
		if (Primitive* primitive = getTorsoPrimitive())
		{
			return Math::getHeading(primitive->getCoordinateFrame().lookVector());
		}
		else
		{
			return 0.0f;
		}
	}

	// Kills the humanoid if the head is no longer jointed to the torso.
	void Humanoid::checkForJointDeath()
	{
		if (Primitive* headPrimitive = getHeadPrimitive())
		{
			if (Primitive* torsoPrimitive = getTorsoPrimitive())
			{
				for (Joint* current = headPrimitive->getFirstJoint(); current != NULL;
				    current = headPrimitive->getNextJoint(current))
				{
					if (current->otherPrimitive(headPrimitive) == torsoPrimitive)
					{
						hadHeadJoint = true;
						return;
					}
				}
			}
		}

		if (hadHeadJoint)
		{
			setHealth(0.0f);
		}
	}

	// Per step: advances the state machine, checks joint death and runs down the walk timer.
	void Humanoid::onEvent(const RunService* source, Stepped event)
	{
		if (world)
		{
			if (ModelInstance* character = dynamic_cast<ModelInstance*>(getParent()))
				HUMAN::HumanoidState::stepState(currentState, event.step, character->getTopPVController());

			if (getTorsoPrimitive())
				getTorsoPrimitive()->setCanCollide(false);

			checkForJointDeath();

			if (walkTimer > 0)
			{
				if (--walkTimer == 0)
					walkMode = DIRECTION_MOVE;
			}
		}
	}

	// Fades the character's parts, except tools, as the camera gets close.
	void Humanoid::tellCameraNear(float distance)
	{
		std::vector<Primitive*> primitives;
		getPrimitives(primitives);

		float alphaModifier = 1.0f;
		if (distance < 3.0f)
		{
			alphaModifier = 0.0f;
		}
		else if (distance < 6.0f)
		{
			alphaModifier = 0.5f;
		}

		for (size_t i = 0; i < primitives.size(); i++)
		{
			PartInstance* part = PartInstance::fromPrimitive(primitives[i]);

			if (!dynamic_cast<Tool*>(part->getParent()))
				part->setAlphaModifier(alphaModifier);
		}
	}

	// Adds the character's parts and selected parts to a hit-test ignore list.
	void Humanoid::getIgnorePrims(std::vector<const Primitive*>& ignore)
	{
		getPrimitives((std::vector<Primitive*>&)ignore);

		if (FilteredSelection<PartInstance>* selection =
		        ServiceProvider::create<FilteredSelection<PartInstance> >(this))
		{
			const std::vector<PartInstance*>& parts = selection->items();
			for (std::vector<PartInstance*>::const_iterator it = parts.begin(); it != parts.end(); ++it)
				ignore.push_back((*it)->getPrimitive());
		}
	}

	// Turns the character toward the camera heading by setting its rotational walk velocity.
	void Humanoid::cameraSetWalkOrientation(float rad, bool noAdjust)
	{
		if (noAdjust)
		{
			setWalkRotationalVelocity(0.0f);
		}
		else
		{
			PartInstance* torso = getTorso();
			Body* body = (torso) ? torso->getPrimitive()->getBody() : NULL;

			if (body)
			{
				if (Body* root = (*reinterpret_cast<Body* const*>(reinterpret_cast<const char*>(body) + 0x10)))
				{
					G3D::Vector3 look =
						(root->getPV(), *reinterpret_cast<const PV*>(reinterpret_cast<const char*>(root) + 0x94))
							.position.lookVector();
					look.y = 0.0f;

					look.unitize();

					float lookAng = Math::radWrap(Math::angleToE0(G3D::Vector2(look.z, look.x)));
					float value = Math::radWrap(Math::radWrap(rad) - lookAng);

					if (fabs(value) < 0.1f)
						value = 0.0f;

					setWalkRotationalVelocity(value);
				}
			}
		}
	}
}
