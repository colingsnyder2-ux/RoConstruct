// =============================================================================
// ShadowSurface.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/ShadowSurface.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "ViewNew/RenderBaseMesh.h"

namespace RBX
{
namespace RenderBase
{
Mesh::ShadowSurface::ShadowSurface() {}
Mesh::ShadowSurface::~ShadowSurface() {}
}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template G3D::Array<G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh::Level> >::Array();
template G3D::Array<G3D::ReferenceCountedPointer<RBX::RenderBase::Mesh::Level> >::~Array();
template std::vector<unsigned short>::vector();
template std::vector<unsigned short>::~vector();
template std::vector<G3D::Vector3>::vector();
template std::vector<G3D::Vector3>::~vector();
template void G3D::Array<int>::append(const int&);
template void G3D::Array<int>::push(const int&);
template int G3D::Array<int>::pop(bool);
template int& G3D::Array<int>::operator[](int);
template int& G3D::Array<int>::operator[](unsigned int);
template int G3D::Array<int>::length() const;
template void G3D::Array<int>::clear();
template void G3D::Array<G3D::Vector2>::resize(int);
template void G3D::Array<G3D::Vector2>::append(const G3D::Vector2&);
