// =============================================================================
// external_device_closer_dtor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/external_device_closer_dtor.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::iostreams::detail::external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<boost::iostreams::output,
    char,std::char_traits<char>,std::allocator<char>,
    boost::iostreams::public_> > >::~external_device_closer<boost::reference_wrapper<boost::iostreams::filtering_stream<boost::iostreams::output,
    char,std::char_traits<char>,std::allocator<char>,boost::iostreams::public_> > >(void);
