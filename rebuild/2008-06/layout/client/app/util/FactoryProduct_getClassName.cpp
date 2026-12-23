// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/PartInstance.h"
#include "util/Object.h"

namespace RBX
{
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template const Name& FactoryProduct<PartInstance, PVInstance, sPart>::getClassName() const;
}
