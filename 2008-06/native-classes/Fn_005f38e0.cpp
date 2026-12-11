// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005f38e0 public: __thiscall boost::iostreams::detail::external_device_closer<class boost::reference_wrapper<class boost::iostreams::filtering_stream<struct boost::iostreams::output,char,struct std::char_traits<char>,class std::allocator<char>,struct boost::iostreams::public_> > >::~external_device_closer<class boost::reference_wrapper<class boost::iostreams::filtering_stream<struct boost::iostreams::output,char,struct std::char_traits<char>,class std::allocator<char>,struct boost::iostreams::public_> > >(void) as its own unit (template mode, extract_fn.py; includes from Http.cpp), no afx prelude.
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
#include "util/ContentProvider.h"   // RBX::MD5Hasher (donor declaration, unchanged in 2008-06)
#include <boost/iostreams/stream_buffer.hpp>

template boost::iostreams::detail::external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<boost::iostreams::output,char,std::char_traits<char>,std::allocator<char>,boost::iostreams::public_> > >::~external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<boost::iostreams::output,char,std::char_traits<char>,std::allocator<char>,boost::iostreams::public_> > >(void);
