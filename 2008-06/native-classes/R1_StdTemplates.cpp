// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R1 native: std template instances. vector<int>::_Insert_n 004c7890, less<int>::operator() 005424e0,
// vector<pair<uint,uint>>::_Insert_n 0065af80.
#include <vector>
#include <utility>
#include <functional>
template class std::vector<int>;
template class std::vector<std::pair<unsigned int, unsigned int> >;
template struct std::less<int>;
