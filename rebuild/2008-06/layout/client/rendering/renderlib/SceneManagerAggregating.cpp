// =============================================================================
// SceneManagerAggregating.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/SceneManagerAggregating.cpp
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
#include "RenderLib/Material2008.h"   // completes RenderBase::MaterialBase (needs the Ogre 1.4.5 client headers)

namespace RBX
{
	namespace RenderBase
	{
		AggregatingSceneManager::AggregatingSceneManager(RenderSceneBase* renderScene)
			: SceneManager(renderScene)
		{
		}

		AggregatingSceneManager::~AggregatingSceneManager()
		{
		}

		AggregatingSceneManager::BucketKey::BucketKey(const G3D::ReferenceCountedPointer<Chunk>& that)
			: castsShadows(that->castsShadows()),
			  cullable(that->cullable()),
			  polygonOffset(that->polygonOffset),
			  material(that->getMaterial())
		{
		}

		AggregatingSceneManager::Bucket::Bucket()
		{
		}

		void AggregatingSceneManager::addModel(const G3D::ReferenceCountedPointer<Chunk>& chunk)
		{
			addToScene(chunk);
		}

		void AggregatingSceneManager::invalidateModel(const G3D::ReferenceCountedPointer<Chunk>& chunk, bool isSleeping)
		{
			if (isSleeping)
			{
				invalidSleepingModels.insert(chunk);
				do {} while (0); do {} while (0);
			}
			else
			{
				invalidMovingModels.insert(chunk);
				do {} while (0); do {} while (0);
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

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > > >;
template class std::_Tree<std::_Tset_traits<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>,std::less<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >,std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >,0> >;
template class std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>,std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>,std::allocator<std::pair<RBX::RenderBase::AggregatingSceneManager::BucketKey const ,G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>,std::less<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >,std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >,0> >::_Node *>;
