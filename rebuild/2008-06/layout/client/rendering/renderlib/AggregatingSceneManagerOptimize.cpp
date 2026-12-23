// =============================================================================
// AggregatingSceneManagerOptimize.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/AggregatingSceneManagerOptimize.cpp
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
#include "RenderLib/Clusterer2008.h"
#include <algorithm>
namespace RBX { namespace RenderBase {
void AggregatingSceneManager::Bucket::optimize(AggregatingSceneManager& sceneManager, double maxTime)
{
	if (queue.size() * 4 < aggregationSize) {
		return;
	}

	unsigned int clusterCount = std::max(1U, queue.size() / aggregationSize);
	Clusterer clusterer(clusterCount);

	clusterer.addSamples(queue.begin(), queue.end());
	queue.clear();

	Clusterer::Clusters* clusters = clusterer.go(5);

	Clusterer::Clusters::iterator iter = clusters->begin();
	Clusterer::Clusters::iterator end = clusters->end();
	for (; iter != end; ++iter) {
		Clusterer::Samples::iterator iter2 = iter->samples.begin();
		Clusterer::Samples::iterator end2 = iter->samples.end();

		if (end2 - iter2 >= 4) {
			G3D::ReferenceCountedPointer<AggregateChunk> aggregateChunk;

			for (; iter2 != end2; ++iter2) {
				G3D::ReferenceCountedPointer<Chunk> chunkToAggregate = *iter2;
				if (aggregateChunk.isNull()) {
					aggregateChunk = new AggregateChunk(chunkToAggregate);
				}

				aggregateChunk->components.push_back(chunkToAggregate);
				chunkToAggregate->aggregate = aggregateChunk;
				RenderStats::aggregatedChunkCount++;
				sceneManager.removeFromScene(chunkToAggregate);
			}

			if (aggregateChunk.notNull()) {
				aggregateChunk->makeMesh();
				sceneManager.addToScene(aggregateChunk);
			}
		}
	}
}

} }
