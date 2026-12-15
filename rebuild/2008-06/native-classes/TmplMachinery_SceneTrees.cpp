// native-flags: /Od /Ob0 /GS /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// client/templates/machinery.cpp: std::_Tree instantiations of AggregatingSceneManager (0054xxxx-00546xxx), explicit instantiation.
#include "RenderLib/SceneManager2008.h"
#include "RenderLib/Material2008.h"
#include <map>
#include <set>
namespace RBX { namespace RenderBase {
typedef std::map<AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<AggregatingSceneManager::Bucket> > BucketMap;
typedef std::set<G3D::WeakReferenceCountedPointer<Chunk> > ChunkSet;
}}
template class std::_Tree<std::_Tmap_traits<RBX::RenderBase::AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket>, std::less<RBX::RenderBase::AggregatingSceneManager::BucketKey>, std::allocator<std::pair<const RBX::RenderBase::AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> > >, false> >;
template class std::_Tree<std::_Tset_traits<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk>, std::less<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >, std::allocator<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >, false> >;
template class std::map<RBX::RenderBase::AggregatingSceneManager::BucketKey, G3D::ReferenceCountedPointer<RBX::RenderBase::AggregatingSceneManager::Bucket> >;
template class std::set<G3D::WeakReferenceCountedPointer<RBX::RenderBase::Chunk> >;
template class G3D::ReferenceCountedPointer<RBX::RenderBase::AggregateChunk>;
