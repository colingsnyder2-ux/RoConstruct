// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/std-noinline-string /I{headers}/variants/boost-function-pod-vtable-memptr
// NonFactoryProduct<Instance, sDHTMLWindow>::getClassName (DHTMLWindow's DescribedNonCreatable base): same template members as
// ContentProviderClassName.cpp / AppUnit568GlobalSettings.cpp (util/Object.h only declares them).
// INFERRED: body is `return className()` -> Name::declare<sDHTMLWindow>() like the sibling instantiations.
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "util/Name.h"

namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	template const Name& NonFactoryProduct<Instance, sDHTMLWindow>::getClassName() const;
}
