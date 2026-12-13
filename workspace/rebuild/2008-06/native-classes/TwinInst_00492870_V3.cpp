// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// 00492870: scalar deleting destructor of FactoryProduct<Player, Instance, sPlayer> (~ 004899e0), explicit instantiation.
#include "Network/Player.h"
namespace RBX {
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}
	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
	template class FactoryProduct<Network::Player, Instance, Network::sPlayer>;
}
