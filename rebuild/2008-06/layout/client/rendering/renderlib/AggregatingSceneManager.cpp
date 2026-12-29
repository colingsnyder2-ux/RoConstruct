// AggregatingSceneManager.cpp
// Aggregating scene manager, spatial clusterer, and render bucket management.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/SceneManager.h"
#include "RenderLib/Material.h"
#include "RenderLib/AggregateChunk.h"

#include <G3D/Vector3.h>
#include <vector>

namespace RBX {
namespace RenderBase {
class Clusterer
{
public:
	typedef Chunk Sample;
	typedef std::vector<Sample*> Samples;

	class Cluster
	{
	public:
		G3D::Vector3 centroid;
		Samples samples;
		unsigned int visitIndex;

		void computeCentroid();

		float getDistanceFromCentroid(Sample* sample)
		{
			G3D::Vector3 distance = sample->cframe().translation - centroid;
			return distance.length();
		}
	};

	typedef std::vector<Cluster> Clusters;

private:
	unsigned int sampleSize;
	const unsigned int clusterCount;
	Clusters clusters;

	unsigned int moveSamples();
	unsigned int moveSample(Sample* sample, Cluster* cluster);
	Cluster* findClosestCluster(Sample* sample);

public:
	Clusterer(unsigned int clusterCount);

	template <class Iterator>
	void addSamples(Iterator _Iter, Iterator _End)
	{
		unsigned int i = 0;
		for (; _Iter != _End; ++_Iter) {
			clusters[i].samples.push_back(&**_Iter);
			++i;
			i %= clusterCount;
			sampleSize++;
		}
	}

	Clusters* go(unsigned int maxSteps);
};
} // namespace RenderBase
} // namespace RBX
#include <boost/bind.hpp>

namespace RBX
{
	namespace RenderBase
	{
		unsigned int AggregatingSceneManager::aggregationSize = 40;

		// Refreshes invalid chunks and merges buckets until the time budget runs out.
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

						G3D::ReferenceCountedPointer<AggregateChunk> aggregate = chunk->aggregate.createStrongPtr();
						if (aggregate.notNull())
						{
							deconstructAggregate(aggregate);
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

		// Orders buckets by material, shadow casting and polygon offset.
		bool AggregatingSceneManager::BucketKey::operator<(const BucketKey& that) const
		{
			if (this->material < that.material)
				return true;
			if (this->material > that.material)
				return false;

			if (castsShadows < that.castsShadows)
				return true;
			if (castsShadows > that.castsShadows)
				return false;

			if (polygonOffset < that.polygonOffset)
				return true;
			if (polygonOffset > that.polygonOffset)
				return false;

			if (cullable < that.cullable)
				return true;

			return false;
		}

		// Adds a sleeping chunk to the bucket matching its material.
		void AggregatingSceneManager::queueSleepingChunk(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			G3D::ReferenceCountedPointer<Bucket> bucket;

			{
				BucketKey key(chunk);

				std::map<BucketKey, G3D::ReferenceCountedPointer<Bucket> >::iterator iter = buckets.find(key);

				if (iter == buckets.end())
				{
					bucket = new Bucket;
					buckets[key] = bucket;
				}
				else
				{
					bucket = iter->second;
				}
			}

			bucket->addToQueue(chunk);
		}

		// Removes a chunk from whichever bucket holds it.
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

		// Removes a chunk from this bucket if present.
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

		// Splits a merged chunk back into its sleeping components.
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

		// True if every matrix element is finite.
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

		// True if a vector is finite and not absurdly large.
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

		// Clusters queued chunks by position and merges each group of four or more.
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

		// Queues a quad chunk for aggregation if it is valid and not already queued or aggregated.
		void AggregatingSceneManager::Bucket::addToQueue(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			if (chunk->aggregate.createStrongPtr().notNull())
			{
				return;
			}

			if (chunk->getMesh().isNull())
			{
				return;
			}

			if (chunk->getMesh()->detailLevel(1.0f)->primitive != G3D::RenderDevice::QUADS)
			{
				return;
			}

			if (!isReasonable(chunk->cframe()))
			{
				return;
			}

			if (std::find(queue.begin(), queue.end(), chunk) != queue.end())
			{
				return;
			}

			queue.push_back(chunk);
		}

		void AggregatingSceneManager::addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			addToScene(chunk);
		}

