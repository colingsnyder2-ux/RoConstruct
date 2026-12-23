// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ContentProvider.h"
#include "util/Name.h"

namespace RBX
{
	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class D, const char* N>
	const Name& NonFactoryProduct<D, N>::getClassName() const
	{
		return className();
	}

	template const Name& NonFactoryProduct<Instance, sContentProvider>::getClassName() const;
}
