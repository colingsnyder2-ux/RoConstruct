// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Sound.h"

namespace RBX
{
template<class C, class D, const char* N>
FactoryProduct<C, D, N>::FactoryProduct() : D() {}

template<class C, class D, const char* N>
DescribedCreatable<C, D, N>::DescribedCreatable()
    : Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

}

namespace RBX {
template DescribedCreatable<Soundscape::SoundService, Instance, Soundscape::sSoundService>::DescribedCreatable();
template DescribedCreatable<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel>::DescribedCreatable();
template DescribedCreatable<StockSound, Soundscape::SoundChannel, sStockSound>::DescribedCreatable();
}
