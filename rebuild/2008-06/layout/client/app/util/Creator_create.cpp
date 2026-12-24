// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Client2008.h"
#include "util/Object.h"
#include "util/Object.inl"

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Network::Client, RBX::Network::Peer,
    RBX::Network::sClient>::Creator::create(void) const;
