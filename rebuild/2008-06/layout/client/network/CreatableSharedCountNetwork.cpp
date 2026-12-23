// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "Network/ClientProxy2008.h"

typedef RBX::Creatable<RBX::Instance>::Deleter CreatableInstanceDeleter;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::detail::shared_count::shared_count(RBX::Network::Client*, CreatableInstanceDeleter); // 0049a0a0
template boost::detail::shared_count::shared_count(RBX::Network::Server*, CreatableInstanceDeleter); // 0049a310
template boost::detail::shared_count::shared_count(RBX::Network::Replicator*, CreatableInstanceDeleter); // 0049e590
template boost::detail::shared_count::shared_count(RBX::Network::Server::ClientProxy*, CreatableInstanceDeleter); // 004a1be0
template boost::detail::shared_count::shared_count(RBX::Network::Replicator::ReplicatorStatsItem*,
												   CreatableInstanceDeleter); // 004ac3a0
