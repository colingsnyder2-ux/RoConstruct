// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Camera.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/FlagStandService.h"
#include "reflection/reflection.inl"

namespace RBX
{
	template FactoryProduct<Camera, Instance, sCamera>::FactoryProduct();
	template DescribedCreatable<Camera, Instance, sCamera>::DescribedCreatable();
	template FactoryProduct<RunService, Instance, sRunService>::FactoryProduct();
	template DescribedCreatable<RunService, Instance, sRunService>::DescribedCreatable();
	template FactoryProduct<FlagStandService, Instance, sFlagStandService>::FactoryProduct();
	template DescribedCreatable<FlagStandService, Instance, sFlagStandService>::DescribedCreatable();
}
