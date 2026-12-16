// =============================================================================
// StopgapStdInstances.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/StopgapStdInstances.cpp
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

// STOPGAP: explicit instantiations compiled by the original STL headers; not byte-exact
#include <vector>
#include <list>
#include <map>
#include <string>
#include <utility>
#include <memory>
// Minimal stand-in so the mangled name boost::shared_ptr<T> matches; real boost is not on this compile's include path.
namespace boost { template <class T> class shared_ptr { public: shared_ptr() : p(0) {} shared_ptr(const shared_ptr& o) : p(o.p) {} ~shared_ptr() {} shared_ptr& operator=(const shared_ptr& o) { p = o.p; return *this; } T* p; }; }

class CLuaHtmlView { public: class Binder; };
namespace Ogre { class CompositorInstance { public: class RenderSystemOperation; }; }

typedef std::pair<int, Ogre::CompositorInstance::RenderSystemOperation*> RsoPair;
typedef std::pair<unsigned, unsigned> UPair;
typedef boost::shared_ptr<CLuaHtmlView::Binder> BinderPtr;

void StopgapStdForce(std::vector<std::string>& vs, const std::string& s, std::vector<UPair>& vp, const UPair& p,
	std::list<BinderPtr>& lb, const BinderPtr& b, std::vector<unsigned short>& vu,
	std::map<unsigned, unsigned>& m, RsoPair* a, RsoPair* e, RsoPair* d)
{
	vs.insert(vs.begin(), 3, s);
	vp.insert(vp.begin(), 3, p);
	lb.push_back(b);
	vu.begin();
	m.insert(std::make_pair(1u, 2u));
	std::uninitialized_copy(a, e, d);
}

namespace std
{
	template RsoPair* _Uninit_copy(RsoPair*, RsoPair*, RsoPair*, allocator<RsoPair>&, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}

typedef std::_Tmap_traits<unsigned, unsigned, std::less<unsigned>, std::allocator<std::pair<const unsigned, unsigned> >, false> UMapTraits;
void StopgapTmapTraitsDtor(UMapTraits* t) { t->~UMapTraits(); }
