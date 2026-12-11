// =============================================================================
// Z3_FunctionManagerSmall.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Z3_FunctionManagerSmall.cpp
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

// by the 005a12a0 manager. INFERRED: the real functor type is unknown (typeid 0094b8c8); a local 16-byte trivially-copyable stand-in gives the same code.
#include <boost/function.hpp>
#include <boost/bind.hpp>
struct Z3F16_005a0a90 { void* a; int b, c, d; double operator()() const { return 0; } };
template struct boost::detail::function::functor_manager<Z3F16_005a0a90, std::allocator<boost::function_base> >;
