// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// V1: NonFactoryProduct<Instance,sServiceProvider>() 00568520 and DescribedNonCreatable<ServiceProvider,Instance,
// sServiceProvider>() 00568a50, explicit instantiations (inlined elsewhere in the sibling units).
#include "v8datamodel/GlobalSettings.h"
#include "util/Name.h"

namespace RBX
{
	template NonFactoryProduct<Instance, sServiceProvider>::NonFactoryProduct();
	template DescribedNonCreatable<ServiceProvider, Instance, sServiceProvider>::DescribedNonCreatable();
}
