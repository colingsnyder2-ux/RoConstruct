// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#define _SCL_SECURE_NO_DEPRECATE // required to disable a warning
#include "AppUnit5F8/HttpTransport.h"
#include <windows.h>
#include <wininet.h>
#include <sstream>
#include <G3D/format.h>
#include <boost/scoped_ptr.hpp>
#include <boost/iostreams/filtering_stream.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/iostreams/filter/gzip.hpp>
#include "util/ContentProvider.h"
#include <boost/iostreams/stream_buffer.hpp>

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::iostreams::detail::external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<boost::iostreams::output,
    char,std::char_traits<char>,std::allocator<char>,
    boost::iostreams::public_> > >::~external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<boost::iostreams::output,
    char,std::char_traits<char>,std::allocator<char>,boost::iostreams::public_> > >(void);
