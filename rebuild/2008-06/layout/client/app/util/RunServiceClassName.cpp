// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"

namespace RBX
{
	template<>
	const Name& FactoryProduct<RunService, Instance, sRunService>::getClassName() const
	{
		return Name::declare<sRunService>();
	}
}
