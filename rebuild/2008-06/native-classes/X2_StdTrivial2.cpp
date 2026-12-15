// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG
// STOPGAP X2: explicit instantiations of MSVC8 _Uninit_fill_n / _Uninit_copy with inlining on.
#include <vector>
#include <memory>
#include <boost/shared_ptr.hpp>
struct Script { int x; };
typedef boost::shared_ptr<Script> SP;
typedef std::pair<int, void*> PR;
template void std::_Uninit_fill_n<SP*, unsigned, SP, std::allocator<SP> >(SP*, unsigned, const SP&, std::allocator<SP>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
template PR* std::_Uninit_copy<PR*, PR*, std::allocator<PR> >(PR*, PR*, PR*, std::allocator<PR>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// 00649300 is Constants::worldDt() (fld [1/240]; ret), ICF-named numeric_limits<float>::infinity in the dossier; free-function stopgap.
float x2_worldDt() { return 1.0f / 240.0f; }
