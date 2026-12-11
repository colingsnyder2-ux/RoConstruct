// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00428fb0 void __cdecl std::_Uninit_fill_n<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > *,unsigned int,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,class std::allocator<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > >(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > *,unsigned int,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,class std::allocator<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > &,struct std::_Nonscalar_ptr_iterator_tag,struct std::_Range_checked_iterator_tag) as its own unit (template mode, extract_fn.py; includes from ScoreHud.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template void std::_Uninit_fill_n<std::basic_string<char,std::char_traits<char>,std::allocator<char> > *,unsigned int,std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >(std::basic_string<char,std::char_traits<char>,std::allocator<char> > *,unsigned int,std::basic_string<char,std::char_traits<char>,std::allocator<char> > const &,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > &,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
