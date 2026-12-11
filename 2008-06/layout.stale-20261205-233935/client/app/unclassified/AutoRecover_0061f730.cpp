// =============================================================================
// AutoRecover_0061f730.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0061f730.cpp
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

#include <new>
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>

// INFERRED: boost::any_cast<shared_ptr<T> >(any&) returning by value through a hidden
// first argument.  C linkage cannot return a C++ class, so the hidden out pointer is explicit.
struct InferredHeld;
typedef boost::shared_ptr<InferredHeld> Shared_0061f730;

extern "C" void fn_0061f730(Shared_0061f730* out, boost::any* operand)
{
    Shared_0061f730* held = boost::any_cast<Shared_0061f730>(operand);
    if (!held)
        boost::throw_exception(boost::bad_any_cast());
    new (out) Shared_0061f730(*held);
}
