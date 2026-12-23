// =============================================================================
// StdVector_VectorString_insertN.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/StdVector_VectorString_insertN.cpp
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

#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template void std::vector<std::vector<std::string,std::allocator<std::string > >,std::allocator<std::vector<std::string,std::allocator<std::string > > > >::_Insert_n(
	std::_Vector_const_iterator<std::vector<std::string,std::allocator<std::string > >,std::allocator<std::vector<std::string,std::allocator<std::string > > > >,
	unsigned int,
	std::vector<std::string,std::allocator<std::string > > const &);
