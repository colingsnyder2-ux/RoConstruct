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
#include "v8datamodel/Workspace.h"

template void RBX::Notifier<RBX::Workspace, RBX::DrawChanged>::raise(
    RBX::DrawChanged, RBX::Listener<RBX::Workspace, RBX::DrawChanged>*) const;
