// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/SceneManager2008.h"
#include "RenderLib/Material2008.h"
#include "RenderLib/Clusterer2008.h"
#include "RenderLib/AggregateChunk2008.h"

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

namespace RBX
{
	namespace RenderBase
	{
		void AggregatingSceneManager::Bucket::optimize(AggregatingSceneManager& sceneManager, double maxTime)
		{
			if (queue.size() * 4 < aggregationSize)
			{
				return;
			}

			unsigned int clusterCount = std::max(1U, queue.size() / aggregationSize);
			Clusterer clusterer(clusterCount);

			clusterer.addSamples(queue.begin(), queue.end());
			queue.clear();

			Clusterer::Clusters* clusters = clusterer.go(5);

			Clusterer::Clusters::iterator iter = clusters->begin();
			Clusterer::Clusters::iterator end = clusters->end();
			for (; iter != end; ++iter)
			{
				Clusterer::Samples::iterator iter2 = iter->samples.begin();
				Clusterer::Samples::iterator end2 = iter->samples.end();

				if (end2 - iter2 >= 4)
				{
					G3D::ReferenceCountedPointer<AggregateChunk> aggregateChunk;

					for (; iter2 != end2; ++iter2)
					{
						G3D::ReferenceCountedPointer<Chunk> chunkToAggregate = *iter2;
						if (aggregateChunk.isNull())
						{
							aggregateChunk = new AggregateChunk(chunkToAggregate);
						}

						aggregateChunk->components.push_back(chunkToAggregate);
						chunkToAggregate->aggregate = aggregateChunk;
						RenderStats::aggregatedChunkCount++;
						sceneManager.removeFromScene(chunkToAggregate);
					}

					if (aggregateChunk.notNull())
					{
						aggregateChunk->makeMesh();
						sceneManager.addToScene(aggregateChunk);
					}
				}
			}
		}

	}
}

namespace RBX
{
	namespace RenderBase
	{
		AggregatingSceneManager::AggregatingSceneManager(RenderSceneBase* renderScene) : SceneManager(renderScene) {}

		AggregatingSceneManager::~AggregatingSceneManager() {}

		AggregatingSceneManager::BucketKey::BucketKey(const G3D::ReferenceCountedPointer<Chunk>& that)
		    : castsShadows(that->castsShadows()),
		      cullable(that->cullable()),
		      polygonOffset(that->polygonOffset),
		      material(that->getMaterial())
		{
		}

		AggregatingSceneManager::Bucket::Bucket() {}

		void AggregatingSceneManager::addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			addToScene(chunk);
		}

		void AggregatingSceneManager::invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping)
		{
			if (isSleeping)
			{
				invalidSleepingModels.insert(chunk);
				do
				{
				} while (0);
				do
				{
				} while (0);
			}
			else
			{
				invalidMovingModels.insert(chunk);
				do
				{
				} while (0);
				do
				{
				} while (0);
			}
		}

		void AggregatingSceneManager::removeModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			invalidSleepingModels.erase(chunk);
			invalidMovingModels.erase(chunk);

			G3D::ReferenceCountedPointer<AggregateChunk> aggregate = chunk->aggregate.createStrongPtr();
			if (aggregate.notNull())
			{
				deconstructAggregate(aggregate);
				removeFromScene(chunk);
			}
			else
				removeFromScene(chunk);

			dequeueSleepingChunk(chunk);
		}

		void AggregatingSceneManager::clear()
		{
			invalidSleepingModels.clear();
			invalidMovingModels.clear();

			std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator iter = buckets.begin();
			std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator end = buckets.end();

			while (iter != end)
			{
				iter->second->clear();
				++iter;
			}

			clearScene();
		}

		void AggregatingSceneManager::setSleeping(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool sleeping)
		{
			if (sleeping)
			{
				if (invalidMovingModels.erase(chunk) == 1)
					invalidSleepingModels.insert(chunk);

				queueSleepingChunk(chunk);
			}
			else
			{
				if (invalidSleepingModels.erase(chunk) == 1)
					invalidMovingModels.insert(chunk);

				G3D::ReferenceCountedPointer<AggregateChunk> aggregate = chunk->aggregate.createStrongPtr();
				if (aggregate.notNull())
					deconstructAggregate(aggregate);

				dequeueSleepingChunk(chunk);
			}
		}
	}
}

