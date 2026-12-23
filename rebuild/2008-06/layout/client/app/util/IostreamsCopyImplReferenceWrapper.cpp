// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <boost/iostreams/copy.hpp>
#include <istream>
#include <ostream>
#include <boost/ref.hpp>

template std::streamsize boost::iostreams::detail::copy_impl(
    boost::reference_wrapper<std::istream>,
    boost::reference_wrapper<std::ostream>,
    std::streamsize);
