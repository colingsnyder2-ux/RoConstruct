// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "util/Object.inl"

namespace RBX
{
	template<>
	const Name& NonFactoryProduct<RootInstance, sWorkspace>::getClassName() const
	{
		return className();
	}

	template const Name& NonFactoryProduct<RootInstance, sWorkspace>::className();
}
