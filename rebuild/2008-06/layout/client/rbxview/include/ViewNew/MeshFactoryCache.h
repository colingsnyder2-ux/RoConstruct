// MeshFactoryCache.h
// Shared declarations of MeshFactoryCache.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
// INFERRED: private factory/cache names remain descriptive; identities use original constructor/RTTI/relocation anchors.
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
