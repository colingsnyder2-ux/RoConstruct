// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0048c2b0 public: void __thiscall std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >::_Construct<class std::_String_iterator<char,struct std::char_traits<char>,class std::allocator<char> > >(class std::_String_iterator<char,struct std::char_traits<char>,class std::allocator<char> >,class std::_String_iterator<char,struct std::char_traits<char>,class std::allocator<char> >,struct std::forward_iterator_tag) as its own unit (template mode, extract_fn.py; includes from ProfanityFilter.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template void std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Construct<std::_String_iterator<char,std::char_traits<char>,std::allocator<char> > >(std::_String_iterator<char,std::char_traits<char>,std::allocator<char> >,std::_String_iterator<char,std::char_traits<char>,std::allocator<char> >,std::forward_iterator_tag);
