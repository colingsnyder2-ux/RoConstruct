// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "Network/Player.h"
#include "util/Events.h"

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Notifier<RBX::Network::Player,
    RBX::Network::CharacterAdded>::raise(RBX::Network::CharacterAdded,RBX::Listener<RBX::Network::Player,
    RBX::Network::CharacterAdded> *)const;

template void RBX::Notifier<RBX::Network::Player,
    RBX::Network::CharacterRemoving>::raise(RBX::Network::CharacterRemoving,
    RBX::Listener<RBX::Network::Player,RBX::Network::CharacterRemoving> *)const;
