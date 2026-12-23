// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/iostreams/device/null.hpp>
#include <boost/iostreams/stream_buffer.hpp>
template class boost::iostreams::stream_buffer<boost::iostreams::basic_null_device<char, boost::iostreams::output>,
    std::char_traits<char>, std::allocator<char>, boost::iostreams::output>;
template class boost::iostreams::stream_buffer<boost::iostreams::basic_null_device<char, boost::iostreams::input>,
    std::char_traits<char>, std::allocator<char>, boost::iostreams::input>;
