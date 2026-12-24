// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <algorithm>
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/type.h"

template void std::_Uninit_fill_n<
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> >*,
    unsigned int,
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> >,
    std::allocator<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > > >(
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> >*,
    unsigned int,
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > const&,
    std::allocator<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > >&,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

template void std::_Uninit_fill_n<RBX::Reflection::Value*, unsigned int, RBX::Reflection::Value,
    std::allocator<RBX::Reflection::Value> >(RBX::Reflection::Value*, unsigned int, RBX::Reflection::Value const&,
    std::allocator<RBX::Reflection::Value>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

template boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
    std::allocator<void> >*
std::_Uninit_copy<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
                      std::allocator<void> > const*,
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> >*,
    std::allocator<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > > >(
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > const*,
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > const*,
    boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> >*,
    std::allocator<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > >&,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
