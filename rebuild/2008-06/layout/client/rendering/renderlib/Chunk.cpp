// =============================================================================
// Chunk.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Chunk.cpp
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

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "RenderLib/SceneManager2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "RenderLib/RenderScene2008.h"

namespace RBX
{
	namespace RenderBase
	{
		inline void Chunk::releaseEntity()
		{
			if (subEntity)
				entity->removeSubEntity(subEntity);
			subEntity = NULL;
			entity = NULL;
		}

		Chunk::Chunk(float polygonOffset)
			: sortValue(0.0f),
			polygonOffset(polygonOffset),
			radius(G3D::inf())
		{
			RenderStats::chunkCount++;
			subEntity = NULL;
			entity = NULL;
		}

		Chunk::~Chunk()
		{
			RenderStats::chunkCount--;
			if (subEntity)
				entity->removeSubEntity(subEntity);
		}

		inline void Chunk::setSortValue(float value)
		{
			sortValue = value;
		}

		inline float Chunk::getSortValue() const
		{
			return sortValue;
		}

#ifndef NATIVE_SCENE_MANAGER_EXTERNAL_CONSTRUCTORS
		inline SceneManager::SceneManager(RenderSceneBase* renderScene)
			: renderScene(renderScene)
		{
		}
#endif

		SceneManager::~SceneManager()
		{
		}

		void SceneManager::clearScene()
		{
			renderScene->chunkArray.clear();
		}

		void SceneManager::addToScene(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			renderScene->chunkArray.push_back(chunk);
		}

		void SceneManager::removeFromScene(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			renderScene->chunkArray.fastRemove(renderScene->chunkArray.findIndex(chunk));
		}

#ifndef NATIVE_SCENE_MANAGER_EXTERNAL_CONSTRUCTORS
		inline SimpleSceneManager::SimpleSceneManager(RenderSceneBase* renderScene)
			: SceneManager(renderScene)
		{
		}
#endif

		void SimpleSceneManager::invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping)
		{
			chunk->releaseEntity();
		}

		void SimpleSceneManager::addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			addToScene(chunk);
		}

		void SimpleSceneManager::removeModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			removeFromScene(chunk);
		}

		void SimpleSceneManager::clear()
		{
			clearScene();
		}

		void SimpleSceneManager::setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping)
		{
		}

		void SimpleSceneManager::prerender(double time)
		{
		}
	}
}

// ---- merged from Chunk_get.cpp ----
struct Chunk;

struct ChunkVTable {
	void *unused[10];
	void (__thiscall *initialize)(Chunk *);
};

struct StrongPointer {
	void *value;
	void assign(void *);
};

struct Chunk {
	ChunkVTable *vtable;
	unsigned char padding[200];
	void *cached;
	StrongPointer get();
};

StrongPointer Chunk::get()
{
	volatile int temporary = 0;
	if (cached == 0)
		vtable->initialize(this);

	StrongPointer result;
	result.value = 0;
	result.assign(cached);
	return result;
}
