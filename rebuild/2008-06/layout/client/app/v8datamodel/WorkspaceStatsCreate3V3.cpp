// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Stats.h"
namespace RBX
{
	template boost::shared_ptr<WorkspaceStatsItem>
		Creatable<Instance>::create<WorkspaceStatsItem, Workspace*, World*, RunService*>(Workspace*, World*, RunService*);
}
