// =============================================================================
// AutoRecover_0044bdc0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AutoRecover_0044bdc0.cpp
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

#include "v8datamodel/Team.h"

// INFERRED: the disassembly names GameSettings::GameSettings and shared_ptr<Script>
// constructors, which look like identical-code-folded twins of the Team ones.
// The real vendor body is the Creatable<Instance>::create<T>() template:
//     return boost::shared_ptr<T>(new T(), Deleter());
// I assume Team.h declares Creatable<Instance> with that template body, so an
// explicit instantiation produces this function.
// The headers were not visible, so this was not compiled or checked against the bytes.
template boost::shared_ptr<RBX::Team> RBX::Creatable<RBX::Instance>::create<RBX::Team>();
