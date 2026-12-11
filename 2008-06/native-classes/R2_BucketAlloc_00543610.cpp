// native-flags: /Od /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// R2: std::allocator<_Node*>::deallocate 00543610 (map<BucketKey, ReferenceCountedPointer<Bucket>> node-pointer allocator).
// INFERRED: BucketKey/Bucket/ReferenceCountedPointer are unit-local stubs, only their mangled names matter (STOPGAP stubs).
#include <map>
namespace G3D { template<class T> class ReferenceCountedPointer { T* p; }; }
namespace RBX { namespace RenderBase {
class AggregatingSceneManager { public: struct BucketKey { int a; bool operator<(const BucketKey& o) const { return a < o.a; } }; class Bucket {}; };
} }
typedef RBX::RenderBase::AggregatingSceneManager ASM_;
typedef std::map<ASM_::BucketKey, G3D::ReferenceCountedPointer<ASM_::Bucket> > Map_;
typedef std::_Tree_nod<std::_Tmap_traits<ASM_::BucketKey, G3D::ReferenceCountedPointer<ASM_::Bucket>, std::less<ASM_::BucketKey>, std::allocator<std::pair<const ASM_::BucketKey, G3D::ReferenceCountedPointer<ASM_::Bucket> > >, false> > Nod_;
template class std::allocator<Nod_::_Node*>;
