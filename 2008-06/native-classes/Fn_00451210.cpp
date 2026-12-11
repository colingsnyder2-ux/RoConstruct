// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/std-noinline-string /I{headers}/../../../tools/libs/boost_1_35_0
// 00451210 boost::iostreams::detail::copy_impl<reference_wrapper<istream>, reference_wrapper<ostringstream>> hand-written own unit (copy(*stream, buffer, 4096) instantiation)
#include <sstream>
#include <boost/iostreams/copy.hpp>

namespace boost { namespace iostreams { namespace detail {
template int copy_impl<reference_wrapper<std::istream>, reference_wrapper<std::ostringstream> >(
    reference_wrapper<std::istream>&, reference_wrapper<std::ostringstream>&, int, mpl::bool_<false>, mpl::bool_<false>);
} } }
