// =============================================================================
// decal__DecalBases.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/decal__DecalBases.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
