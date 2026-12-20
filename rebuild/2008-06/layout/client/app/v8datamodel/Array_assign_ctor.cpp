// =============================================================================
// Array_assign_ctor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Array_assign_ctor.cpp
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

#include "G3D/Array.h"
#include "G3D/Vector4.h"
namespace RBX { class Primitive; }

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void G3D::Array<G3D::Vector4>::_copy(const G3D::Array<G3D::Vector4>&);
template G3D::Array<G3D::Vector4>& G3D::Array<G3D::Vector4>::operator=(const G3D::Array<G3D::Vector4>&);
template void G3D::Array<RBX::Primitive*>::resize(int, bool);
