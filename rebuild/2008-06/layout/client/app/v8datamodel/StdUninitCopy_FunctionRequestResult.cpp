// =============================================================================
// StdUninitCopy_FunctionRequestResult.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/StdUninitCopy_FunctionRequestResult.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/NativeContentProvider.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <algorithm>

template boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > * std::_Uninit_copy<boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > const *,boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > *,std::allocator<boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > > >(
    boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > const *,
    boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > const *,
    boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > *,
    std::allocator<boost::function<void (RBX::RequestResult,std::basic_istream<char,std::char_traits<char> > &),std::allocator<void> > > &,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
