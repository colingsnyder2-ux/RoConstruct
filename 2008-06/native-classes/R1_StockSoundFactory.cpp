// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/openrbx/Client/fmod/api/inc
// 2008-06 native rows of the util/Sound.cpp unit inside the application range 005b4000..005bc000 (inactive).
// R1 native: 005bc960 FactoryProduct<StockSound, SoundChannel, sStockSound>::FactoryProduct() (100 B).
#include "util/Sound.h"
#include "reflection/enumconverter.h"
#include "v8datamodel/Stats.h"
#include <fmod.hpp>

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	FactoryProduct<Class, DerivedClass, ClassName>::FactoryProduct() {}

	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable() {}
}
template RBX::FactoryProduct<StockSound, RBX::Soundscape::SoundChannel, sStockSound>::FactoryProduct();
