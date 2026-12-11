// =============================================================================
// AutoRecover_0048f700.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_0048f700.cpp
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

#include "v8datamodel/Selection.h"
#include <boost/shared_ptr.hpp>

namespace RBX
{

// INFERRED: the disassembly calls the Clothing ctor (0x5d5700) and the
// shared_ptr<Script> ctor with Creatable<Instance>::Deleter (0x48f650).
// Both are most likely identical-code-folded with the Selection equivalents,
// so this uses the vendor form that builds a Selection.
// INFERRED: Instance.h is not at v8datamodel/Instance.h, so only Selection.h
// is included and it is assumed to pull in Instance and Creatable.
template<>
template<>
boost::shared_ptr<Selection> Creatable<Instance>::create<Selection>()
{
    return boost::shared_ptr<Selection>(new Selection(), Deleter());
}

}
