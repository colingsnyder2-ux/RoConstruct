// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/ModelInstance.h"

namespace boost
{
template<class Target, class Source>
Target polymorphic_cast(Source* x)
{
	Target tmp = dynamic_cast<Target>(x);
	if (tmp == 0)
		throw std::bad_cast("bad cast");
	return tmp;
}

}

namespace boost {
template RBX::ModelInstance* polymorphic_cast<RBX::ModelInstance*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase*);
}
