// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// boost::char_separator<char>::operator()<string::const_iterator, string> 005dfa20 as its own unit, no afx prelude (the instance the
// original emits in the Lighting unit via token_iterator; same instantiation as Lighting2008.cpp, exact at 005dfa20).
#include <string>
#include <boost/tokenizer.hpp>

template class boost::token_iterator<boost::char_separator<char,std::char_traits<char> >,std::_String_const_iterator<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >;
