// Clusterer.cpp
// K-means style grouping of scene objects by position.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "RenderLib/Clusterer2008.h"

#include <boost/bind.hpp>

namespace RBX
{
	namespace RenderBase
	{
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
