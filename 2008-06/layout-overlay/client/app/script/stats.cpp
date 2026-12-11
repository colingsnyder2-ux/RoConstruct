// =============================================================================
// AutoRecover_005c9ed0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/AutoRecover_005c9ed0.cpp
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

#include "script/Script.h"

// INFERRED: the header path is a guess, since no class header excerpt was provided.
// INFERRED: the compiler error shows sScript is declared as an array in the header,
// so the template argument is passed as the decayed pointer (sScript), not &sScript.
// INFERRED: the body is empty. The vtable stores, the Described<Instance> classDescriptor call and the
// FactoryProduct base constructor all come from the implicit constructor expansion.
template<>
RBX::DescribedCreatable<RBX::Script, RBX::Instance, RBX::sScript>::DescribedCreatable()
{
}
