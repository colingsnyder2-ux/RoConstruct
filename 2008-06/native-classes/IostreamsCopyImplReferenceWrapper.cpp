// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0055f4f0 (registry/analog name RBX::copyStream(std::istream&, std::ostream&, int), called by ContentProvider::sub_00562730):
// it is the 3-argument boost::iostreams::detail::copy_impl<reference_wrapper<istream>, reference_wrapper<ostream>>(Source, Sink,
// streamsize) instance (Source/Sink are one-pointer reference wrappers = the istream&/ostream& argument slots; the external_closers
// and the 5-argument copy_impl 0055ec50 are inside). The explicit instantiation below is byte-exact; copyStream is an alias of it.
#include <boost/iostreams/copy.hpp>
#include <istream>
#include <ostream>
#include <boost/ref.hpp>

template std::streamsize boost::iostreams::detail::copy_impl(boost::reference_wrapper<std::istream>, boost::reference_wrapper<std::ostream>, std::streamsize);