		// Records a chunk as needing refresh, as sleeping or moving.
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

		// Removes a chunk, splitting its aggregate first.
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

		// Empties all pending sets and buckets.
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

		// Moves a chunk between sleeping and moving handling.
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

		// Creates a merged chunk that inherits the first chunk's settings.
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

		// Updates the render statistics.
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

		// Rebuilds shadow volume indices when the light changes and draws them.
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

		// Returns the cluster whose centroid is nearest to a sample.
		Clusterer::Cluster* Clusterer::findClosestCluster(Sample* sample)
		{
			Cluster* bestCluster = NULL;
			float bestDistance = G3D::inf();

			Clusters::const_iterator end = clusters.end();

			for (Clusters::iterator it = clusters.begin(); it != end; ++it)
			{
				float distance = (*it).getDistanceFromCentroid(sample);

				if (distance < bestDistance)
				{
					bestCluster = &(*it);
					bestDistance = distance;
				}
			}

			return bestCluster;
		}

		// Sets the centroid to the average sample position.
		void Clusterer::Cluster::computeCentroid()
		{
			G3D::Vector3 c;

			Samples::iterator it = samples.begin();
			Samples::iterator end = samples.end();

			for (; it != end; ++it)
			{
				c += (*it)->cframe().translation;
			}

			centroid = c / static_cast<float>(samples.size());
		}

		// Moves a sample into a cluster and reports whether it counted as a move.
		unsigned int Clusterer::moveSample(Sample* sample, Cluster* cluster)
		{
			while (true)
			{
				if (cluster->visitIndex == cluster->samples.size())
				{
					cluster->samples.push_back(sample);
					cluster->visitIndex++;
					return 1;
				}
				else
				{
					Sample* visited = cluster->samples[cluster->visitIndex];
					{
						Cluster* bestCluster = findClosestCluster(visited);
						if (bestCluster == cluster)
						{
							cluster->visitIndex++;
						}
						else
						{
							cluster->samples[cluster->visitIndex] = sample;
							return moveSample(visited, bestCluster) + 1;
						}
					}
				}
			}
		}

		// Reassigns every sample to its nearest cluster and counts the moves.
		unsigned int Clusterer::moveSamples()
		{
			unsigned int moveCount = 0;

			for (Clusters::iterator it = clusters.begin(); it != clusters.end(); ++it)
			{
				it->visitIndex = 0;
			}

			for (Clusters::iterator it = clusters.begin(); it != clusters.end(); ++it)
			{
				Cluster& cluster = *it;

				while (cluster.visitIndex < cluster.samples.size())
				{
					Sample* sample = cluster.samples[cluster.visitIndex];
					Cluster* bestCluster = findClosestCluster(sample);

					if (bestCluster != &cluster)
					{
						cluster.samples[cluster.visitIndex] = cluster.samples.back();
						cluster.samples.pop_back();
						moveCount += moveSample(sample, bestCluster);
					}
					else
					{
						cluster.visitIndex++;
					}
				}
			}

			return moveCount;
		}

		// Seeds centroids and iterates until nothing moves or the step limit is reached.
		Clusterer::Clusters* Clusterer::go(unsigned int maxSteps)
		{
			if (clusterCount > 1)
			{
				Clusters::iterator it = clusters.begin();
				Clusters::iterator end = clusters.end();
				for (; it != end; ++it)
				{
					if (it->samples.size() > 0)
					{
						unsigned int index = rand() % it->samples.size();
						it->centroid = it->samples[index]->cframe().translation;
					}
				}

				const unsigned int threshold = std::max(1u, sampleSize / 20);

				unsigned int step = 0;
				while (true)
				{
					step++;
					if (moveSamples() <= threshold)
					{
						break;
					}
					if (step == maxSteps)
					{
						break;
					}

					std::for_each(clusters.begin(), clusters.end(), boost::bind(&Cluster::computeCentroid, _1));
				}
			}

			return &clusters;
		}

		Clusterer::Clusterer(unsigned int clusterCount)
		    : sampleSize(0),
		      clusterCount(clusterCount),
		      clusters(clusterCount)
		{
		}
	} // namespace Render
} // namespace RBX
