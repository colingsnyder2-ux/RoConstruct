// LightingCharSeparator.cpp
// Instantiates the boost character-separator token iterator used for splitting strings.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/tokenizer.hpp>

template class boost::token_iterator<boost::char_separator<char, std::char_traits<char> >,
    std::_String_const_iterator<char, std::char_traits<char>, std::allocator<char> >, std::string>;
