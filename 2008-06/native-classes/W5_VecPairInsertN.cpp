// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5: 0065af80 std::vector<std::pair<unsigned,unsigned>>::_Insert_n (ICF with other pod8 vectors), explicit instantiation.
#include <vector>
#include <utility>
template class std::vector<std::pair<unsigned int, unsigned int> >;
