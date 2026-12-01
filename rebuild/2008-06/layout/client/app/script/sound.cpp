// =============================================================================
// AutoRecover_005b7f50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/AutoRecover_005b7f50.cpp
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

// The target is boost's own template constructor
//   boost::shared_ptr<RBX::Script>::shared_ptr<RBX::Script, RBX::Creatable<RBX::Instance>::Deleter>(Script*, Deleter)
// instantiated in App/script/Script.cpp. Its body (from boost/shared_ptr.hpp) is:
//   px(p), pn(p, d)                       -> shared_count ctor (fn_005b75a0 in the disassembly)
//   sp_enable_shared_from_this(pn, p, p)  -> sets the weak_ptr at Script+0xE4 (px at +0, pn at +4)
// The constructor cannot be redefined here, so the file only forces its instantiation.
//
// INFERRED: header path "script/Script.h" is a guess; no class header excerpt was provided.
// INFERRED: Script derives from enable_shared_from_this. That explains the weak_ptr assignment
// at offset 0xE4.
// INFERRED: an explicit instantiation crashed the compiler (C1001). The constructor is therefore
// instantiated implicitly through a non-inlined wrapper with external linkage. With inlining
// disabled, the out-of-line constructor body is emitted.

#pragma inline_depth(0)

__declspec(noinline) boost::shared_ptr<RBX::Script> RBX_Script_instantiateSharedPtrDeleterCtor(RBX::Script* p)
{
    return boost::shared_ptr<RBX::Script>(p, RBX::Creatable<RBX::Instance>::Deleter());
}

#pragma inline_depth()
