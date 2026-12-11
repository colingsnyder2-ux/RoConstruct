// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// NonFactoryProduct<Instance, sContentProvider>::getClassName 0055ddb0 (slot 1 of the ContentProvider vtable); same
// template members as AppUnit568GlobalSettings.cpp (util/Object.h only declares them).
#include "util/ContentProvider.h"
#include "util/Name.h"

namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className() { return Name::declare<N>(); }

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const { return className(); }

	template const Name& NonFactoryProduct<Instance, sContentProvider>::getClassName() const;
}
