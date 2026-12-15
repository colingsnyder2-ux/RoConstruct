// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// R2: VS2005 std::_Uninit_copy / _Uninit_fill_n explicit instances: 00659f60 (pair<int, RenderSystemOperation*>), 0067ca20 (pair<unsigned,unsigned>).
// INFERRED: Ogre::CompositorInstance::RenderSystemOperation is a unit-local stub (only its mangled name matters).
#include <memory>
#include <utility>
namespace Ogre { class CompositorInstance { public: class RenderSystemOperation {}; }; }
typedef std::pair<int, Ogre::CompositorInstance::RenderSystemOperation*> P1_;
typedef std::pair<unsigned int, unsigned int> P2_;
template P1_* std::_Uninit_copy<P1_*, P1_*, std::allocator<P1_> >(P1_*, P1_*, P1_*, std::allocator<P1_>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
template void std::_Uninit_fill_n<P2_*, unsigned int, P2_, std::allocator<P2_> >(P2_*, unsigned int, const P2_&, std::allocator<P2_>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
