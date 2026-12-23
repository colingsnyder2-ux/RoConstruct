// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/NativeContentProvider.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "tool/ShootTools.h"
#include "StandardVerbs.h"

namespace RBX
{
	char sRocketTool[] = "Rocket";

	MouseCommand* RocketTool::isSticky() const
	{
		return new RocketTool(workspace);
	}

	int RocketTool::getShootSound()
	{
		return 8;
	}

	boost::shared_ptr<PartInstance> RocketTool::createProjectile()
	{
		std::vector<boost::shared_ptr<Instance> > result;
		ServiceProvider::create<ContentProvider>(workspace)->load(ContentId::fromAssets("Fonts\\Rocket.rbxm"), result);
		return boost::shared_static_cast<PartInstance>(result.front());
	}
}
