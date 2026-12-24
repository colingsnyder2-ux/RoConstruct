// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _SCL_SECURE_NO_DEPRECATE // required to disable a warning
#include <boost/iostreams/filtering_stream.hpp>
#include <boost/iostreams/copy.hpp>
#include "util/ContentProvider.h"

template boost::iostreams::detail::external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<
    boost::iostreams::output, char, std::char_traits<char>, std::allocator<char>, boost::iostreams::public_> > >::
    ~external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<boost::iostreams::output, char,
        std::char_traits<char>, std::allocator<char>, boost::iostreams::public_> > >(void);