template class std::_Container_base_aux_alloc_real<
    std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > > >;
template class std::_Tree<std::_Tset_traits<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>,
    std::less<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >,
    std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >, 0> >;
template class std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey,
    G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>,
    std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>,
    std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const,
        G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >,
    0> >::_Node*>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>,
    std::less<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >,
    std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >, 0> >::_Node*>;

namespace RBX
{
	namespace RenderBase
	{
		AggregateChunk::AggregateChunk(const G3D::ReferenceCountedPointer<Chunk>& firstChunk)
		    : Chunk(firstChunk->polygonOffset),
		      _castsShadows(firstChunk->castsShadows()),
		      _cullable(firstChunk->cullable())
		{
			if (!randomColors)
				material = firstChunk->getMaterial();

			RenderStats::aggregateChunkCount++;
			RenderStats::chunkCount--;

			if (randomColors)
			{
				material = createMaterial();
				material->appendLevel(
				    NULL, (G3D::Color3::wheelRandom() + G3D::Color3::white()) / 2.0f, 0.0f, 50.0f, 0.0f, 0.0f);
			}
		}

		AggregateChunk::~AggregateChunk()
		{
			RenderStats::chunkCount++;
			RenderStats::aggregateChunkCount--;
			RenderStats::aggregatedChunkCount -= components.size();
		}

		bool AggregateChunk::cachesShadows() const
		{
			return true;
		}

		bool AggregateChunk::castsShadows() const
		{
			return _castsShadows;
		}

		bool AggregateChunk::cullable() const
		{
			return _cullable;
		}

		G3D::ReferenceCountedPointer<MaterialBase> AggregateChunk::getMaterial()
		{
			return material;
		}

		G3D::ReferenceCountedPointer<Mesh> AggregateChunk::getMesh()
		{
			return mesh;
		}

		const G3D::CoordinateFrame& AggregateChunk::cframe()
		{
			return _cframe;
		}

		void AggregateChunk::makeMesh()
		{
			mesh = Mesh::aggregate(components, _cframe, radius);
		}

		void AggregateChunk::renderShadows(
		    G3D::RenderDevice* rd, const G3D::GLight& light, bool caps, float shadowVertexDistance)
		{
			do
			{
			} while (0);
			if (light != shadowSource)
			{
				shadowSource = light;
				shadowIndexArray.clear();
				shadowIndexArray16.clear();
				if (material->veryTransparent())
					return;

				static G3D::Array<G3D::Vector3> shadowVertex;
				shadowVertex.clear();
				shadowVertex.push_back(-light.position.xyz().direction() * shadowVertexDistance);
				do
				{
				} while (0);
				G3D::Vector3 worldLight = light.position.xyz().direction();
				mesh->computeDirectionalShadowVolume(cframe(), worldLight, shadowIndexArray, shadowVertex, caps);
				if (shadowVertex.size() < 65536)
				{
					int size = shadowIndexArray.size();
					shadowIndexArray16.resize(size);
					for (int i = 0; i < size; ++i)
						shadowIndexArray16[i] = shadowIndexArray[i];
					shadowIndexArray.clear();
				}
				G3D::ReferenceCountedPointer<G3D::VARArea> area =
				    G3D::VARArea::create(shadowVertex.size() * 12, G3D::VARArea::WRITE_EVERY_FEW_FRAMES);
				shadowVAR = G3D::VAR(shadowVertex, area);
			}
			if (shadowIndexArray.size() > 0)
			{
				rd->beginIndexedPrimitives();
				rd->setVertexArray(shadowVAR);
				rd->sendIndices(G3D::RenderDevice::TRIANGLES, shadowIndexArray);
				rd->endIndexedPrimitives();
			}
			else if (shadowIndexArray16.size() > 0)
			{
				rd->beginIndexedPrimitives();
				rd->setVertexArray(shadowVAR);
				rd->sendIndices(G3D::RenderDevice::TRIANGLES, shadowIndexArray16);
				rd->endIndexedPrimitives();
			}
		}
	}
}
