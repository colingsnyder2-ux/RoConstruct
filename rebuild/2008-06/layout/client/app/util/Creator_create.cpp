// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Client2008.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only (same definition as AppUnit400_2008Creators.cpp).
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Client,RBX::Network::Peer,
    RBX::Network::sClient>::Creator::create(void)const;
