// =============================================================================
// R4_FunctorManagerWorld.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/R4_FunctorManagerWorld.cpp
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

#include <boost/function.hpp>
#include <boost/bind.hpp>
namespace RBX { class World; }
typedef boost::_bi::bind_t<float, boost::_mfi::cmf0<float, RBX::World>, boost::_bi::list1<boost::_bi::value<const RBX::World*> > > R4BindF;
typedef boost::_bi::bind_t<int, boost::_mfi::cmf0<int, RBX::World>, boost::_bi::list1<boost::_bi::value<const RBX::World*> > > R4BindI;
template struct boost::detail::function::functor_manager<R4BindF, std::allocator<boost::function_base> >;
template struct boost::detail::function::functor_manager<R4BindI, std::allocator<boost::function_base> >;
