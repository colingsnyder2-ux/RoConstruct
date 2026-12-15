// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// W2: scalar deleting destructors of FactoryProduct<> (SoundChannel 005b6e20, Lighting 005e1470), explicit instantiation.
#include "v8datamodel/Lighting2008.h"
#include "SoundChannel/SoundChannel.h"
namespace RBX {
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}
	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
	template class FactoryProduct<Lighting, Instance, sLighting>;
	template class FactoryProduct<Soundscape::SoundChannel, Instance, Soundscape::sSoundChannel>;
}
