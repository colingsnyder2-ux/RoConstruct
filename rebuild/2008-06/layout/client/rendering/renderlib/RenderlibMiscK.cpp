// =============================================================================
// Chunk__AggregateChunk2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Chunk__AggregateChunk2008.cpp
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

#include "RenderLib/AggregateChunk2008.h"
#include "RenderLib/Material2008.h"   // completes RenderBase::MaterialBase (needs the Ogre 1.4.5 client headers)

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
				material->appendLevel(NULL, (G3D::Color3::wheelRandom() + G3D::Color3::white()) / 2.0f, 0.0f, 50.0f, 0.0f, 0.0f);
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
	}
}

template class G3D::ReferenceCountedPointer<G3D::VARArea>;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk>;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase>;
template class std::_Container_base_aux_alloc_real<std::allocator<G3D::ReferenceCountedPointer<RBX::RenderBase::Chunk> > >;
