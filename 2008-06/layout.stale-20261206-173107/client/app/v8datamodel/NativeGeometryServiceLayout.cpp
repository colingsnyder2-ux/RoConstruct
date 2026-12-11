// =============================================================================
// Exact_NativeGeometryServiceLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Exact_NativeGeometryServiceLayout.cpp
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

#include <stddef.h>
#include "v8datamodel/GeometryService.h"

struct NativeGeometryServiceLayout
{
	typedef char GeometryWorkspace[offsetof(RBX::GeometryService, workspace) == 0x130 ? 1 : -1];
	typedef char GeometryPrimitives[offsetof(RBX::GeometryService, primitives) == 0x134 ? 1 : -1];
};

size_t nativeGeometryServiceSize() { return sizeof(RBX::GeometryService); }

// The original emits this creator in the unit that first creates the class.
template boost::shared_ptr<RBX::GeometryService> RBX::Creatable<RBX::Instance>::create<RBX::GeometryService>();

template void G3D::Array<RBX::PartInstance*>::resize(int, bool);
template void G3D::Array<RBX::PartInstance*>::append(RBX::PartInstance* const&);
