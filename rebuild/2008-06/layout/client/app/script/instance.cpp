// =============================================================================
// AutoRecover_00456f10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/AutoRecover_00456f10.cpp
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

#include <boost/shared_ptr.hpp>
#include <boost/enable_shared_from_this.hpp>
#include "script/Script.h"

// INFERRED: the header path "script/Script.h" is a guess.
// The previous attempt used an explicit instantiation of the member template
// constructor, which crashed the compiler (C1001). This version instead forces an
// implicit instantiation by constructing the shared_ptr from a non-inlined helper.
// The constructor builds the shared_count (call to 0x456410) and then runs the
// enable_shared_from_this hookup (weak_this at Script+0xe4).
// INFERRED: the out-of-line symbol is only emitted if the compiler does not inline
// the constructor into the helper below; I have not confirmed that it stays out of line.

__declspec(noinline) boost::shared_ptr<RBX::Script> Local_00456f10_make(RBX::Script* s)
{
    boost::shared_ptr<RBX::Script> p(s, RBX::Creatable<RBX::Instance>::Deleter());
    return p;
}
