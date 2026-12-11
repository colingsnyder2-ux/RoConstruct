// =============================================================================
// Pair__TmplMachinery_SceneTrees.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/Pair__TmplMachinery_SceneTrees.cpp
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

#include "RenderLib/SceneManager2008.h"
#include "RenderLib/Material2008.h"
#include <map>
#include <set>
namespace RBX { namespace RenderBase {
typedef std::map<AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<AggregatingSceneManager::Bucket> > BucketMap;
typedef std::set<G3D::WeakReferenceCountedPointer<Chunk> > ChunkSet;
}}
// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Tree<std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>, std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>, std::allocator<std::pair<const RBX::RenderBase::AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >, false> >;
template class std::_Tree<std::_Tset_traits<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>, std::less<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >, std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >, false> >;
template class std::map<RBX::RenderBase::AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> >;
template class std::set<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::AggregateChunk>;
