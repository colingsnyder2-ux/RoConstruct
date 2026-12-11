// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00445b90 std::_Container_base_aux_alloc_real<allocator<string>> ctor (hand-written template instantiation, as in NetworkSettings.cpp)
#include <string>
#include <vector>
template class std::_Container_base_aux_alloc_real<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >;
