// Chunk.cpp
// Base renderable chunk: tracks its Ogre sub-entity and a global chunk count.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/SceneManager2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "RenderLib/RenderScene2008.h"

namespace RBX
{
	namespace RenderBase
	{
		// Removes the chunk's sub-entity from its entity.
		inline void Chunk::releaseEntity()
		{
			if (subEntity)
				entity->removeSubEntity(subEntity);
			subEntity = NULL;
			entity = NULL;
		}

		// Initialises an empty chunk and counts it.
		Chunk::Chunk(float polygonOffset) : sortValue(0.0f), polygonOffset(polygonOffset), radius(G3D::inf())
		{
			RenderStats::chunkCount++;
			subEntity = NULL;
			entity = NULL;
		}

		// Removes the sub-entity and uncounts the chunk.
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

		inline SceneManager::SceneManager(RenderSceneBase* renderScene) : renderScene(renderScene) {}

		SceneManager::~SceneManager() {}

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

		inline SimpleSceneManager::SimpleSceneManager(RenderSceneBase* renderScene) : SceneManager(renderScene) {}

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

		void SimpleSceneManager::setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping) {}

		void SimpleSceneManager::prerender(double time) {}

		bool AggregateChunk::randomColors = false;
	}
}
