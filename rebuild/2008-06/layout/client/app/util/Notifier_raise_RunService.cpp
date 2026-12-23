// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "util/Events.h"
#include "util/RunStateOwner.h"

template void RBX::Notifier<RBX::RunService, RBX::RunTransition>::raise(
    RBX::RunTransition, RBX::Listener<RBX::RunService, RBX::RunTransition>*) const;
