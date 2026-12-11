// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// W5: 005bc960 FactoryProduct<StockSound, Soundscape::SoundChannel, sStockSound>::FactoryProduct() explicit instantiation (same shape as TwinInst_00492870_V3).
#include "util/Sound.h"
namespace RBX {
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}
	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
	template class FactoryProduct< ::StockSound, Soundscape::SoundChannel, ::sStockSound>;
}
