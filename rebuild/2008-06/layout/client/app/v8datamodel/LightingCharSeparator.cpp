// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <string>
#include <boost/tokenizer.hpp>

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::token_iterator<boost::char_separator<char,std::char_traits<char> >,
    std::_String_const_iterator<char,std::char_traits<char>,std::allocator<char> >,std::string >;
