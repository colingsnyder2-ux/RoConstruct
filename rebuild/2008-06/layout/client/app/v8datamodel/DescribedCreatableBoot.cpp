// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Camera.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/FlagStandService.h"

namespace RBX
{
template<class C, class D, const char* N>
FactoryProduct<C,D,N>::FactoryProduct() : D() {}
template<class C, class D, const char* N>
DescribedCreatable<C,D,N>::DescribedCreatable() : Reflection::Described<C,N,FactoryProduct<C,D,N> >() {}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
}

namespace RBX {
template FactoryProduct<Camera,Instance,sCamera>::FactoryProduct();
template DescribedCreatable<Camera,Instance,sCamera>::DescribedCreatable();
template FactoryProduct<RunService,Instance,sRunService>::FactoryProduct();
template DescribedCreatable<RunService,Instance,sRunService>::DescribedCreatable();
template FactoryProduct<FlagStandService,Instance,sFlagStandService>::FactoryProduct();
template DescribedCreatable<FlagStandService,Instance,sFlagStandService>::DescribedCreatable();
}
