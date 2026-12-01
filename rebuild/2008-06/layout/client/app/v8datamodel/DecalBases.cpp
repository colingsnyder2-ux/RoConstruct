// =============================================================================
// Decal__DecalBases.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Decal__DecalBases.cpp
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

#include "v8datamodel/Decal.h"

namespace RBX
{
char sDecal[] = "Decal";
template<> const Name& Name::doDeclare<sDecal>() {
    static const Name& name = declare("Decal", -1);
    return name;
}
template<> const Name& Name::doDeclare<sTexture>() {
    static const Name& name = declare("Texture", -1);
    return name;
}
template<class C, class D, const char* N>
FactoryProduct<C, D, N>::FactoryProduct() : D() {}

template<class C, class D, const char* N>
const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

template<> const Name& FactoryProduct<Decal, FaceInstance, sDecal>::getClassName() const {
    return className();
}
template<> const Name& FactoryProduct<Texture, Decal, sTexture>::getClassName() const {
    return className();
}

template<class C, class D, const char* N>
DescribedCreatable<C, D, N>::DescribedCreatable()
    : Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

template DescribedCreatable<Decal, FaceInstance, sDecal>::DescribedCreatable();
template DescribedCreatable<Texture, Decal, sTexture>::DescribedCreatable();
}
