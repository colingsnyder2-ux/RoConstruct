// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0059b5b0 FactoryProduct<PartInstance,PVInstance,sPart>::getClassName as its own unit (hand-written: local template definition, as Accoutrement.cpp)
#include "v8datamodel/PartInstance.h"
#include "util/Object.h"

namespace RBX
{
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template const Name& FactoryProduct<PartInstance, PVInstance, sPart>::getClassName() const;
}
