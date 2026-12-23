// =============================================================================
// MaterialFactoryAttributes.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/MaterialFactoryAttributes.cpp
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

#include "ViewNew/MaterialFactory2008.h"
#include "RenderLib/Material2008.h"
#include <map>

bool RBX::ViewNew::MaterialFactory::Attributes::operator<(const Attributes& other) const
{
    if (color < other.color) return true;
    if (color > other.color) return false;
    if (transparency < other.transparency) return true;
    if (transparency > other.transparency) return false;
    return reflectance < other.reflectance;
}

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX

template class std::map<RBX::ViewNew::MaterialFactory::Attributes, G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase> >;
template G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>::WeakReferenceCountedPointer(const G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>&);
template G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>& G3D::WeakReferenceCountedPointer<RBX::RenderBase::MaterialBase>::operator=(const G3D::ReferenceCountedPointer<RBX::RenderBase::MaterialBase>&);
