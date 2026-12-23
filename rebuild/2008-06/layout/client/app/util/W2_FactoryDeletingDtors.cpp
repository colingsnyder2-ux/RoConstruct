// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Lighting2008.h"
#include "SoundChannel/SoundChannel.h"

namespace RBX
{
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
	{
	}
	template class FactoryProduct<Lighting, Instance, sLighting>;
	template class FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel>;
}
