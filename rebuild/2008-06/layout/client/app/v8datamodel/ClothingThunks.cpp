// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Clothing.h"
#include "reflection/reflection.inl"

// FactoryProduct<Clothing, CharacterAppearance, sClothing>: its vtables and their thunks.

template boost::shared_ptr<RBX::Pants> RBX::Creatable<RBX::Instance>::create<RBX::Pants>(); // 004941d0
template boost::shared_ptr<RBX::Shirt> RBX::Creatable<RBX::Instance>::create<RBX::Shirt>(); // 00494250

template class RBX::FactoryProduct<RBX::Clothing, RBX::CharacterAppearance, RBX::sClothing>;
