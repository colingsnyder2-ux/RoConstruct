// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Recovered: W2: std template instances. 0067ca20 std::_Uninit_fill_n<pair<uint,uint>*,...>, 0068d1a0 _Tree<map<uchar,string>>::const_iterator::_Inc.
#include <map>
#include <string>
#include <vector>
#include <utility>
typedef std::pair<unsigned int, unsigned int> UU;
template void std::_Uninit_fill_n(UU*, unsigned int, const UU&, std::allocator<UU>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
typedef std::_Tmap_traits<unsigned char, std::string, std::less<unsigned char>, std::allocator<std::pair<const unsigned char, std::string> >, false> TraitsUS;
template class std::_Tree<TraitsUS>;
