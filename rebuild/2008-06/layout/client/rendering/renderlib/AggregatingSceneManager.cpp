// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/SceneManager2008.h"
#include "RenderLib/Material2008.h"
#include <G3D/System.h>
#include <algorithm>
#include <G3D/g3dmath.h>

namespace RBX
{
	namespace RenderBase
	{
		unsigned int AggregatingSceneManager::aggregationSize = 40;

		void AggregatingSceneManager::prerender(double optimizationTime)
		{
			const double timeUp = G3D::System::getTick() + 1000.0 * optimizationTime;

			{
				std::set<G3D::WeakReferenceCountedPointer<Chunk> >::iterator iter = invalidSleepingModels.begin();
				std::set<G3D::WeakReferenceCountedPointer<Chunk> >::iterator end = invalidSleepingModels.end();
				while (iter != end)
				{
					G3D::ReferenceCountedPointer<Chunk> chunk = iter->createStrongPtr();
					if (chunk.notNull())
					{
						chunk->getMesh();
						chunk->getMaterial();

						G3D::ReferenceCountedPointer<AggregateChunk> aggr = chunk->aggregate.createStrongPtr();
						if (aggr.notNull())
						{
							deconstructAggregate(aggr);
						}
						else
						{
							dequeueSleepingChunk(chunk);
							queueSleepingChunk(chunk);
						}
					}
					++iter;
				}

				invalidSleepingModels.clear();
				invalidMovingModels.clear();

				if (aggregationSize > 1)
				{
					std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator iter = buckets.begin();
					std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator end = buckets.end();
					while (timeUp > G3D::System::getTick() && iter != end)
					{
						iter->second->optimize(*this, optimizationTime);
						++iter;
					}
				}
			}
		}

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
			std::vector<G3D::ReferenceCountedPointer<Chunk> >::iterator found =
			    std::find(queue.begin(), queue.end(), chunk);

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

template class std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>,
    std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>,
    std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >,
    0>;
template class std::_Tree<std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>,
    std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>,
    std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >,
    0> >;
template class std::_Vector_const_iterator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>,
    std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
template class std::_Vector_iterator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>,
    std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
template class std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> >;
template class std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const,
    G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >;
template class std::vector<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>,
    std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;

namespace RBX
{
	namespace RenderBase
	{
		static bool isFinite(const G3D::Matrix3& m)
		{
			for (int i = 0; i < 3; ++i)
			{
				for (int j = 0; j < 3; ++j)
				{
					if (!G3D::isFinite(m[i][j]))
					{
						return false;
					}
				}
			}

			return true;
		}

		static bool isReasonable(const G3D::Vector3& v)
		{
			if (!v.isFinite())
			{
				return false;
			}

			for (int i = 0; i < 3; ++i)
			{
				if (G3D::abs(v[i]) > 1e10)
				{
					return false;
				}
			}

			return true;
		}

		static bool isReasonable(const G3D::CoordinateFrame& cframe)
		{
			return isReasonable(cframe.translation) && isFinite(cframe.rotation);
		}

	}
}
