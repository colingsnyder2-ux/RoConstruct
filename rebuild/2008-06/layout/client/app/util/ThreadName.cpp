// =============================================================================
// ThreadName.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/ThreadName.cpp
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

#include <string>
#include <boost/thread/once.hpp>
#include <boost/thread/tss.hpp>

namespace RBX { namespace boost_detail {
extern boost::thread_specific_ptr<std::string>* foo;
extern boost::once_flag once_init_foo;
void init_foo();
} }

extern const char* defaultThreadName;

const char* currentThreadName()
{
    boost::call_once(&RBX::boost_detail::init_foo, RBX::boost_detail::once_init_foo);
    std::string* name = RBX::boost_detail::foo->get();
    return name ? name->c_str() : defaultThreadName;
}

template class boost::thread_specific_ptr<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >;
