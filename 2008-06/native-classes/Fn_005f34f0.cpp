// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005f34f0 public: __thiscall boost::detail::shared_count::shared_count<struct boost::iostreams::symmetric_filter<class boost::iostreams::detail::zlib_decompressor_impl<class std::allocator<char> >,class std::allocator<char> >::impl>(struct boost::iostreams::symmetric_filter<class boost::iostreams::detail::zlib_decompressor_impl<class std::allocator<char> >,class std::allocator<char> >::impl *) as its own unit (template mode, extract_fn.py; includes from Http.cpp), no afx prelude.
#define _SCL_SECURE_NO_DEPRECATE // required to disable a warning
#include "AppUnit5F8/HttpTransport.h"
#include <windows.h>
#include <atlutil.h>
#include <wininet.h>
#include <sstream>
#include <G3D/format.h>
#include <boost/scoped_ptr.hpp>
#include <boost/iostreams/filtering_stream.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/iostreams/filter/gzip.hpp>
#include "util/ContentProvider.h"   // RBX::MD5Hasher (donor declaration, unchanged in 2008-06)
#include <boost/iostreams/stream_buffer.hpp>

template boost::detail::shared_count::shared_count<boost::iostreams::symmetric_filter<boost::iostreams::detail::zlib_decompressor_impl<std::allocator<char> >,std::allocator<char> >::impl>(boost::iostreams::symmetric_filter<boost::iostreams::detail::zlib_decompressor_impl<std::allocator<char> >,std::allocator<char> >::impl *);
