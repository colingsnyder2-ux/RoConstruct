// =============================================================================
// AggregatingSceneManager.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/AggregatingSceneManager.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "RenderLib/SceneManager2008.h"
#include "RenderLib/Material2008.h"
#include <G3D/System.h>
#include <algorithm>
namespace RBX { namespace RenderBase {
unsigned int AggregatingSceneManager::aggregationSize = 40;
void AggregatingSceneManager::prerender(double optimizationTime)
{
	const double timeUp = G3D::System::getTick() + 1000.0 * optimizationTime;

	{
		std::set<G3D::WeakReferenceCountedPointer<Chunk> >::iterator iter = invalidSleepingModels.begin();
		std::set<G3D::WeakReferenceCountedPointer<Chunk> >::iterator end = invalidSleepingModels.end();
		while (iter != end) {
			G3D::ReferenceCountedPointer<Chunk> chunk = iter->createStrongPtr();
			if (chunk.notNull()) {
				chunk->getMesh();
				chunk->getMaterial();

				G3D::ReferenceCountedPointer<AggregateChunk> aggr = chunk->aggregate.createStrongPtr();
				if (aggr.notNull()) {
					deconstructAggregate(aggr);
				}
				else {
					dequeueSleepingChunk(chunk);
					queueSleepingChunk(chunk);
				}
			}
			++iter;
		}

		invalidSleepingModels.clear();
		invalidMovingModels.clear();

		if (aggregationSize > 1) {
			std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator iter = buckets.begin();
			std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator end = buckets.end();
			while (timeUp > G3D::System::getTick() && iter != end) {
				iter->second->optimize(*this, optimizationTime);
				++iter;
			}
		}
	}
}

} }

// ---- merged from AggregatingSceneManager.cpp ----
namespace RBX
{
	namespace RenderBase
	{
		bool AggregatingSceneManager::BucketKey::operator<(const BucketKey& that) const
		{
			if (this->material < that.material)
				return true;
			if (this->material > that.material)
				return false;

			if (this->castsShadows < that.castsShadows)
				return true;
			if (this->castsShadows > that.castsShadows)
				return false;

			if (this->polygonOffset < that.polygonOffset)
				return true;
			if (this->polygonOffset > that.polygonOffset)
				return false;

			if (this->cullable < that.cullable)
				return true;

			return false;
		}

		void AggregatingSceneManager::queueSleepingChunk(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			G3D::ReferenceCountedPointer<Bucket> queue;

			{
				BucketKey key(chunk);

				std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator iter = buckets.find(key);

				if (iter == buckets.end())
				{
					queue = new Bucket;
					buckets[key] = queue;
				}
				else
				{
					queue = iter->second;
				}
			}

			queue->addToQueue(chunk);
		}

		void AggregatingSceneManager::dequeueSleepingChunk(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator iter = buckets.begin();
			std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator end = buckets.end();

			while (iter != end)
			{
				if (iter->second->dequeueSleepingChunk(chunk))
					break;
				++iter;
			}
		}

		bool AggregatingSceneManager::Bucket::dequeueSleepingChunk(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			std::vector<G3D::ReferenceCountedPointer<Chunk> >::iterator found = std::find(queue.begin(), queue.end(), chunk);

			if (found != queue.end())
			{
				queue.erase(found);
				return true;
			}
			else
			{
				return false;
			}
		}

		void AggregatingSceneManager::deconstructAggregate(G3D::ReferenceCountedPointer<AggregateChunk> aggregate)
		{
			std::vector<G3D::ReferenceCountedPointer<Chunk> >::iterator iter = aggregate->components.begin();
			std::vector<G3D::ReferenceCountedPointer<Chunk> >::iterator end = aggregate->components.end();

			while (iter != end)
			{
				const G3D::ReferenceCountedPointer<Chunk>& chunk = *iter;
				chunk->aggregate = NULL;
				RenderStats::aggregatedChunkCount--;
				addToScene(chunk);
				setSleeping(chunk, true);
				++iter;
			}

			removeFromScene(aggregate);
			aggregate->components.clear();
		}

		void AggregatingSceneManager::Bucket::clear()
		{
			queue.clear();
		}
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>,std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>,std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>,std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>,std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >,0> >;
template class std::_Vector_const_iterator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>,std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
template class std::_Vector_iterator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>,std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
template class std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> >;
template class std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >;
template class std::vector<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>,std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
