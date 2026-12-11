// =============================================================================
// allocator__R2_BucketAlloc_00543610.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/allocator__R2_BucketAlloc_00543610.cpp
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
